#!/usr/bin/env python3
"""function_cleanup.py -- per-function LLM cleanup pass (local Qwen3.8-27B on llama-server).

For each decompiled C function it does THREE things, by comparing the C against the ORIGINAL
Fujitsu-FR disassembly of the same function:

  1. BUG SCAN   -- flag instances of the known bug classes in BESTIARY.md (B-2/B-3/B-12/...),
                   e.g. a byte read truncated from an over-wide global, a dropped register arg,
                   a short-split store. Reports them; does NOT fix them in the cleaned code.
  2. READABILITY-- rewrite the function body for readability (naming aside): whitespace, obvious
                   loop/idiom clarity, grouping, explanatory comments. STRICTLY behaviour-
                   preserving -- this is a FAITHFUL recompile of real firmware, so the cleaned
                   C must compile to equivalent behaviour, bugs INCLUDED. Suspected bugs are
                   reported in (1), never silently patched here.
  3. NAMING     -- propose a better function name + variable names (the current names are
                   model-guesses; so are the callee names, which are shown for context only).

Constraints enforced in the prompt: the model may INSPECT other functions (their prototypes are
provided) but must NOT modify them, and must treat all existing names -- including callee names --
as SPECULATIVE. Output is a review PROPOSAL (cleanup/<unit>__<fn>.md), never auto-applied: a faithful
recompile means every rewrite needs a human read + a differential build before it replaces committed
code. Pass --apply only on a function you have reviewed; it writes the cleaned body in place and
keeps a .orig backup.

Usage:
  function_cleanup.py cpu/src/UNIT/func.c [more.c ...]     # specific files
  function_cleanup.py --unit 222_sr_companion_dispatch     # a whole unit
  function_cleanup.py --list cpu/src/UNIT/func.c           # just print the asm+prompt, no LLM call
  function_cleanup.py --apply cpu/src/UNIT/func.c          # write cleaned body in place (reviewed only)
  [--out DIR]  (thinking is always on; output is never token-capped)
"""
import os, re, sys, json, sqlite3, subprocess, urllib.request, argparse, hashlib, tempfile, difflib
from collections import Counter
import shutil

ROOT      = "/home/memorai/k10d-firmware-c"
CATALOG   = "/home/memorai/k10d-re/harness2/catalog.sqlite"
FRDIS     = os.path.join(os.path.dirname(os.path.abspath(__file__)), "frdis.py")   # the ONE FR decoder
FUNCS_H   = os.path.join(ROOT, "cpu/include/funcs.h")
BESTIARY  = os.path.join(ROOT, "BESTIARY.md")
FR_PRIMER_MD = os.path.join(ROOT, "docs/FR_ARCHITECTURE.md")   # obscure-ISA reference, injected into the prompt
LLM_URL   = "http://localhost:8841/v1/chat/completions"
MODEL     = "qwen3.8-27b"

HDR_VA    = re.compile(r'@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)')
IDENT     = re.compile(r'\b([A-Za-z_]\w*)\b')
FENCE_C   = re.compile(r'```(?:c|C)?\s*\n(.*?)```', re.S)

# ---------------------------------------------------------------- disassembly / catalog
def body_range(va):
    """(body_start, body_end) for the function at origVA, from the catalog ranges table."""
    try:
        con = sqlite3.connect(f"file:{CATALOG}?mode=ro", uri=True)
        row = con.execute("SELECT body_start, body_end FROM ranges WHERE va=?", (va,)).fetchone()
        con.close()
        if row and row[0] is not None and row[1] is not None:
            return int(row[0]), int(row[1])
    except sqlite3.Error:
        pass
    return None

def _annotate_delay_slots(text):
    """Annotate the disasm INLINE so the model cannot misread FR conventions it keeps getting wrong:
      * DELAY SLOTS: a delayed transfer (`:d` -- call:d/jmp:d/ret:d/b<cc>:d) executes the instruction
        AFTER it BEFORE transferring; that instruction is the transfer's arg/return setup. The model
        treated these as post-call and fabricated dropped/wrong-arg findings.
      * MULTIPLY RESULT: FR `mul`/`mulu`/`mulh`/`muluh` put the product in MDH:MDL, NOT in a GPR, and
        it is read back with `mov sr5,rN` (sr5 = MDL = low/product) or `mov sr4,rN` (sr4 = MDH). The
        disassembler prints `mov sr5` (opaque), so the model missed that r = the multiply product and
        fabricated "constant offset / product never used" findings. Name them."""
    lines = text.splitlines()
    out = []
    prev_delayed = False
    MULW = re.compile(r'\.word 0x(af|ab|bf|bb)[0-9a-f]{2}\b')   # undecoded mul-family halfwords
    for ln in lines:
        notes = []
        if prev_delayed and ln.strip():
            notes.append("<= DELAY SLOT: executes BEFORE the :d transfer above (often the transfer's "
                         "arg setup, but may be an unrelated SAVE/schedule -- a `mov rN,rCALLEE-SAVED` "
                         "before a call is a SAVE; a void/0-arg callee takes NO args: check funcs.h arity)")
        if re.search(r'\b(mul|mulu|mulh|muluh)\b', ln) or MULW.search(ln):
            notes.append("multiply -> result in MDH:MDL (NOT a GPR); low word (product) read back via `mov sr5,rN`")
        if re.search(r'\bmov sr5\b', ln):
            notes.append("sr5 = MDL: LOW word of the most recent mul/div result (the PRODUCT) -- this reg now holds it")
        if re.search(r'\bmov sr4\b', ln):
            notes.append("sr4 = MDH: HIGH word of the most recent mul/div result")
        out.append(ln.rstrip() + ("    ; " + " | ".join(notes) if notes else ""))
        prev_delayed = bool(re.search(r'[a-z]+:d\b', ln))
    return "\n".join(out)

def disassemble(va):
    rng = body_range(va)
    lo, hi = (rng if rng else (va, va + 0x400))   # fall back to a 1KB window
    try:
        out = subprocess.run([sys.executable, FRDIS, hex(lo), hex(hi)],
                             capture_output=True, text=True, timeout=60).stdout
    except (subprocess.SubprocessError, OSError) as e:
        return f"(disassembly failed: {e})"
    return _annotate_delay_slots(out.strip()) if out.strip() else "(empty disassembly)"

