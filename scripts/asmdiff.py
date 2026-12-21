#!/usr/bin/env python3
"""asmdiff.py -- structural per-function diff of the ORIGINAL firmware disassembly against THIS
repo's recompiled fcc output, to surface (a) genuinely divergent instructions and (b) fcc codegen
artifacts the original compiler did not emit -- chiefly OVEREAGER STACK SPILLS (store-then-reload of
a value fcc could have kept in a register).

Why a custom canonicaliser instead of a text diff: the two sources are different disassembler
*dialects* -- the stock side comes from scripts/frdis.py (qemu-style: lowercase, r15/r14, `.word`
for the mul family, `mov sr5`), the recompiled side from fcc's own `.asm` (uppercase, SP/FP/RP,
decoded `MUL`, `MOV MDL`). Both are lifted into ONE small IR: an opcode CLASS plus operand SHAPES
with register numbers and immediate values abstracted away (fcc allocates registers differently, so
only the *shape* of the computation is comparable). Aligning those IR streams finds where fcc added
or dropped real work -- not where it merely picked r8 instead of r12.

The recompiled side is run through strip_spills.clean(cross_call=True) first, so fcc's spill spam
does not drown the real differences.

Beyond the structural (spill / alignment) diff, asmdiff flags SEMANTIC divergences that compile
cleanly but change behaviour -- a wrong memory-access WIDTH (lduh->ld), a dropped/extra CALL
(arity), or a different BRANCH count (control flow). These are heuristic triage signals (and are
unreliable when the original-side disassembly window is truncated -- shown as insn counts).

Usage:
  asmdiff.py <function-name|origVA> [...]     # diff one or more functions (+ fidelity flags)
  asmdiff.py --worst [N]                      # rank all built functions by spill bloat / divergence
  asmdiff.py --fidelity [UNIT_SUBSTR]         # scan for width/arity/control-flow divergences
  asmdiff.py <fn> -v                          # also print the aligned instruction listing + flags
"""
import os, re, sys, subprocess, sqlite3, glob, difflib, argparse

_HERE = os.path.dirname(os.path.abspath(__file__))
if _HERE not in sys.path:
    sys.path.insert(0, _HERE)
import k10d_headers

ROOT    = "/home/memorai/k10d-firmware-c"
FRDIS   = os.path.join(ROOT, "scripts", "frdis.py")
# ASMDIFF_OBJ: where the recompiled .asm lives (default: the build's objects). The divergence harness
# points it at a freshly compiled, not-yet-linked edit to check it before relinking.
OBJ     = os.environ.get("ASMDIFF_OBJ") or os.path.join(ROOT, "cpu", "out", "obj")
CATALOG = "/home/memorai/k10d-re/harness2/catalog.sqlite"

# ---- function table: name <-> origVA, and the source .c path --------------------------------------
def build_index():
    hdr = re.compile(r'@k10d\s+([A-Za-z0-9_]+)\s+@\s+(0x[0-9a-f]+)')
    name2va, name2c = {}, {}
    src_root = os.path.join(ROOT, "cpu", "src")
    # Compiled multi-function .c files via canonical k10d_headers (recursive + renamed C names).
    for fn in k10d_headers.all_c_functions(src_root):
        name2va[fn.c_name] = fn.orig_va
        name2c[fn.c_name] = fn.path
        if fn.orig_name and fn.orig_name != fn.c_name:
            name2va.setdefault(fn.orig_name, fn.orig_va)
            name2c.setdefault(fn.orig_name, fn.path)
    # Harvested .c.handasm files also declare an origVA and bound the function BELOW.
    for f in sorted(glob.glob(os.path.join(src_root, "*", "**", "*.c.handasm"), recursive=True)):
        try: t = open(f, encoding="latin-1").read()
        except OSError: continue
        for m in hdr.finditer(t):
            name2va.setdefault(m.group(1), int(m.group(2), 16))
    return name2va, name2c

