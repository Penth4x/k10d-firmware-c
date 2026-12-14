#!/usr/bin/env python3
"""Memory-access width: stock vs recompiled, per function, from the machine code of both.

fcc emits the same FR instruction set the Pentax compiler did, so the same decoder (frdis) reads both
images. Every load/store carries its width in the opcode (ld/st 4, lduh/sth 2, ldub/stb 1) and,
for the forms compilers use for struct fields and fixed addresses, its offset:

  ldi #off,r13 ; ld @(r13,rB),rD      field at base+off        -> key ('off', off)
  ldi #addr,rA ; sth rS,@rA          absolute (global, MMIO)  -> key ('abs', addr)
  ld @(r14,disp) / @(r15..) / @-r15 / @r15+                    frame and stack: skipped (layouts differ)

Per function, for each key and direction (load/store) the set of widths is collected on both sides.
A key the two sides access in the same direction with DIFFERENT widths is a finding: a struct field or
register the C declares wider or narrower than stock reads or writes it. Register allocation, order,
and scheduling do not matter, only (offset, width). Wider stores than stock are listed first: they
overwrite neighbours (a 32-bit store of a 16-bit white-balance gain zeroes the gain and lands the value
in the next register).

Static, all code, not just what a scenario executes. Base registers are not compared (allocation
differs), so two fields at the same offset of different structs in one function can pair up wrongly;
read each finding against the source.

Usage: check_access_widths.py [--map MAP] [--cand BIN] [--report FILE] [--zero] [name ...]
       check_access_widths.py --census ADDR,ADDR,...   stock's widths at those absolute addresses, firmware-wide
  defaults: cpu/out/firmware.map, cpu/out/candidate_FWDC162B.BIN; --zero also compares offset-0
  accesses (@rB with an unknown base: noisier).
"""
import collections, importlib.util, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

H = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(H)


def arg(flag, default):
    if flag in sys.argv:
        i = sys.argv.index(flag); v = sys.argv[i + 1]; del sys.argv[i:i + 2]; return v
    return default