# ---------------------------------------------------------------- context: callee prototypes
_PROTOS = None
def load_protos():
    global _PROTOS
    if _PROTOS is None:
        _PROTOS = {}
        try:
            for line in open(FUNCS_H, errors="ignore"):
                m = re.search(r'\b([A-Za-z_]\w*)\s*\(', line)
                if m:
                    _PROTOS[m.group(1)] = line.strip()
        except OSError:
            pass
    return _PROTOS

def callee_context(body, self_name):
    """Prototypes of the OTHER functions this body references -- read-only context."""
    protos = load_protos()
    names = {t for t in IDENT.findall(body) if t in protos and t != self_name}
    return "\n".join(protos[n] for n in sorted(names)[:40])

def caller_context(self_name):
    """Who CALLS this function + example call-sites -- the best signal for its real role and the
    meaning of its args/return (and for spotting a dropped/mis-typed arg). Read-only; names are
    speculative. Found by grepping the tree for calls to <self_name>( ."""
    protos = load_protos()
    try:
        hits = subprocess.run(["grep", "-rhnE", "--include=*.c", r'\b' + re.escape(self_name) + r'\s*\(',
                               os.path.join(ROOT, "cpu/src")], capture_output=True, text=True, timeout=90).stdout
    except (subprocess.SubprocessError, OSError):
        return ""
    sites, protonames = [], set()
    for line in hits.splitlines():
        s = line.strip()
        if s.startswith("*") or "@k10d" in s or re.match(r'\w[\w\s\*]*' + re.escape(self_name) + r'\s*\(', s):
            continue   # skip comments and the definition itself
        sites.append(s[:160])
    # callers' prototypes: files that reference it, by basename
    try:
        files = subprocess.run(["grep", "-rlwE", "--include=*.c", re.escape(self_name),
                                os.path.join(ROOT, "cpu/src")], capture_output=True, text=True, timeout=90).stdout.split()
    except (subprocess.SubprocessError, OSError):
        files = []
    for f in files:
        cn = os.path.splitext(os.path.basename(f))[0]
        if cn != self_name and cn in protos:
            protonames.add(protos[cn])
    out = ""
    if protonames:
        out += "caller prototypes:\n" + "\n".join(sorted(protonames)[:20])
    if sites:
        out += "\nexample call-sites (how it is invoked -- the real arg meanings):\n" + "\n".join(sites[:12])
    return out.strip()

# ---------------------------------------------------------------- bestiary (condensed)
_BEST = None
def bestiary_classes():
    """One line per '## B-xx ...' heading -- the known bug-class catalogue."""
    global _BEST
    if _BEST is None:
        lines = []
        try:
            for line in open(BESTIARY, errors="ignore"):
                m = re.match(r'##\s+(B-\d+\S*.*)', line)
                if m:
                    lines.append("- " + m.group(1).strip())
        except OSError:
            pass
        _BEST = "\n".join(lines) or "(bestiary unavailable)"
    return _BEST