# Every known original function start VA (compiled + harvested), sorted, to bound a function ABOVE by
# the NEXT function's start. This is the reliable end: the stale harness catalog returns bogus tiny
# body_end values for some functions (e.g. a stub-misdetection gives body_end = va+3 = 1 insn), which
# made asmdiff read ~1 original insn and report a FALSE near-zero fidelity. Never trust a catalog
# body_end that undershoots the next-function boundary.
_ALL_VAS = None
def _all_vas():
    global _ALL_VAS
    if _ALL_VAS is None:
        hdr = re.compile(r'@k10d\s+[A-Za-z0-9_]+\s+@\s+(0x[0-9a-f]+)')
        src_root = os.path.join(ROOT, "cpu", "src")
        s = {fn.orig_va for fn in k10d_headers.all_c_functions(src_root)}
        for f in sorted(glob.glob(os.path.join(src_root, "*", "**", "*.c.handasm"), recursive=True)):
            try: t = open(f, encoding="latin-1").read()
            except OSError: continue
            for m in hdr.finditer(t):
                s.add(int(m.group(1), 16))
        _ALL_VAS = sorted(s)
    return _ALL_VAS

def _next_va(va):
    import bisect
    vas = _all_vas(); i = bisect.bisect_right(vas, va)
    return vas[i] if i < len(vas) else va + 0x800

def orig_end(va):
    """Return (end_va, exact). _func_end gives the real end — it stops at the first terminator
    (ret/bra/jmp) that is followed by a NEW FUNCTION (a known next-function VA OR a stack-frame
    prologue), and keeps going past a boundary the original FALLS THROUGH (a decompiler-merged
    pair like ena_dsp -> initialize_scheduler_state). The harness catalog's body_end is consulted
    only to confirm/shorten within that, never trusted blindly: a stale/garbage catalog value
    (unaligned, or far short of the terminator-marked end) is ignored, which is what produced the
    false 'orig = 1-2 insns, fidelity ~0' readings. ret-trim then drops any trailing literal pool."""
    fe = _func_end(va)
    try:
        con = sqlite3.connect(f"file:{CATALOG}?mode=ro", uri=True)
        row = con.execute("SELECT body_end FROM ranges WHERE va=?", (va,)).fetchone()
        con.close()
        if row and row[0]:
            be = int(row[0])
            # use the catalog only when it agrees with the terminator-marked end (within one insn):
            # it then refines a trailing literal pool; a bogus short/unaligned value is dropped.
            if (be & 1) == 0 and fe - 4 <= be <= fe:
                return be, True
    except sqlite3.Error:
        pass
    return fe, False

# The true end of an original function. A function ends at a terminator (ret/reti/bra/jmp) that a NEW
# FUNCTION follows; a new function is marked by a known next-function VA from the index OR by a
# stack-frame prologue (st sr1/rp,@-r15 ; enter ; stm). A terminator NOT followed by a new-function
# marker is an early/conditional return mid-body -> keep going. A known VA NOT preceded by a
# terminator is a FALL-THROUGH merge (ena_dsp -> initialize_scheduler_state) -> keep going (read
# both, as the decompiler did). This fixes both artifacts: the 'orig=2, fidelity~0' on fall-through
# functions AND the 'orig=974, rec=1' over-read on tiny functions whose successor isn't indexed.
_TERM = re.compile(r'^\s*(ret|RET|reti|RETI|bra\b|BRA\b|jmp\b|JMP\b|\.word 0x8f)')   # 0x8f.. = jmp @Ri
_PROLOGUE = re.compile(r'^\s*(st\s+(sr1|rp)\s*,\s*@-r15|enter\b|stm[01]\b|st\s+rp,@-sp)', re.I)
def _func_end(va):
    starts = set(_all_vas())
    out = subprocess.run([sys.executable, FRDIS, hex(va), hex(va + 0x1200)],
                         capture_output=True, text=True, timeout=60).stdout
    rows = []
    for ln in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s*(.*)', ln)
        if m and m.group(2).strip(): rows.append((int(m.group(1), 16), m.group(2).strip()))
    if not rows: return _next_va(va)
    maxtgt = va                            # furthest branch target seen so far (code reached within fn)
    for i, (a, s) in enumerate(rows):
        bt = re.search(r'\b0x([0-9a-f]+)\b', s)   # branch/jump target, if any
        if bt and re.search(r'\b(b[a-z]+|call)', s):
            t = int(bt.group(1), 16)
            if va <= t <= va + 0x1200: maxtgt = max(maxtgt, t)
        if not _TERM.match(s): continue
        # a terminator T ends the function IFF nothing earlier branches PAST T (maxtgt <= a): a target
        # beyond T means later code is live (a mid-body early return, or the overlap trick where a
        # jmp:d's delay slot is itself the branch target — the "Instruction overlaps" functions).
        # A DELAYED terminator runs one delay slot after it, so the post-body address is i+2 (delayed)
        # or i+1. A clearly-marked new function (known VA / prologue) always ends it.
        j = i + (2 if re.search(r':d\b', s) else 1)
        if j >= len(rows): break
        na, ns = rows[j]
        if na <= va: continue
        if maxtgt <= a or na in starts or _PROLOGUE.match(ns):
            return na
    return rows[-1][0] + 4                 # ran the whole window without a clean boundary

