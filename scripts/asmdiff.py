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

Usage:
  asmdiff.py <function-name|origVA> [...]     # diff one or more functions
  asmdiff.py --worst [N]                      # rank all built functions by spill bloat / divergence
  asmdiff.py <fn> -v                          # also print the aligned instruction listing
"""
import os, re, sys, subprocess, sqlite3, glob, difflib, argparse

ROOT    = "/home/memorai/k10d-firmware-c"
FRDIS   = os.path.join(ROOT, "scripts", "frdis.py")
OBJ     = os.path.join(ROOT, "cpu", "out", "obj")
CATALOG = "/home/memorai/k10d-re/harness2/catalog.sqlite"

# ---- function table: name <-> origVA, and the source .c path --------------------------------------
def build_index():
    hdr = re.compile(r'@k10d\s+([A-Za-z0-9_]+)\s+@\s+(0x[0-9a-f]+)')
    name2va, name2c = {}, {}
    for f in glob.glob(os.path.join(ROOT, "cpu/src", "*", "*.c")):
        try: t = open(f, encoding="latin-1").read(4000)
        except OSError: continue
        m = hdr.search(t)
        if m:
            name2va[m.group(1)] = int(m.group(2), 16); name2c[m.group(1)] = f
    return name2va, name2c

def orig_end(va):
    try:
        con = sqlite3.connect(f"file:{CATALOG}?mode=ro", uri=True)
        row = con.execute("SELECT body_end FROM ranges WHERE va=?", (va,)).fetchone()
        con.close()
        if row and row[0]: return int(row[0])
    except sqlite3.Error:
        pass
    return va + 0x400          # fallback window; the RET-trim below bounds it

# ---- front-end 1: stock, via frdis (qemu dialect) -------------------------------------------------
def disasm_stock(va, end):
    out = subprocess.run([sys.executable, FRDIS, hex(va), hex(end)],
                         capture_output=True, text=True, timeout=60).stdout
    insns = []
    for ln in out.splitlines():
        m = re.match(r'\s*[0-9a-f]+:\s*(.*)', ln)
        if m and m.group(1).strip(): insns.append(m.group(1).strip())
    return trim_at_ret(insns)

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
    return insns

def trim_at_ret(insns):
    for i, s in enumerate(insns):
        if re.match(r'(ret|RET)\b', s): return insns[:i+1]
    return insns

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

# ---- compare --------------------------------------------------------------------------------------
def compare(name, va, verbose=False):
    end  = orig_end(va)
    orig = to_ir(disasm_stock(va, end))
    rec_lines = load_fcc_asm(name)
    if rec_lines is None: return None
    rec  = to_ir(rec_lines)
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
               ratio=round(sm.ratio(), 3))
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
    ap.add_argument("-v", "--verbose", action="store_true")
    a = ap.parse_args()
    name2va, _ = build_index()
    va2name = {v: k for k, v in name2va.items()}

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

if __name__ == "__main__":
    main()