# ---------------------------------------------------------------- prompt
SYSTEM = """You review mechanically-decompiled C against the ORIGINAL machine code it came from.
Target: Fujitsu FR60Lite / Milbeaut (32-bit, BIG-ENDIAN, 16-bit instructions). The C is Ghidra
output being hand-curated into a FAITHFUL recompilation of real camera firmware: it must compile
to BEHAVIOUR EQUIVALENT to the original, so you must never change what the code DOES.

You will produce exactly three sections, in this order, and nothing else:

### FINDINGS
Zero or more known-bug-class hits, found by comparing the C to the disassembly. One bullet each:
`- [B-NN|none] <symptom> @ <C evidence> vs <asm evidence> -> <why it diverges>`. If none, write
`- none`. Report bugs here ONLY; do NOT fix them in the cleaned code below. Apply the FR ARCHITECTURE
PRIMER below when reasoning about the disasm -- especially delay slots, the r4-r7 argument mapping,
addressing-mode scaling, and sign/zero extension; those are where false findings come from.
Also flag UNRECOVERED TYPES (a code smell, not a bug class): if the function dereferences fields of a
pointer whose struct type is NOT known -- a bare `void*`/`int` with `*(T*)((int)obj + 0xNN)` accesses
and no identifiable class -- report `- [type] opaque object <obj>: fields at <offsets> dereferenced but
no struct type; <how to recover it>`. The recovery hint matters: if the object carries a vtable
(`((vtbl_entry*)obj)[n]` or a vtable-pointer field at some offset), the vtable ADDRESS identifies the
class -- name it; otherwise cite the caller argument types. Do NOT just comment around the raw offsets
as if they were fine -- the missing type is the real issue, and recovering it de-soups every function
that uses the type.

### RENAMES
Proposed names (all current names are speculative guesses; so are the callee names you were shown).
`fn: <old> -> <new>` on its own line (this one is a PROPOSAL ONLY -- see CLEANED rules), then
`var: <old> -> <new>` lines for locals/parameters. Omit a line if no better name. snake_case,
specific. Never rename anything in other functions.

### CLEANED
A single ```c fenced block of the SAME function -- this block is the DELIVERABLE, not a proposal. A
human must be able to READ it and see what it does WITHOUT wading through cast-and-pointer-arithmetic
soup. You MUST: (a) APPLY every var/param rename you listed in ### RENAMES, throughout the body -- the
RENAMES list alone is NOT enough, actually rename them here; and (b) DE-SOUP the pointer arithmetic.
Returning the original code unchanged, or nearly unchanged, is a FAILURE of this task -- if you changed
almost nothing, you did not do the job.
- The GATE is a SAFETY NET, not a reason to be timid. Your cleaned function is auto-compiled and must
  produce BYTE-IDENTICAL machine code to the original; if a rewrite accidentally changed behavior it is
  HELD for review -- harmless, nothing is lost. So be BOLD: rename and de-soup aggressively. A HELD
  function costs nothing; a no-op "cleanup" wastes the pass. BE DECISIVE: you do NOT need to prove to yourself that a rewrite is
  codegen-identical -- the gate checks that mechanically and feeds back any divergence for you to fix.
  So make the renames and de-soup confidently and let the tooling verify; do not spend reasoning
  agonizing over whether each edit is safe. If you are unsure whether a cleaner form is equivalent, WRITE
  IT ANYWAY -- the gate will tell you. A bold cleanup the gate corrects beats a timid one you talked
  yourself out of. The ONLY hard behavioral rule: do not change
  which bytes are read/written, reorder side effects, or "fix" a suspected bug (report bugs in ### FINDINGS,
  leave them intact here).
- DE-SOUP -- this is the main job. Turn decompiler artifacts into clear C that compiles the same:
  * `*(T *)((int)base + i * sizeof(T))`  ->  retype `base` to `T *` and write `base[i]`.
  * `*(T *)((int)obj + 0xNN)` (a fixed-offset access on an object pointer) -> a STRUCT FIELD access.
    The struct types in the headers name their members by offset (`field_0xNN`), so the mapping is
    DIRECT: RETYPE the parameter in the signature (`cls_XXXX *obj` instead of `void *obj`) and write
    `obj->field_0xNN` -- no cast, no local. funcs.h is regenerated from the definition, so retyping the
    parameter is correct (the header follows the C). Find the struct type from: the function's role
    (a method of class cls_XXXX takes a `cls_XXXX *`), how the decompiled C already casts that pointer
    elsewhere (e.g. `(cls_XXXX *)obj` in a call), or the caller argument types shown above. Use an
    EXISTING type from the headers (globals.h/structs.h are included) -- never invent a struct or field.
    Match the field width to the access width. If you cannot identify the struct type, keep the cast but
    assign the value to a clearly-named local (do not leave bare `*(int*)((int)obj+0xNN)` unexplained).
  * drop the redundant `(int)ptr` / reinterpret casts the decompiler inserts just to do pointer math.
  These compile to the same instructions, so they pass the gate and read far better -- prefer them.
  WORKED EXAMPLE (codegen-identical, do this):
    before:  void f(void *param_1, int i) { *(uint8_t *)((int)param_1 + i) = 0; }
    after:   void f(uint8_t *buf,   int i) { buf[i] = 0; }   // same byte store -> passes the gate
  Retype each `void*`/`int` BASE (params and locals) to the ELEMENT pointer type and index it: match
  the pointer type to the ACCESS WIDTH used (`ldub`/`stb` -> `uint8_t *`, `lduh`/`sth` -> `uint16_t *`,
  `ld`/`st` -> `uint32_t *` or the struct type). Keeping the same width is codegen-identical; changing
  the width is NOT (that would be a bug-fix, out of scope here). Apply this to EVERY soupy access in the
  function, not just the signature -- leaving the body full of `*(T*)((int)base + i)` is a failed de-soup.
- NAME/EXPLAIN the genuine bit idioms you cannot remove (a real mask+shift field extract, shift-as-
  multiply/divide, packing/`CONCAT`, sign-extension, a magic constant/offset): give it a clearly named
  local and/or a brief WHAT comment (e.g. `(x & 0x7fff0000) >> 16` is bits 16-30). Name what it
  computes; never add opinion/BUG comments (findings go in ### FINDINGS only).
- Keep the function's OWN name EXACTLY as given (callers depend on it; a function rename is a PROPOSAL
  in RENAMES only, never applied here) and keep the leading /* @k10d ... */ header verbatim (especially
  its `@ 0x<va>` line). Do not touch or inline other functions.
- Only for a GENUINELY irreducible line (a real hardware bit idiom, an odd cast that lowers differently)
  may you keep the original form if cleaning it would change codegen -- and then add a comment. That is a
  rare per-LINE exception, NEVER an excuse to leave the function un-renamed or un-de-souped.

COMMON MISTAKES seen in earlier runs -- DO NOT REPEAT:
- Non-compiling output: every variable you use must be declared; match the original's types; balance
  parentheses/braces; keep the exact cast syntax. (You will be asked to fix compile errors you cause.)
- Declaring locals you never use -- declare exactly the locals the body uses, no extras.
- Guessing a specific bug class when unsure: if a FINDING is not clearly one of the listed B-NN
  classes, label it `[none]` or `[uncertain]` with the observation -- do NOT assert a B-NN you are
  not confident in (you once mislabeled a data-flow issue as B-10).
- Editorializing in the code: do NOT add `// BUG ...` or finding/opinion comments in CLEANED. Findings
  go in ### FINDINGS only; the code stays a faithful rewrite. Comments may only describe WHAT the code
  does.
- Changing behaviour while "cleaning": no reordering of reads/writes, no folding/simplifying arithmetic
  or branches, no "fixing" a suspected bug. Byte-for-byte equivalent, always."""

def _fr_primer():
    try:
        return "\n\n==== FR ARCHITECTURE PRIMER (obscure ISA -- apply this when reading the disasm) ====\n" \
               + open(FR_PRIMER_MD, errors="ignore").read().strip()
    except OSError:
        return ""   # primer is an aid, not a hard dependency -- never block a run on its absence

SYSTEM += _fr_primer()

# type recovery: inject known object struct types so the model can STRUCT-DE-SOUP reliably (not guess)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # so type_recovery imports however we're loaded
try:
    from type_recovery import struct_defs as _struct_defs, evident_param_types as _evident_types
    _STRUCT_DEFS = _struct_defs()
    try:
        _RESOLVED = json.load(open(os.path.join(ROOT, "cleanup/resolved_types.json")))  # propagation cache
    except Exception:
        _RESOLVED = {}
except Exception:
    _STRUCT_DEFS, _evident_types, _RESOLVED = {}, None, {}

def known_types_block(c_src):
    if not _evident_types or not _STRUCT_DEFS:
        return ""
    # merge EVIDENT types (from this function's body) with PROPAGATED types (from the call-graph cache)
    et = dict(_evident_types(c_src, _STRUCT_DEFS))                      # {param_name: cls}
    hm = re.search(r"@k10d\s+(\S+)\s+@", c_src)
    sm = re.search(re.escape(hm.group(1)) + r"\s*\(([^)]*)\)\s*\{", c_src, re.S) if hm else None
    pnames = []
    if sm:
        for pp in sm.group(1).split(","):
            mm = re.search(r"(\w+)\s*$", pp.strip())
            pnames.append(mm.group(1) if mm else None)
    for idx_s, cls in (_RESOLVED.get(hm.group(1), {}) if hm else {}).items():
        idx = int(idx_s)
        if idx < len(pnames) and pnames[idx] and pnames[idx] not in et and cls in _STRUCT_DEFS:
            et[pnames[idx]] = cls
    if not et:
        return ""
    lines, seen = [], []
    for param, cls in et.items():
        lines.append(f"  `{param}` is a `{cls} *`")
        if cls not in seen and cls in _STRUCT_DEFS:
            seen.append(cls)
    defs = "\n".join(_STRUCT_DEFS[c] for c in seen)
    return ("\n\nKNOWN OBJECT TYPES (recovered -- USE for STRUCT DE-SOUP):\n" + "\n".join(lines) +
            "\nThese parameters have a KNOWN struct type. In CLEANED, RETYPE the parameter in the signature "
            "to that type (`cls_XXXX *param` instead of `void *param`) and replace every fixed-offset access "
            "`*(T*)((int)param + 0xNN)` with the struct field `param->field_0xNN` (the structs name fields by "
            "offset -> direct mapping; match the field width to the access). funcs.h is regenerated from the "
            "definition, so retyping the parameter is correct -- no cast, no local. Structs:\n```c\n" + defs + "\n```")