# ---- front-end 1: stock, via frdis (qemu dialect) -------------------------------------------------
def disasm_stock(va, end, exact=False):
    out = subprocess.run([sys.executable, FRDIS, hex(va), hex(end)],
                         capture_output=True, text=True, timeout=60).stdout
    insns = []
    for ln in out.splitlines():
        m = re.match(r'\s*[0-9a-f]+:\s*(.*)', ln)
        if m and m.group(1).strip(): insns.append(m.group(1).strip())
    return insns if exact else trim_at_ret(insns)

# ---- front-end 2: recompiled, from fcc .asm -------------------------------------------------------
import strip_spills   # same dir; spill-cleaning so the diff shows real differences, not fcc spam
def load_fcc_asm(name, clean=True):
    p = os.path.join(OBJ, name + ".asm")
    if not os.path.isfile(p): return None
    text = open(p, errors="ignore").read()
    if clean:
        text, _ = strip_spills.clean(text, cross_call=True)   # original-guided: drop needless spills
    insns = []
    for ln in text.split("\n"):
        s = ln.strip()
        if not s or s.startswith(';'): continue          # comment
        if s.startswith('.') or s.endswith(':'): continue  # directive / label
        if re.match(r'^(SECTION|EXPORT|IMPORT|GLOBAL|END|ALIGN|DATA|PROGRAM|FDATA)\b', s, re.I): continue
        insns.append(re.sub(r'\s+', ' ', s))
    return trim_at_ret(insns)   # drop any trailing literal pool after the LAST return

def trim_at_ret(insns):
    """Trim to the LAST ret -- keeps every return path of a multi-return function (trimming at the
    FIRST ret truncated them), while dropping a trailing literal pool / tail after the function."""
    last = -1
    for i, s in enumerate(insns):
        if re.match(r'(ret|RET)\b', s): last = i
    return insns[:last+1] if last >= 0 else insns

# ---- the one IR: (op-class, (operand-shape, ...)) -------------------------------------------------
MUL_WORD = re.compile(r'\.word 0x(af|ab|bf|bb)[0-9a-f]{2}', re.I)
def op_class(mnem):
    m = mnem.lower().rstrip(':d').rstrip('d') if mnem.lower().endswith(':d') else mnem.lower()
    m = mnem.lower()
    if m.startswith('ldi'): return 'ldi'
    if m in ('mul','mulu','mulh','muluh'): return 'mul'
    if m.startswith('b') and re.match(r'b(ne|eq|c|nc|n|p|v|nv|lt|le|gt|ge|ls|hi|ra)', m): return 'branch'
    if m.endswith(':d'): m = m[:-2]
    table = {'st':'st','sth':'st','stb':'st','stm0':'stm','stm1':'stm','ld':'ld','lduh':'ld',
             'ldub':'ld','ldm0':'ldm','ldm1':'ldm','mov':'mov','add':'add','addn':'addn','add2':'add',
             'sub':'sub','subn':'sub','cmp':'cmp','and':'and','or':'or','eor':'eor','extsh':'extsh',
             'extsb':'extsb','extuh':'extuh','extub':'extub','lsl':'shift','lsr':'shift','asr':'shift',
             'call':'call','ret':'ret','jmp':'jmp','enter':'enter','leave':'leave','nop':'nop',
             'bandl':'bit','borl':'bit','int':'int'}
    return table.get(m, m)

def split_operands(ops):
    """split an operand list on TOP-LEVEL commas only -- a comma inside @(R13,R4) or a (reg list)
    is NOT a separator (this was shredding every indexed memory operand into '?' tokens)."""
    out, depth, cur = [], 0, ""
    for ch in ops:
        if ch in "([": depth += 1
        elif ch in ")]": depth -= 1
        if ch == "," and depth == 0:
            out.append(cur); cur = ""
        else:
            cur += ch
    if cur.strip(): out.append(cur)
    return [o.strip() for o in out if o.strip()]