MAP = arg('--map', os.path.join(ROOT, 'cpu', 'out', 'firmware.map'))
CAND = arg('--cand', os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN'))
REPORT = arg('--report', None)
ZERO = '--zero' in sys.argv
if ZERO: sys.argv.remove('--zero')
CENSUS = {int(x, 16) for x in arg('--census', '').split(',') if x}
ONLY = set(sys.argv[1:])

spec = importlib.util.spec_from_file_location('frdis', os.path.join(H, 'frdis.py'))
FD = importlib.util.module_from_spec(spec); spec.loader.exec_module(FD)
STOCK_FW = FD.FW
CAND_FW = open(CAND, 'rb').read()

# stock extents: catalog start -> (end, name)
STOCK = {}
for l in open(os.path.join(H, 'data', FUNCS_TSV)):
    if l.startswith('#'): continue
    f = l.rstrip('\n').split('\t')
    try: STOCK[int(f[0], 16)] = (int(f[2], 16) + 1, f[3])
    except (ValueError, IndexError): pass

# candidate extents: packed symbols from the link map; a function runs to the next symbol
SYM = re.compile(r'^\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+@?_(\w+)\s*$')
syms = sorted({(int(m.group(1), 16), m.group(2)) for m in map(SYM.match, open(MAP, errors='replace')) if m})
CANDF = {}
for (a, n), (b, _) in zip(syms, syms[1:]):
    if n not in CANDF and 0 < b - a < 0x10000: CANDF[n] = (a, b)

ORIG = {n: va for va, n in FD.VA2NAME.items()}          # C name -> stock VA (@k10d header)

W = {'ld': 4, 'st': 4, 'lduh': 2, 'sth': 2, 'ldub': 1, 'stb': 1}
LDI = re.compile(r'^ldi:\d+ #(0x[0-9a-f]+|-?\d+),(r\d+)$')
MOV = re.compile(r'^mov (r\d+),(r\d+)$')
MEM = re.compile(r'^(ld|lduh|ldub) @(?:\((r\d+),(r\d+)\)|(r\d+)),(r\d+)$|^(st|sth|stb) (r\d+),@(?:\((r\d+),(r\d+)\)|(r\d+))$')
DEST = re.compile(r',(r\d+)$')
FRAME = {'r14', 'r15'}


def accesses(fw, lo, hi):
    """{(key, dir): set(widths)} for the code in [lo, hi)"""
    FD.FW = fw
    val, out, pc = {}, collections.defaultdict(set), lo
    reset_after = 0          # a :d transfer's delay slot runs first (stores sit there: 'ret:d ; sth r0,@r1')
    while pc < hi:
        try: t, sz = FD.dis1(pc)
        except Exception: break
        pc += sz
        t = t.split('<')[0].strip()
        if reset_after:
            reset_after -= 1
            if reset_after == 0: val = {k: v for k, v in val.items() if k in ('r8', 'r9', 'r10', 'r11')}
        if t.startswith(('call', 'jmp', 'ret')):
            if ':d' in t.split()[0]: reset_after = 2
            else: val = {k: v for k, v in val.items() if k in ('r8', 'r9', 'r10', 'r11')}
            continue
        m = LDI.match(t)
        if m: val[m.group(2)] = int(m.group(1), 0) & 0xffffffff; continue
        m = MOV.match(t)
        if m:
            if m.group(1) in val: val[m.group(2)] = val[m.group(1)]
            else: val.pop(m.group(2), None)
            continue
        m = MEM.match(t)
        if m:
            if m.group(1):   # load
                op, a, b, single, dst = m.group(1), m.group(2), m.group(3), m.group(4), m.group(5); d = 'ld'
            else:
                op, dst, a, b, single = m.group(6), None, m.group(8), m.group(9), m.group(10); d = 'st'
            if single:
                if single in FRAME: key = None
                elif single in val and val[single] >= 0x1000: key = ('abs', val[single])
                else: key = ('off', 0) if ZERO else None
            elif a == 'r13' and b not in FRAME and 'r13' in val:
                # a known base folds into an absolute address (stock: #0x40100760 + #0xfffffe00 = 0x40100560)
                key = ('abs', (val[b] + val['r13']) & 0xffffffff) if val.get(b, 0) >= 0x1000 else ('off', val['r13'])
            else: key = None
            if key: out[(key, d)].add(W[op])
            if dst: val.pop(dst, None)
            continue
        m = DEST.search(t)
        if m and not t.startswith(('st', 'cmp', 'btst')): val.pop(m.group(1), None)
    return out


if CENSUS:
    # every stock function's accesses to the given absolute addresses: the width a declaration must have
    seen = collections.defaultdict(lambda: collections.defaultdict(set))
    for va, (end, sname) in STOCK.items():
        for ((kind, off), d), ws in accesses(STOCK_FW, va, end).items():
            if kind == 'abs' and off in CENSUS: seen[off][(d, tuple(sorted(ws)))].add(sname)
    for adr in sorted(CENSUS):
        print('@0x%08x' % adr, '; '.join('%s %s x%d' % (d, '/'.join(map(str, w)), len(n)) for (d, w), n in sorted(seen[adr].items())) or 'no stock access found')
    sys.exit(0)

findings = []
for name, (clo, chi) in sorted(CANDF.items()):
    if ONLY and name not in ONLY: continue
    va = ORIG.get(name)
    if va is None or va not in STOCK or clo < 0x10000000 or clo - 0x10000000 >= len(CAND_FW): continue
    shi, sname = STOCK[va]
    s = accesses(STOCK_FW, va, shi); c = accesses(CAND_FW, clo, chi)
    for k in set(s) & set(c):
        if s[k] != c[k]:
            (kind, off), d = k
            wider = max(c[k]) > max(s[k])
            findings.append((0 if (wider and d == 'st') else 1 if wider else 2, name, va, kind, off, d, sorted(s[k]), sorted(c[k])))
findings.sort()
lines = ['%-5s %-52s 0x%08x %s %-10s stock %-9s ours %s' % (
    ['WIDER-ST', 'wider-ld', 'narrower'][r][:8], n, va, d, ('0x%x' % off) if kind == 'off' else ('@0x%08x' % off),
    '/'.join(map(str, sw)), '/'.join(map(str, cw))) for r, n, va, kind, off, d, sw, cw in findings]
head = ['%d findings in %d functions (%d wider stores, %d wider loads, %d narrower)' % (
    len(findings), len({f[1] for f in findings}), sum(f[0] == 0 for f in findings),
    sum(f[0] == 1 for f in findings), sum(f[0] == 2 for f in findings))]
text = '\n'.join(head + [''] + lines) + '\n'
if REPORT: open(REPORT, 'w').write(text); print(head[0])
else: sys.stdout.write(text)