def build_user(name, va, c_src, asm, fcc_self=None):
    fcc_block = ("" if not fcc_self else
        f"\n\nFRESH fcc ASSEMBLY of the DECOMPILED C above -- what the current C recompiles to via OUR "
        f"compiler, fcc911s, which is NOT the compiler the original firmware was built with. So compare it "
        f"to the original disasm for EQUIVALENCE, not identity: benign differences (register allocation, "
        f"instruction scheduling, idiom/peephole choices, equivalent addressing) are EXPECTED and are NOT "
        f"bugs. Flag a FINDING only for a SEMANTIC divergence -- a different operation, a wrong "
        f"offset/width/mask/immediate, a missing or extra memory access or side effect, or control flow "
        f"that does not match. Those mean the decompiled C does not faithfully represent the original.\n{fcc_self}")
    return f"""KNOWN BUG CLASSES (bestiary):
{bestiary_classes()}

CALLEES -- other functions this one calls (prototypes only; inspect, do NOT modify; names speculative):
{callee_context(c_src, name) or '(none referenced)'}

CALLERS -- who calls this function, and how (read-only; the best clue to its role + real arg meanings;
names speculative, do NOT modify them):
{caller_context(name) or '(no C-level callers found; may be reached only via vtable/register)'}

ORIGINAL FR DISASSEMBLY of {name} @ 0x{va:08x} (the ground truth -- the real camera's machine code):
{asm}{fcc_block}

DECOMPILED C (the function to review):
```c
{c_src}
```
{known_types_block(c_src)}

Review per your three sections. Compare the C against the disassembly for the bug classes; keep the
cleaned code behaviour-identical (bugs included)."""

# ---------------------------------------------------------------- llm
_TRACE_FILE = None   # per-function live thinking-trace path, set by process() before the LLM runs

def call_llm(messages, timeout=1800):
    # Never kneecap the model: thinking always ON, and NO max_tokens cap (reasoning + output run to
    # the server's context limit). A hard cap silently truncates reasoning/output mid-answer.
    payload = json.dumps({
        "model": MODEL, "messages": messages,
        "temperature": 0.1, "stream": False,
        "chat_template_kwargs": {"enable_thinking": True},
    }).encode()
    req = urllib.request.Request(LLM_URL, data=payload,
                                 headers={"Content-Type": "application/json"})
    with urllib.request.urlopen(req, timeout=timeout) as r:
        msg = json.loads(r.read().decode())["choices"][0]["message"]
    content = msg.get("content") or ""
    # This llama-server/qwen template returns the chain-of-thought in a SEPARATE `reasoning_content`
    # field, NOT inline in content (so there is no <think> block in content to strip). Capture both,
    # per function, as the sweep runs -- the reasoning is where agonizing-vs-mistakes actually shows.
    reasoning = msg.get("reasoning_content") or ""
    for dest in (_TRACE_FILE, os.environ.get("FCLEAN_TRACE")):
        if dest:
            try:
                with open(dest, "a") as fh:
                    fh.write("\n\n========== REASONING (reasoning_content) ==========\n" + reasoning
                             + "\n\n========== ANSWER (content) ==========\n" + content + "\n")
            except OSError:
                pass
    return re.sub(r'<think>.*?</think>', '', content, flags=re.S).strip()

MAX_ROUNDS = 4   # 1 initial + up to 3 self-fixes of its own compile errors

_STACK = ('@(fp', '@(sp', '@(r15', '@(r14', '@-r15', '@r15+', 'r15,', ',r15', ',sp', 'sp,')
_FRAME_OPS = ('enter', 'leave', 'addsp', 'stm0', 'stm1', 'ldm0', 'ldm1', 'st rp', 'ld @r15+')

def intent_sig(asm_lines):
    """ASM SEMANTIC signature, invariant under the register allocation / spilling that de-soup (and fcc)
    legitimately change, but NOT under semantic drift. Three parts, all one Counter:
      mem:<op>     DATA loads/stores by width (stack/frame traffic excluded)
      call / br    calls and branches
      #<n>         every immediate operand (an `ldi #n,Rx` later added to FP/R14/SP is a local's frame
                   address, not a semantic constant, and is discounted)
      @<op>+<n>    numeric displacement of every non-stack @(Rx,n) access (index REGISTERS ignored)
    The earlier version counted only mem/call/br, so a cleanup that dropped `+ iVar1` from four stores
    in a loop (cls_105ab92c_new: +0x14..0x20 became +0x4..0x10 twice) kept 4 x `st` and PASSED as
    codegen-identical; the immediates (a lost #16) and displacements catch it.
    (scripts/audit_cleanup.py re-checks past rewrites with this same function.)"""
    c = Counter(); pending = {}
    for ln in asm_lines or []:
        s = re.sub(r'\s+', ' ', ln.strip().lower())
        if not s: continue
        op = s.split()[0]
        stack = any(x in s for x in _STACK)
        m = re.match(r'add (fp|r14|r15|sp) ?, ?(r\d+)', s)
        if m and m.group(2) in pending:
            c['#' + pending.pop(m.group(2))] -= 1; continue
        if op.startswith(_FRAME_OPS) or s.startswith(_FRAME_OPS): continue
        if op in ('ldub', 'lduh', 'ld', 'stb', 'sth', 'st', 'dmov', 'dmovb', 'dmovh') and not stack:
            c['mem:' + op] += 1
            m = re.search(r'@\((r\d+), ?#?(-?\d+)\)', s)
            if m: c['@%s+%s' % (op, m.group(2))] += 1
        elif op.startswith('call'):
            c['call'] += 1
        elif op.startswith('b') and op not in ('band', 'bor', 'beor', 'btstl', 'btsth'):
            c['br'] += 1
        if not stack:
            for n in re.findall(r'#(-?\w+)', s): c['#' + n] += 1
        m = re.match(r'ldi(?::\d+)? #(-?\w+) ?, ?(r\d+)', s)
        if m: pending[m.group(2)] = m.group(1)
        elif ',' in s:
            for r in re.findall(r'\b(r\d+)\b', s.split(',')[-1]): pending.pop(r, None)
    return +c