def operand_shapes(ops, mnem):
    # mul family in frdis shows as a raw .word with no operands -> treat as class 'mul', no shape
    shapes = []
    for o in (split_operands(ops.strip()) if ops.strip() else []):
        o = o.strip()
        if not o: continue
        ol = o.lower()
        if ol in ('mdl','mdh','sr4','sr5','ps','tbr','rp','ssp','usp'): shapes.append('sr')
        elif re.match(r'@-(sp|r15)$', ol): shapes.append('@push')
        elif re.match(r'@(sp|r15)\+$', ol): shapes.append('@pop')
        elif re.match(r'@\((fp|r14|sp|r15),[^)]*\)$', ol): shapes.append('@frame')  # local spill slot
        elif re.match(r'@\(r1?\d,r1?\d\)$', ol): shapes.append('@idx')             # indexed load/store
        elif re.match(r'@\(r1?\d,-?\w+\)$', ol): shapes.append('@disp')
        elif re.match(r'@r1?\d\+?$', ol): shapes.append('@reg')
        elif re.match(r'#?-?(0x)?[0-9a-f]+$', ol): shapes.append('#')
        elif re.match(r'(r1?\d|sp|fp|rp)$', ol): shapes.append('r')
        elif re.match(r'l[_0-9]', ol) or re.match(r'0x[0-9a-f]+$', ol): shapes.append('L')
        elif ol.startswith('(') : shapes.append('rlist')                           # stm/ldm reg list
        else: shapes.append('?')
    return tuple(shapes)

def to_ir(insns):
    ir = []
    for s in insns:
        if not s or not s.strip(): continue       # blank line (e.g. left by spill cleaning)
        if s.strip().endswith(':') or s.strip().startswith(('.', ';')): continue  # label/directive/comment
        if MUL_WORD.search(s): ir.append(('mul', ())); continue
        if s.lower().strip().startswith('.word'): ir.append(('data', ())); continue
        parts = s.split(None, 1)
        mnem = parts[0]; ops = parts[1] if len(parts) > 1 else ''
        ir.append((op_class(mnem), operand_shapes(ops, mnem)))
    return ir

def is_spill(tok):
    """a stack-frame store or load = a spill/reload (fcc parks a value on the stack)."""
    op, sh = tok
    return (op == 'st' and ('@frame' in sh or '@push' in sh)) or \
           (op == 'ld' and ('@frame' in sh or '@pop' in sh))

# ---- fidelity checks: SEMANTIC divergences that pass the compiler but change behaviour ------------
# These compare the RAW instruction streams (not the width-collapsed IR), so they catch the classes
# a structural diff hides: a wrong memory-access WIDTH (lduh->ld reads 4 bytes where the original
# read 2), a dropped/extra CALL (arity / dropped-arg), and a different number of BRANCHES (control
# flow). They are heuristic triage signals -- fcc can legitimately differ (inlining, 32-bit load +
# mask vs lduh) -- so they rank suspects for a human/asmdiff -v look, they do not prove a bug.
import collections
_WIDTH = {'ld':'r32','lduh':'r16','ldub':'r8','st':'w32','sth':'w16','stb':'w8',
          'ldm0':'rm','ldm1':'rm','stm0':'wm','stm1':'wm'}
def _mnem(s):
    # frdis joins the target to a branch mnemonic with a colon ("bnc:0x103..."); fcc space-separates
    # ("BNE32 L_43"). Take the token before the first space, drop a ":0xADDR" target, then strip a
    # :d delay-slot / :32/:20/:8 size suffix so the base mnemonic is comparable across both dialects.
    tok = s.split(None, 1)[0].split(':0x')[0].lower()
    if tok.endswith(':d'): tok = tok[:-2]
    return re.sub(r':\d+$', '', tok)
def _widths(insns):
    c = collections.Counter()
    for s in insns:
        w = _WIDTH.get(_mnem(s))
        if w: c[w] += 1
    return c
def _calls(insns):  return sum(1 for s in insns if _mnem(s).startswith('call'))
def _jmps(insns):   return sum(1 for s in insns if _mnem(s) == 'jmp')   # tail-call / jump-table dispatch
def _branches(insns):
    return sum(1 for s in insns if _mnem(s) == 'bra'
               or re.match(r'b(ne|eq|c|nc|n|p|v|nv|lt|le|gt|ge|ls|hi)\d*$', _mnem(s)))
