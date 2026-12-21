#!/usr/bin/env python3
"""frame_struct.py -- give a function's Ghidra stack locals STOCK's frame layout.

Ghidra names stack locals by their offset in stock's frame (auStack_78 at -0x78, uStack_6c at -0x6c, ...) and
often splits one record into several of them: FUN_1053f8de passes auStack_78 (declared 3 words) to a callee
that fills a 0x28-byte record -- in stock that lands on uStack_6c .. bStack_59, which are the rest of the
record; fcc lays the locals out its own way, so the same writes smashed an unrelated pointer (pvStack_14) and
capture stopped creating DCIM.

  frame_struct.py [--apply] [names...]

Detect: a function where the address of a Stack_NN local escapes (&x, or an array name used as a value) while
other Stack_NN locals lie above it in stock's frame -- a callee writing past the declared size lands on them.
Rewrite: all its Stack_NN locals become fields of one struct, in stock's order, with explicit padding, so the
frame between the lowest and highest of them has stock's exact layout; every use x becomes frame_.x.
Refused (listed): a local of a type with unknown size, overlapping locals, or a field whose stock offset is
not naturally aligned for its type (fcc would pad it elsewhere).
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'uchar': 1, 'byte': 1, 'bool': 1, 'undefined': 1, 'undefined1': 1,
      'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'undefined2': 2,
      'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'long': 4, 'ulong': 4, 'undefined4': 4, 'float': 4,
      'uintptr_t': 4, 'code': 4,
      'uint64_t': 8, 'int64_t': 8, 'double': 8, 'undefined8': 8, 'longlong': 8, 'ulonglong': 8}
DECL = re.compile(r'^(\s*)((?:unsigned\s+|signed\s+|const\s+)*\w+)(\s*\*+\s*|\s+)(\w*Stack_([0-9a-f]+))\s*(\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;\s*$')

def analyse(src):
    """(start of body, end of body, [locals], escaped names) or None"""
    i = src.find('\n{')
    if i < 0: return None
    j = src.rfind('\n}')
    body = src[i:j]
    loc = []; nested = []
    for m in re.finditer(DECL.pattern, body, re.M):
        # `return iStack_1c;` / `goto x;` match the declaration pattern with a keyword as the "type": not a
        # declaration (counted as a nested one, it refused FUN_1053d3a6, whose split record then smashed its
        # saved return address on the firmware update)
        if m.group(2).split()[-1] in ('return', 'goto', 'case', 'else', 'do', 'sizeof', 'typedef'):
            continue
        # only the function's own locals (brace depth 1): a Stack_NN FIELD of a struct already in the body
        # (Ghidra's _cfg_NN, an earlier frame_ rewrite) is not a local -- treating it as one tore fields out of
        # those structs (104 functions failed to compile)
        if body.count('{', 0, m.start()) - body.count('}', 0, m.start()) != 1:
            nested.append(m.group(4)); continue
        ty, ptr, name, off, cnt = m.group(2), m.group(3).strip(), m.group(4), int(m.group(5), 16), m.group(7)
        n = int(cnt, 0) if cnt else 1
        es = 4 if ptr else SZ.get(ty.split()[-1])
        loc.append(dict(name=name, off=-off, type=ty + (' ' + ptr if ptr else ''), n=n, arr=bool(cnt),
                        es=es, size=(es * n) if es else None, line=m.group(0)))
    if len(loc) < 2: return None
    rest = body
    for l in loc: rest = rest.replace(l['line'], '')
    esc = set()
    for l in loc:
        nm = re.escape(l['name'])
        if re.search(r'&\s*%s\b' % nm, rest) or (l['arr'] and re.search(r'\b%s\b(?!\s*\[)' % nm, rest)):
            esc.add(l['name'])
    return i, j, loc, esc, nested

def plan(src):
    """('skip'|'refuse'|'rewrite', reason or None)"""
    a = analyse(src)
    if not a: return 'skip', None
    i, j, loc, esc, nested = a
    hi = max(l['off'] for l in loc)
    risky = [l for l in loc if l['name'] in esc and l['off'] < hi and
             any(o['off'] > l['off'] for o in loc if o is not l)]
    if not risky: return 'skip', None
    if nested: return 'refuse', 'stack locals already inside a struct (%s): merge by hand' % ', '.join(nested[:4])
    bad =[l['name'] for l in loc if l['size'] is None]
    if bad: return 'refuse', 'locals of unknown size: %s' % ', '.join(bad)
    loc = sorted(loc, key=lambda l: l['off'])
    for p, q in zip(loc, loc[1:]):
        if p['off'] + p['size'] > q['off']: return 'refuse', '%s overlaps %s' % (p['name'], q['name'])
    base = loc[0]['off'] - (loc[0]['off'] % 4)
    for l in loc:
        if (l['off'] - base) % min(l['es'], 4): return 'refuse', '%s at %d is not aligned for %s' % (l['name'], l['off'], l['type'])
    return 'rewrite', ', '.join(sorted(esc))

def rewrite(src):
    i, j, loc, esc, _ = analyse(src)
    loc = sorted(loc, key=lambda l: l['off'])
    base = loc[0]['off'] - (loc[0]['off'] % 4)
    fields = []; pos = base; k = 0
    for l in loc:
        if l['off'] > pos: fields.append('    uint8_t pad_%d_[%d];' % (k, l['off'] - pos)); k += 1
        decl = l['type'].replace(' *', '*')
        fields.append('    %s %s%s;' % (decl, l['name'], '[%d]' % l['n'] if l['arr'] else ''))
        pos = l['off'] + l['size']
    body = src[i:j]
    first = loc[0]['line']
    for l in loc: body = body.replace(l['line'] + '\n', '', 1) if l is not loc[0] else body
    st = ('  /* stock frame offsets %#x..%#x: these locals are one region in stock (a callee fills past the '
          'first one), laid out as there (frame_struct.py) */\n  struct {\n%s\n  } frame_;\n'
          % (-loc[0]['off'], -(pos), '\n'.join(fields)))
    body = body.replace(first + '\n', st, 1)
    for l in loc:
        body = re.sub(r'(?<![\w.])%s\b' % re.escape(l['name']), 'frame_.' + l['name'], body)
    body = body.replace('frame_.frame_.', 'frame_.')
    # the struct declaration itself must keep bare field names
    body = re.sub(r'(struct \{\n(?:.*\n)*?  \} frame_;)', lambda m: m.group(1).replace('frame_.', ''), body, count=1)
    return src[:i] + body + src[j:]


def check_sizeof(src_root=None, quiet=False):
    """Verify every frame_ / _cfg_ struct does not exceed its stock frame size and has no dangerous split pairs."""
    import subprocess
    sys.path.insert(0, HERE)
    import k10d_headers
    stock = os.environ.get("FW131", "/home/memorai/k10d-re/FWDC162B.BIN")
    env = dict(os.environ, K10D_BIN=stock)
    # Collect all functions with frame_ / _cfg_ structs (multi-function aware)
    jobs = []
    adj_bad = []
    if src_root is None:
        src_root = os.path.join(ROOT, TREE, "src")
    for fn in k10d_headers.all_c_functions(src_root):
        txt = fn.text
        if "_cfg_" not in txt and "frame_" not in txt:
            continue
        if not fn.rom_va:
            continue
        addr = fn.rom_va
        rel = f"{os.path.relpath(fn.path, ROOT)}:{fn.c_name}"
        structs = list(re.finditer(r"struct\s*\{([^}]*)\}\s*(\w+)\s*;", txt, re.S))
        ranges = []
        for m in structs:
            body, name = m.group(1), m.group(2)
            rm = re.search(r"SP-0x([0-9a-f]+)\s*\.\.\s*SP-0x([0-9a-f]+)", body)
            if not rm:
                pre = txt[max(0, m.start()-180):m.start()]
                rm = re.search(r"offsets\s+0x([0-9a-f]+)\.\.0x([0-9a-f]+)", pre)
            if rm:
                hi, lo = int(rm.group(1), 16), int(rm.group(2), 16)
                ranges.append((hi, lo, name, body))
                jobs.append((rel, addr, name, hi, lo))
        ranges.sort(reverse=True)
        for i in range(len(ranges)-1):
            hi1, lo1, n1, b1 = ranges[i]
            hi2, lo2, n2, _ = ranges[i+1]
            if lo1 == hi2:
                lines = [l.strip() for l in b1.splitlines() if l.strip() and not l.strip().startswith("/*")]
                last = lines[-1] if lines else ""
                if "[4];" in last or re.search(r"&%s\.\w+\s*\+\s*\w+" % re.escape(n1), txt):
                    adj_bad.append((rel, n1, hex(hi1), hex(lo1), n2, last))
    # Query stock frame sizes via frdis in a child process (so K10D_BIN takes effect)
    import json
    worker = r'''
import json, re, sys
sys.path.insert(0, %r)
import frdis
out = {}
for addr in sorted(set(json.load(sys.stdin))):
    pc, fsz, max_fsz, r12 = addr, 0, 0, None
    for _ in range(48):
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        pc += max(sz, 2)
        me = re.match(r'enter #(\d+)', t)
        if me: fsz += int(me.group(1))
        ms = re.match(r'stm[01] \((0x[0-9a-f]+)\)', t)
        if ms: fsz += 4 * bin(int(ms.group(1), 16)).count('1')
        if re.match(r'st (r\d+|sr1|rp),@-r15$', t): fsz += 4
        ml = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r12$', t)
        if ml: r12 = int(ml.group(1), 16)
        if t == 'sub r12,r15' and r12 is not None: fsz += r12
        ma = re.match(r'addsp #-(\d+)', t)
        if ma: fsz += int(ma.group(1))
        if fsz > max_fsz: max_fsz = fsz
        if t in ('ret', 'ret:d'): break
    out[str(addr)] = max_fsz
json.dump(out, sys.stdout)
''' % HERE
    r = subprocess.run([sys.executable, "-c", worker], input=json.dumps([j[1] for j in jobs]),
                       capture_output=True, text=True, env=env)
    if r.returncode:
        sys.exit(r.stderr[-2000:])
    fsizes = {int(k): v for k, v in json.loads(r.stdout).items()}
    over = []
    for rel, addr, name, hi, lo in jobs:
        fsz = fsizes.get(addr, 0)
        if fsz and (hi - lo) > fsz + 4:
            over.append((rel, name, hi - lo, fsz))
    if not quiet:
        print("frame_struct --check-sizeof: %d structs checked, %d exceed stock frame, %d dangerous adjacent split pairs"
              % (len(jobs), len(over), len(adj_bad)))
        for x in over:
            print("  OVER: %s %s: %d B > stock frame %d B" % x)
        for x in adj_bad:
            print("  SPLIT: %s %s(%s..%s) + %s last=%s" % x)
    return 1 if (over or adj_bad) else 0


def run_self_test():
    """Known-answer self-test for frame_struct --check-sizeof on multi-function nested-dir sources."""
    import tempfile
    # Stock VA 0x1000cda6 has a real 32-byte enter frame in FWDC162B.BIN
    va = "0x1000cda6"
    # 1. BAD: fn #2 in 2-level nested multi-func .c exceeds 32B stock frame (0x100 = 256B > 36B)
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        open(os.path.join(nested, "over.c"), "w").write(
            "/* @k10d helper @ 0x10008000 @end */\nvoid helper(void) {}\n\n"
            f"/* @k10d bad_over @ {va} @end */\n"
            "void renamed_over(void) {\n"
            "  /* stock frame offsets 0x100..0x0 */\n"
            "  struct { uint8_t buf[256]; } frame_;\n"
            "  (void)frame_;\n"
            "}\n"
        )
        assert check_sizeof(src_root=td, quiet=True) == 1, "Failed to flag OVER stock frame in fn #2"

    # 2. BAD: dangerous adjacent split pair (_cfg_1 + _cfg_2 with [4]; tail) in fn #2
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        open(os.path.join(nested, "split.c"), "w").write(
            "/* @k10d helper @ 0x10008000 @end */\nvoid helper(void) {}\n\n"
            f"/* @k10d bad_split @ {va} @end */\n"
            "void renamed_split(void) {\n"
            "  struct { /* SP-0x20 .. SP-0x10 */\n    uint8_t a[4];\n  } _cfg_1;\n"
            "  struct { /* SP-0x10 .. SP-0x00 */\n    int b;\n  } _cfg_2;\n"
            "  (void)_cfg_1; (void)_cfg_2;\n"
            "}\n"
        )
        assert check_sizeof(src_root=td, quiet=True) == 1, "Failed to flag dangerous adjacent SPLIT pair in fn #2"

    # 3. GOOD: fits within 32B stock frame, no split pair
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        open(os.path.join(nested, "good.c"), "w").write(
            "/* @k10d helper @ 0x10008000 @end */\nvoid helper(void) {}\n\n"
            f"/* @k10d good_fn @ {va} @end */\n"
            "void renamed_good(void) {\n"
            "  /* stock frame offsets 0x20..0x0 */\n"
            "  struct { int a; int b; } frame_;\n"
            "  (void)frame_;\n"
            "}\n"
        )
        assert check_sizeof(src_root=td, quiet=True) == 0, "False-flagged valid frame_ struct"

    print("PASS: frame_struct --self-test: 3/3 known-answer tests passed (OVER, SPLIT, GOOD in nested multi-func)")
    return 0


def main():
    if '--self-test' in sys.argv:
        sys.exit(run_self_test())
    if '--check-sizeof' in sys.argv:
        sys.exit(check_sizeof())
    apply = '--apply' in sys.argv; only = set(a for a in sys.argv[1:] if not a.startswith('--'))
    counts = {'rewrite': 0, 'refuse': 0}
    import k10d_headers
    for f in k10d_headers.all_c_files(os.path.join(ROOT, TREE, 'src')):
        nm = os.path.basename(f)[:-2]
        if only and nm not in only: continue
        src = open(f, errors='replace').read()
        what, why = plan(src)
        if what == 'skip': continue
        counts[what] += 1
        print('%-8s %-55s %s' % (what.upper(), os.path.relpath(f, ROOT), (why or '')[:120]))
        if what == 'rewrite' and apply:
            open(f, 'w').write(rewrite(src))
    print('%d to rewrite, %d refused' % (counts['rewrite'], counts['refuse']), file=sys.stderr)

if __name__ == '__main__':
    main()