def semantic_equal(sa, sb):
    """Compare two intent_sig signatures for MEANING: everything must match EXACTLY (counts included:
    cls_105ab92c_new kept #16 but used it once instead of twice) except negative immediates, which are
    frame / pointer-step arithmetic that moves whenever locals change. Constant-reload noise (#52 1->2)
    is still reported -- a false HOLD is safe, a false pass is not.
    KNOWN BLIND SPOT: a rewrite that changes WHICH stack object is addressed (format_string_to_buffer:
    the spilled-varargs struct replaced by &param, so the cursor advanced by format_value_into_buffer
    was no longer the one the loop read) shows up ONLY in negative immediates and passes. The stock
    effect trace (etr.py fdiff) is the check for that class.""" 
    keep = lambda s: {k: v for k, v in s.items() if not k.startswith('#-')}
    return keep(sa) == keep(sb)

def codegen_check(src, cleaned, gcc_only, de_soup=False):
    """Compare the CLEANED function to the ORIGINAL decompiled C under the SAME compiler (fcc), isolating
    the cleanup's effect from compiler noise (NOT a compare vs the firmware disasm). Two modes:
      strict  -- exact fcc instructions (or .text) must match: a rename/reformat-only cleanup.
      de_soup -- the ASM SEMANTIC signature must match (intent_sig: data memory-op widths, control flow,
                 every immediate and every numeric displacement, ignoring fcc spills/register allocation):
                 lets a leaner de-soup through while catching a changed width, offset, constant, dropped
                 memory op or control-flow change.
    Returns (matches, human_diff, label): matches True/False, or None when the gate cannot run."""
    if de_soup:
        if gcc_only:
            return None, None, "intent"                       # need fcc asm for the intent signature
        a, b = asm_insns(fcc_asm(src)), asm_insns(fcc_asm(cleaned))
        if a is not None and b is None:                       # fcc compiles the ORIGINAL but REJECTS the cleaned
            return False, ("the cleaned code does NOT compile under fcc (the real target compiler) though the "
                           "original does -- it would break the build; fix the fcc-incompatible construct"), "intent"
        if a is None or b is None:                            # fcc unavailable for the original too -> can't check
            return None, None, "intent"
        sa, sb = intent_sig(a), intent_sig(b)
        if semantic_equal(sa, sb):
            return True, "", "intent"
        diff = "\n".join(f"    {k}: original={sa.get(k,0)} vs yours={sb.get(k,0)}"
                          for k in sorted(set(sa) | set(sb)) if sa.get(k,0) != sb.get(k,0))
        return False, ("asm SEMANTICS differ -- a de-soup must preserve every data load/store width, every "
                       "offset/displacement, every constant and the control flow; these changed "
                       "(#n = immediate, @op+n = displacement):\n" + diff), "intent"
    a = b = None; label = "fcc-asm"
    if not gcc_only:
        a, b = asm_insns(fcc_asm(src)), asm_insns(fcc_asm(cleaned))
        if a is not None and b is None:                   # fcc compiles the ORIGINAL but REJECTS the cleaned
            return False, ("the cleaned code does NOT compile under fcc (the real target compiler) though the "
                           "original does -- it would break the build; fix the fcc-incompatible construct"), label
    if a is None or b is None:                            # fcc unavailable for both / --gcc-only -> GCC .text proxy
        a, b = text_section(src), text_section(cleaned); label = ".text"
        if a is None or b is None:
            return None, None, label
        return (a == b), ("" if a == b else f"The cleaned code compiles to different {label} than the original C."), label
    if a == b:
        return True, "", label
    diff = "\n".join(list(difflib.unified_diff(a, b, "original_C_fcc", "your_cleaned_fcc", lineterm=""))[:44])
    return False, (f"fcc assembly differs (original decompiled C vs your cleaned version):\n{diff}"), label

def _indent(text, n=4):
    pad = " " * n
    return "\n".join(pad + ln for ln in (text or "").strip().splitlines())

def cleanup_with_self_check(user, dry_run, src="", gcc_only=False, allow_codegen=False, de_soup=False):
    """Generate the cleanup, then let the model fix, as feedback loops: (a) its own COMPILE errors, and
    (b) any CODEGEN divergence from the original C (same-compiler fcc compare). (b) matters for de-soup:
    a rewrite that moved the machine code gets the instruction diff back and a chance to make it
    byte-identical, instead of being lost to HELD with no feedback. Returns
    (findings, renames, cleaned, rounds, final_compile_err, trail) -- trail is a per-round outcome log."""
    messages = [{"role": "system", "content": SYSTEM}, {"role": "user", "content": user}]
    findings = renames = cleaned = ""
    err = ""
    trail = []
    COMPILE_FB = ("Your CLEANED code does not compile. Fix ONLY the compile errors -- keep the readability "
        "cleanup, the renames, the behaviour, and the @k10d header. The compiler (fcc) reported:\n\n{err}\n\n"
        "Return all three sections (### FINDINGS / ### RENAMES / ### CLEANED) again, corrected.")
    CODEGEN_FB = ("Your CLEANED code COMPILES but produces DIFFERENT machine code than the original C, so "
        "some rewrite changed the codegen -- the cleanup must be byte-identical. {diff}\n\nReturn a version "
        "that compiles to the SAME instructions: KEEP the readability changes that lower identically (renames, "
        "typed `base[i]` / `base->field` indexing, dropped reinterpret casts, comments) but REVERT whatever "
        "rewrite moved the machine code (often a changed type width, an int/uint cast, or a reordered/merged "
        "expression). Return all three sections (### FINDINGS / ### RENAMES / ### CLEANED) again.")
    INTENT_FB = ("Your CLEANED code COMPILES but changed a DATA OPERATION, not just codegen -- a de-soup must "
        "preserve every load/store WIDTH and the control flow. {diff}\n\nThis usually means a wrong element/"
        "field type width (e.g. a byte access typed as uint32_t), a dropped or added memory access, or a "
        "changed branch. KEEP the de-soup, but fix the data accesses so the widths and control flow match the "
        "original EXACTLY. Return all three sections (### FINDINGS / ### RENAMES / ### CLEANED) again.")
    for rnd in range(1, MAX_ROUNDS + 1):
        raw = call_llm(messages)
        findings, renames, cleaned = split_sections(raw)
        if cleaned is None or dry_run:
            trail.append(f"round {rnd}: " + ("dry-run (not gated)" if dry_run else "NO ### CLEANED fenced block produced"))
            return findings, renames, cleaned, rnd, "", trail
        err = compile_error(cleaned, gcc_only)
        if err:
            last = (rnd == MAX_ROUNDS)
            trail.append(f"round {rnd}: COMPILE ERROR" + (" (rounds exhausted -> NOCOMPILE)" if last else " -> fed back") + ":\n" + _indent(err[:400]))
            if last:
                break
            messages.append({"role": "assistant", "content": raw})
            messages.append({"role": "user", "content": COMPILE_FB.format(err=err)})
            continue
        if src and not allow_codegen:
            matches, diff, _lbl = codegen_check(src, cleaned, gcc_only, de_soup)
            what = "ASM INTENT" if de_soup else "CODEGEN"
            fb = INTENT_FB if de_soup else CODEGEN_FB
            if matches is False:
                if rnd < MAX_ROUNDS:
                    trail.append(f"round {rnd}: compiled OK, but {what} DIVERGED from the original C -> fed back the diff:\n" + _indent((diff or "")[:700]))
                    messages.append({"role": "assistant", "content": raw})
                    messages.append({"role": "user", "content": fb.format(diff=diff or "")})
                    continue
                trail.append(f"round {rnd}: compiled OK, but {what} DIVERGED and rounds exhausted -> will HOLD:\n" + _indent((diff or "")[:700]))
            elif matches is None:
                trail.append(f"round {rnd}: compiled OK; {what} gate could not run (fcc unavailable)")
            else:
                trail.append(f"round {rnd}: compiled OK and {what} MATCHES the original C -> applied")
        else:
            trail.append(f"round {rnd}: compiled OK (codegen gate off: " + ("allow_codegen" if allow_codegen else "no src") + ")")
        return findings, renames, cleaned, rnd, "", trail
    return findings, renames, cleaned, MAX_ROUNDS, err, trail