def fidelity_flags(orig_insns, rec_insns):
    """Return a list of (class, detail) semantic-divergence flags between the two raw streams."""
    flags = []
    ow, rw = _widths(orig_insns), _widths(rec_insns)
    # sub-word accesses are the dangerous ones: a byte/halfword field read/written at the wrong width
    for w, label in (('r16','read16'), ('r8','read8'), ('w16','write16'), ('w8','write8')):
        if ow[w] != rw[w]:
            flags.append(('width', f"{label} orig={ow[w]} rec={rw[w]}"))
    # a tail-call is a jmp in the original but a call (or call+ret) in the recompiled; compare the
    # total transfer counts so a tail-call dispatcher is not mistaken for 'dropped calls'.
    oc, rc = _calls(orig_insns), _calls(rec_insns)
    oj, rj = _jmps(orig_insns), _jmps(rec_insns)
    if oc != rc:
        flags.append(('arity/calls', f"calls orig={oc} rec={rc}" +
                      (f"  (orig has {oj} jmp/tail-calls, rec {rj})" if oj or rj else "")))
    ob, rb = _branches(orig_insns), _branches(rec_insns)
    if ob != rb:
        flags.append(('control-flow', f"branches orig={ob} rec={rb}"))
    if oj != rj and (oc == rc):   # jump-table / tail-call structure changed without a call-count tell
        flags.append(('control-flow', f"jmp(tail/table) orig={oj} rec={rj}"))
    return flags