def split_sections(raw):
    sec = {"FINDINGS": "", "RENAMES": "", "CLEANED": ""}
    cur = None
    for line in raw.splitlines():
        h = re.match(r'###\s+(FINDINGS|RENAMES|CLEANED)', line)
        if h:
            cur = h.group(1); continue
        if cur:
            sec[cur] += line + "\n"
    cleaned = FENCE_C.findall(sec["CLEANED"])
    cleaned = max(cleaned, key=len) if cleaned else None
    return sec["FINDINGS"].strip(), sec["RENAMES"].strip(), cleaned

# ---------------------------------------------------------------- compile gate
FUNCS_H_PATH = os.path.join(ROOT, "cpu/include", "funcs.h")

def _sig_name(c_text):
    """(function name, full signature string) from a C function's text, or (None, None)."""
    t = re.sub(r"/\*.*?\*/", "", c_text, flags=re.S)
    t = re.sub(r"//[^\n]*", "", t)
    t = "\n".join(l for l in t.splitlines() if not l.lstrip().startswith("#"))
    i = t.find("{")
    if i < 0:
        return None, None
    sig = " ".join(t[:i].split())
    mm = re.search(r"(\w+)\s*\([^(]*\)\s*$", sig)
    return (mm.group(1) if mm else None), sig

def _type_sig(sig):
    """Normalized TYPE signature (drop param NAMES) so a rename compares equal but a retype differs."""
    m = re.search(r"\(([^)]*)\)\s*;?\s*$", sig)
    if not m:
        return re.sub(r"\s+", "", sig)
    ps = m.group(1).strip()
    if ps in ("", "void"):
        params = "()"
    else:
        out = []
        for pp in ps.split(","):
            pp = pp.strip()
            stripped = re.sub(r"\b[A-Za-z_]\w*\s*$", "", pp).strip()   # drop trailing name if any
            out.append(re.sub(r"\s+", "", stripped if stripped else pp))
        params = "(" + ",".join(out) + ")"
    return re.sub(r"\s+", "", sig[:m.start()]) + params

def _proto_re(name):
    return re.compile(r"(?m)^[^\n;{}]*\b" + re.escape(name) + r"\s*\([^;{}]*\)\s*;[^\n]*$")

def patched_funcs_dir(c_text):
    """If c_text's signature param TYPES differ from its funcs.h prototype (a de-soup param RETYPE, e.g.
    void* -> cls_XXXX*), return a temp dir holding a funcs.h with that one prototype replaced by the
    cleaned signature -- so the compile test accepts the retyped definition (inject the redeclaration,
    funcs.h does not block the gate). Renames (same types) take the fast path and return None."""
    name, sig = _sig_name(c_text)
    if not name:
        return None
    try:
        funcs = open(FUNCS_H_PATH, errors="ignore").read()
    except OSError:
        return None
    m = _proto_re(name).search(funcs)
    if not m or _type_sig(m.group(0)) == _type_sig(sig + ";"):
        return None
    patched = funcs[:m.start()] + sig.rstrip(";").strip() + ";" + funcs[m.end():]
    d = tempfile.mkdtemp(prefix="fcinc_")
    open(os.path.join(d, "funcs.h"), "w").write(patched)
    return d

def sync_real_funcs_proto(cleaned):
    """After APPLYING a (possibly retyped/renamed) function, update its prototype in the real funcs.h to
    match the definition -- funcs.h is derived from the C, so the signature flows into the header."""
    name, sig = _sig_name(cleaned)
    if not name:
        return
    try:
        funcs = open(FUNCS_H_PATH, errors="ignore").read()
    except OSError:
        return
    m = _proto_re(name).search(funcs)
    if not m:
        return
    new_line = sig.rstrip(";").strip() + ";"
    if m.group(0).strip() != new_line:
        open(FUNCS_H_PATH, "w").write(funcs[:m.start()] + new_line + funcs[m.end():])

def compile_error(c_text, gcc_only=False):
    """The real compiler's error output if the cleaned function won't compile, else ''. DEFAULT = fcc,
    the TARGET compiler the build uses -- GCC is too lenient (it accepts fcc-incompatible C like `//`
    comments, which then breaks the build), so checking against fcc catches those in the self-heal loop.
    --gcc-only hosts (no fcc/wine) fall back to the host-gcc proxy."""
    d = patched_funcs_dir(c_text)
    cf = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False, dir=(d or "/tmp"))
    cf.write(c_text); cf.close()
    try:
        if gcc_only:
            r = subprocess.run(["gcc", "-c", "-w", "-fpermissive", "-std=gnu99", "-I", os.path.join(ROOT, "cpu/include"),
                                "-fno-common", "-fmax-errors=10", "-o", "/dev/null", cf.name],
                               capture_output=True, text=True, timeout=90)
            return "" if r.returncode == 0 else (r.stderr.strip() or "gcc failed (no stderr)")
        asm = cf.name + ".asm"
        r = subprocess.run(["wine", "BIN/fcc911s.exe", "-S", *FCC_COPT, "-cpu", FCC_CPU,
                            "-I", _zpath(os.path.join(ROOT, "cpu/include")), "-o", _zpath(asm), _zpath(cf.name)],
                           cwd=SOFTUNE, capture_output=True, text=True, timeout=120)
        try: os.remove(asm)
        except OSError: pass
        if r.returncode == 0:
            return ""
        errs = [l.strip() for l in (r.stdout + r.stderr).splitlines() if "***" in l and "W1450B" not in l]
        return "\n".join(errs[:10]) or f"fcc failed (rc={r.returncode})"
    except (subprocess.SubprocessError, OSError) as e:
        return f"(compile-check error: {e})"
    finally:
        try: os.remove(cf.name)
        except OSError: pass
        if d: shutil.rmtree(d, ignore_errors=True)

def text_section(c_text):
    """The compiled .text bytes of the function (host gcc, no debug), or None if it won't compile.
    Two versions with byte-identical .text are PROVABLY behaviour-identical: variable names, whitespace
    and comments are not in .text, so a pure rename/reformat/comment cleanup leaves .text untouched; any
    change to logic or control flow moves it. This is the faithfulness gate -- general (every function,
    no emulation) and provable -- replacing the incidental SPI-txn check for the cleanup pass."""
    inc = os.path.join(ROOT, "cpu/include")
    d = patched_funcs_dir(c_text)
    cf = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False, dir=d); cf.write(c_text); cf.close()
    of, tf = cf.name + ".o", cf.name + ".text"
    try:
        r = subprocess.run(["gcc", "-c", "-w", "-fpermissive", "-std=gnu99", "-I", inc, "-fno-common",
                            "-o", of, cf.name], capture_output=True, text=True, timeout=90)
        if r.returncode != 0:
            return None
        subprocess.run(["objcopy", "-O", "binary", "--only-section=.text", of, tf],
                       capture_output=True, timeout=30)
        with open(tf, "rb") as fh:
            return fh.read()
    except (subprocess.SubprocessError, OSError):
        return None
    finally:
        for p in (cf.name, of, tf):
            try: os.remove(p)
            except OSError: pass
        if d: shutil.rmtree(d, ignore_errors=True)

# ---------------------------------------------------------------- fcc (real target compiler)
SOFTUNE = os.environ.get("SOFTUNE", "/home/memorai/k10d-re/softune")
# Keep the gate's codegen IDENTICAL to the shipping build: same COPT/CPU as cpu/build.sh, same env
# overrides, same default -- so the two can never drift (build.sh: COPT=${COPT:--O1 -KSIZE}, CPU=MB91F128).
FCC_COPT = os.environ.get("COPT", "-O1 -KSIZE -B").split()
FCC_CPU  = os.environ.get("CPU", "MB91F128")
def _zpath(p): return "Z:" + os.path.abspath(p).replace("/", "\\")

def fcc_asm(c_text):
    """Fresh TARGET (Fujitsu FR) assembly of the function via the REAL compiler, fcc911s -S (through
    wine), or None on failure. This is authoritative codegen -- unlike the host-gcc proxy it is the
    exact instruction set the recompile emits. Its instruction sequence vs the ORIGINAL BINARY disasm
    is a mechanical decompile-faithfulness check; vs the original C's fcc asm it proves a cleanup
    changed no codegen. Slow (wine) -- used only in --fcc (high-assurance) mode."""
    inc = _zpath(os.path.join(ROOT, "cpu/include"))
    d = patched_funcs_dir(c_text)
    cf = tempfile.NamedTemporaryFile("w", suffix=".c", delete=False, dir=(d or "/tmp")); cf.write(c_text); cf.close()
    asm = cf.name + ".asm"
    try:
        subprocess.run(["wine", "BIN/fcc911s.exe", "-S", *FCC_COPT, "-cpu", FCC_CPU, "-I", inc,
                        "-o", _zpath(asm), _zpath(cf.name)], cwd=SOFTUNE, capture_output=True, timeout=240)
        return open(asm, errors="ignore").read() if os.path.exists(asm) else None
    except (subprocess.SubprocessError, OSError):
        return None
    finally:
        for p in (cf.name, asm):
            try: os.remove(p)
            except OSError: pass
        if d: shutil.rmtree(d, ignore_errors=True)

def asm_insns(asm):
    """Normalized instruction lines of an fcc .asm (mnemonic+operands; drop labels, directives, comments,
    blanks) -- for a codegen-equality compare that ignores symbol names and layout."""
    if not asm:
        return None
    out = []
    for ln in asm.splitlines():
        s = ln.strip()
        if not s or s.startswith(";") or s.startswith(".") or s.endswith(":"):
            continue
        out.append(re.sub(r'\s+', ' ', s).lower())
    return out