# ---- compare --------------------------------------------------------------------------------------
def compare(name, va, verbose=False):
    end, exact = orig_end(va)
    orig_raw = disasm_stock(va, end, exact)
    orig = to_ir(orig_raw)
    rec_lines = load_fcc_asm(name)   # strip_spills.clean(cross_call=True) already applied inside
    if rec_lines is None: return None
    rec  = to_ir(rec_lines)
    flags = fidelity_flags(orig_raw, rec_lines)
    # align on op-class only (operand shapes are compared within matched blocks)
    a = [t[0] for t in orig]; b = [t[0] for t in rec]
    sm = difflib.SequenceMatcher(a=a, b=b, autojunk=False)
    added = removed = changed = 0
    extra_spills = 0
    for tag, i1, i2, j1, j2 in sm.get_opcodes():
        if tag == 'equal': continue
        if tag == 'insert':
            added += (j2 - j1); extra_spills += sum(is_spill(rec[j]) for j in range(j1, j2))
        elif tag == 'delete':
            removed += (i2 - i1)
        elif tag == 'replace':
            changed += max(i2 - i1, j2 - j1)
            extra_spills += sum(is_spill(rec[j]) for j in range(j1, j2))
    orig_spills = sum(is_spill(t) for t in orig)
    rec_spills  = sum(is_spill(t) for t in rec)
    res = dict(name=name, va=va, n_orig=len(orig), n_rec=len(rec), added=added, removed=removed,
               changed=changed, orig_spills=orig_spills, rec_spills=rec_spills,
               spill_bloat=rec_spills - orig_spills,
               flags=flags,
               ratio=round(sm.ratio(), 3))
    if flags and verbose:
        print(f"\n!! {name} @ {hex(va)} FIDELITY FLAGS:")
        for cls, detail in flags: print(f"     [{cls}] {detail}")
    if verbose:
        print(f"\n==== {name} @ {hex(va)}  (orig {len(orig)} insns / recompiled {len(rec)}) ====")
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal':
                for k in range(i1, i2): print(f"   = {a[k]}")
            else:
                for k in range(i1, i2): print(f"  -O {orig[k][0]:8} {orig[k][1]}")
                for k in range(j1, j2):
                    mark = "+R*spill" if is_spill(rec[k]) else "+R"
                    print(f"  {mark:9} {rec[k][0]:8} {rec[k][1]}")
    return res

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("targets", nargs="*")
    ap.add_argument("--worst", nargs="?", type=int, const=30)
    ap.add_argument("--fidelity", nargs="?", metavar="UNIT_SUBSTR", const="",
                    help="scan all built functions (or those whose unit path contains UNIT_SUBSTR) "
                         "for width / arity / control-flow divergences; rank by flag count")
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    name2va, name2c = build_index()
    va2name = {v: k for k, v in name2va.items()}

    if a.fidelity is not None:
        # DIVERGENT_FLOOR: a function whose recompiled form differs from the original
        # (similarity below this) is surfaced EVEN IF it tripped no categorized flag class.
        # Hiding a <1.0 function because its divergence is uncategorized is a silent miss — a
        # real logic bug can diverge in insn count without matching width/arity/control-flow.
        DIVERGENT_FLOOR = 0.98
        rows = []; unbounded = []; faithful = 0; divergent_unflagged = 0
        for name, va in name2va.items():
            if not os.path.isfile(os.path.join(OBJ, name + ".asm")): continue
            if a.fidelity and a.fidelity not in name2c.get(name, ""): continue
            r = compare(name, va)
            if r is None:
                unbounded.append((name, va)); continue   # could not bound/disassemble orig
            diverges = r["ratio"] < DIVERGENT_FLOOR
            if not r["flags"] and not diverges: faithful += 1
            elif not r["flags"] and diverges: divergent_unflagged += 1
            if r["flags"] or diverges or a.verbose: rows.append(r)
        rows.sort(key=lambda r: (len(r["flags"]), 1 - r["ratio"]), reverse=True)
        print(f"{len(rows)} functions surfaced"
              f"{' in unit ~'+a.fidelity if a.fidelity else ''} "
              f"({faithful} faithful hidden, {divergent_unflagged} divergent-unflagged, "
              f"{len(unbounded)} UNBOUNDED):")
        for r in rows:
            trunc = " [orig likely TRUNCATED — flags unreliable]" if r["n_orig"] < 5 <= r["n_rec"] else ""
            tag = "" if r["flags"] else (
                "  [DIVERGENT: ratio<1.0, no categorized flag]" if r["ratio"] < 1.0 else "  [faithful]")
            print(f"\n{r['name']} @ {hex(r['va'])}  (orig {r['n_orig']} / rec {r['n_rec']} insns, "
                  f"similarity {r['ratio']}){trunc}{tag}")
            for cls, detail in r["flags"]:
                print(f"    !! [{cls}] {detail}")
        if unbounded:
            # These are the real silent-skip class: asmdiff could not establish the orig function
            # body, so it never compared them. Report them loudly instead of dropping them.
            print(f"\n!!! {len(unbounded)} function(s) asmdiff COULD NOT BOUND (never compared):")
            for name, va in unbounded:
                print(f"    {name} @ {hex(va)}")
        return

    def resolve(t):
        if t in name2va: return t, name2va[t]
        try:
            v = int(t, 16); return va2name.get(v, t), v
        except ValueError: return None

    if a.worst is not None:
        rows = []
        for name, va in name2va.items():
            if not os.path.isfile(os.path.join(OBJ, name + ".asm")): continue
            r = compare(name, va)
            if r: rows.append(r)
        rows.sort(key=lambda r: (r["spill_bloat"], 1 - r["ratio"]), reverse=True)
        print(f"{'function':<48} {'orig':>5} {'rec':>5} {'+ins':>5} {'-del':>5} {'chg':>5} "
              f"{'spillΔ':>7} {'ratio':>6}")
        for r in rows[:a.worst]:
            print(f"{r['name'][:47]:<48} {r['n_orig']:>5} {r['n_rec']:>5} {r['added']:>5} "
                  f"{r['removed']:>5} {r['changed']:>5} {r['spill_bloat']:>7} {r['ratio']:>6}")
        return
    if not a.targets:
        print(__doc__); return
    for t in a.targets:
        rv = resolve(t)
        if not rv or rv[0] is None: print(f"  (unknown function: {t})"); continue
        name, va = rv
        r = compare(name, va, verbose=a.verbose)
        if r is None: print(f"  ({name}: no fcc .asm built — run cpu/build.sh)"); continue
        if not a.verbose:
            print(f"{name} @ {hex(va)}: orig {r['n_orig']} / rec {r['n_rec']} insns | "
                  f"+{r['added']} -{r['removed']} ~{r['changed']} | spills {r['orig_spills']}->"
                  f"{r['rec_spills']} (Δ{r['spill_bloat']:+}) | similarity {r['ratio']}")
            for cls, detail in r['flags']:
                print(f"    !! [{cls}] {detail}")

if __name__ == "__main__":
    main()