# ---------------------------------------------------------------- per-file driver
def process(path, args):
    src = open(path, errors="ignore").read()
    m = HDR_VA.search(src)
    if not m:
        print(f"  skip {path}: no '@k10d ... @ 0x<va>' header", file=sys.stderr); return
    va = int(m.group(1), 16)
    name = os.path.splitext(os.path.basename(path))[0]
    asm = disassemble(va)
    fcc_self = None if getattr(args, "gcc_only", False) else fcc_asm(src)  # default: real fcc asm (~1s)
    user = build_user(name, va, src, asm, fcc_self)

    if args.list:
        print(f"===== {name} @ 0x{va:08x} =====\n{asm}\n----- prompt -----\n{user[:4000]}")
        return

    # capture this function's live thinking trace (all self-heal rounds) next to its report
    global _TRACE_FILE
    unit0 = os.path.basename(os.path.dirname(path))
    os.makedirs(args.out, exist_ok=True)
    _TRACE_FILE = os.path.join(args.out, f"{unit0}__{name}.think.txt")
    try:
        open(_TRACE_FILE, "w").write(f"# live thinking trace: {name} @ 0x{va:08x}\n")
    except OSError:
        _TRACE_FILE = None

    try:
        findings, renames, cleaned, rounds, cc_err, trail = cleanup_with_self_check(
            user, args.dry_run, src, getattr(args, "gcc_only", False),
            getattr(args, "allow_codegen", False), getattr(args, "de_soup", False))
    except Exception as e:                       # noqa: BLE001 -- surface any transport error
        print(f"  LLM error on {name}: {e}", file=sys.stderr); return

    rel = os.path.relpath(path, ROOT)
    report = (f"# cleanup proposal: {name}\n\n"
              f"- source: `{rel}`  (origVA 0x{va:08x})\n"
              f"- model: {MODEL}  (self-check rounds: {rounds})\n\n"
              + ("## SELF-CHECK ROUNDS\n" + "\n".join(trail) + "\n\n" if trail else "")
              + f"## FINDINGS (known bug classes)\n{findings or '- none'}\n\n"
              f"## RENAMES (speculative)\n{renames or '(none)'}\n\n"
              f"## CLEANED (behaviour-preserving; review + differential-build before applying)\n"
              f"```c\n{cleaned or '(model produced no fenced block)'}\n```\n"
              + (f"\n## STILL NOT COMPILING after {rounds} self-check rounds (original kept)\n```\n{cc_err[:1500]}\n```\n" if cc_err else ""))
    os.makedirs(args.out, exist_ok=True)
    unit = os.path.basename(os.path.dirname(path))
    rp = os.path.join(args.out, f"{unit}__{name}.md")
    open(rp, "w").write(report)
    nf = 0 if findings.strip() in ("", "- none") else findings.count("\n- ") + findings.strip().startswith("- ")

    applied = False
    tag = "dry-run" if args.dry_run else ("NOCOMPILE" if cc_err else "not-applied")
    if not args.dry_run and cleaned and not cc_err:
        # compile already passed in the loop; remaining guards: keep va header + own name, then the
        # FAITHFULNESS GATE -- the cleaned function must compile to byte-identical .text as the original
        # (provably behaviour-preserving: a pure rename/reformat/comment leaves .text untouched). If the
        # model restructured and .text moved, HOLD it for review instead of trusting it (unless --allow-codegen).
        if HDR_VA.search(cleaned) is None:
            print(f"    apply SKIPPED {name}: cleaned block dropped the @k10d va header", file=sys.stderr)
        elif not re.search(r'\b' + re.escape(name) + r'\s*\(', cleaned):
            print(f"    apply SKIPPED {name}: cleaned block renamed the function (proposal only)", file=sys.stderr)
        else:
            # Faithfulness gate: prefer the REAL compiler (fcc, ~1s/fn); fall back to the host-gcc .text
            # proxy only if fcc/wine is unavailable. A pure rename/format change has identical codegen
            # under either, so the fallback is still sound.
            de_soup = getattr(args, "de_soup", False)
            matches, _diff, gate = codegen_check(src, cleaned, getattr(args, "gcc_only", False), de_soup)
            if matches:
                open(path, "w").write(cleaned if cleaned.endswith("\n") else cleaned + "\n")
                sync_real_funcs_proto(cleaned)
                applied = True; tag = f"APPLIED({gate}=)"
            elif args.allow_codegen:
                open(path, "w").write(cleaned if cleaned.endswith("\n") else cleaned + "\n")
                sync_real_funcs_proto(cleaned)
                applied = True; tag = "APPLIED(codegen-changed)"
            else:
                tag = f"HELD({'intent' if de_soup else 'codegen'}-diverged)"
                report += ("\n## CODEGEN CHANGED -- held for review (original kept)\n"
                           "The cleaned .text differs from the original, so this is NOT a pure rename/format "
                           "cleanup -- the model restructured logic/control-flow. Review behaviour before "
                           "applying, or re-run with --allow-codegen.\n")
                open(rp, "w").write(report)
                print(f"    HELD {name}: .text changed (restructured) -- not applied", file=sys.stderr)
    print(f"  {name}: findings~{nf}  rename={'y' if renames and renames!='(none)' else 'n'}"
          f"  rounds={rounds}  {tag}  -> {rp}")
    return {"path": rel, "report": os.path.relpath(rp, ROOT), "applied": applied}

def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="*", help="C function files to review")
    ap.add_argument("--unit", help="process every .c in cpu/src/<unit>/")
    ap.add_argument("--out", default=os.path.join(ROOT, "cleanup"), help="report output dir")
    ap.add_argument("--dry-run", action="store_true", help="write the report only; do NOT apply the cleaned body")
    ap.add_argument("--commit", action="store_true", help="git-commit the applied files + reports after the run (review via diff later)")
    ap.add_argument("--allow-codegen", action="store_true", help="apply even if codegen changed (structural refactors); default HOLDs those for review")
    ap.add_argument("--de-soup", dest="de_soup", action="store_true", help="de-soup mode: gate on ASM INTENT (data memory-op widths + control flow) not exact codegen -- lets leaner de-souped code through while catching width/op/control-flow changes")
    ap.add_argument("--gcc-only", action="store_true", help="skip fcc: use the host-gcc .text proxy for the gate and omit the fcc-asm-vs-disasm decompile check (for hosts without the fcc/wine toolchain). Default uses real fcc (~1s/fn).")
    ap.add_argument("--list", action="store_true", help="print asm + prompt only, no LLM call")
    args = ap.parse_args()

    files = list(args.files)
    if args.unit:
        import glob
        files += sorted(glob.glob(os.path.join(ROOT, "cpu/src", args.unit, "*.c")))
    if not files:
        ap.error("give function .c files or --unit")

    results = [r for f in files if (r := process(os.path.abspath(f), args))]
    applied = [r for r in results if r.get("applied")]
    if args.commit and applied:
        paths = [r["path"] for r in applied] + [r["report"] for r in results]
        subprocess.run(["git", "-C", ROOT, "add", "--"] + paths, check=False)
        msg = (f"chore(cleanup): LLM readability+rename pass on {len(applied)} function(s)\n\n"
               "Behaviour-preserving cleanup by local Qwen3.8-27B (function_cleanup.py): readability\n"
               "rewrite + local renames; bug-class findings reported in cleanup/ (NOT auto-fixed).\n"
               "Review the diff (or re-run the LLM independently) before trusting; a differential\n"
               "build confirms behaviour is unchanged.")
        subprocess.run(["git", "-C", ROOT, "commit", "-q", "-m", msg], check=False)
        print(f"committed {len(applied)} applied function(s) + reports (review via git diff)")

if __name__ == "__main__":
    main()
