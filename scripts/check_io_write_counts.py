#!/usr/bin/env python3
"""check_io_write_counts.py -- functions whose C makes FEWER I/O-register writes than stock.

The Ghidra project does not mark the on-chip I/O region volatile, so its decompiler applies dead-store
elimination and merging there: a bit-banged port sequence (set data, clock high, clock low ...) keeps only the
last write to each byte, and consecutive bit instructions collapse into one mask store. The C then drives the
pins differently (or not at all). This counts, per function, stock's static writes to addresses below 0x1000
(dmov*/stb/sth/st with a known address, and every bit set/clear/xor instruction) against the C's assignments to
I/O locations (DAT_00000xxx, _DAT_, bRam/uRam/cRam, IO8/IO16/IO32, BITS8). Static counts, not executions: a
function listed here has lost writes or merged them, and needs rewriting from stock.

  K10D_TREE=companion python3 scripts/check_io_write_counts.py [min_missing]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

BITOPS = ('borl', 'borh', 'bandl', 'bandh', 'beorl', 'beorh')

def stock_io_writes(va, end):
    n = 0; R = {}; pc = va
    while pc < end:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        k, _, _, _ = frdis.flow(pc)
        op = t.split(None, 1)[0].split(':')[0]
        ops = [x.strip() for x in t.split(None, 1)[1].split(',')] if ' ' in t else []
        if op == 'ldi' and len(ops) == 2:
            m = re.match(r'#(0x[0-9a-f]+|\d+)', ops[0]); R[ops[1]] = int(m.group(1), 0) if m else None
        elif op in ('dmovb', 'dmovh', 'dmov') and len(ops) == 2 and ops[1].startswith('@0x'):
            n += 1
        elif op in ('stb', 'sth', 'st') and len(ops) == 2:
            m = re.fullmatch(r'@(r\d+)', ops[1])
            if m and R.get(m.group(1)) is not None and R[m.group(1)] < 0x1000: n += 1
        elif op in BITOPS and len(ops) == 2:
            m = re.fullmatch(r'@(r\d+)', ops[1])
            if m and R.get(m.group(1)) is not None and R[m.group(1)] < 0x1000: n += 1
        if k in ('ret', 'jmp') and pc + L >= end: break
        pc += L
    return n

IOLHS = re.compile(r'(?:\b_?DAT_00000[0-9a-f]{3}|\b[bcu]Ram00000[0-9a-f]{3}|\bIO(?:8|16|32)\(0x[0-9a-f]{1,3}\)|\bBITS8\(0x[0-9a-f]{1,3}\)\.b\d)\s*(?:[|&^+-]?=)(?!=)')

def main():
    minmiss = int(sys.argv[1]) if len(sys.argv) > 1 else 1
    S = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, 'data', FUNCS_TSV)) if not l.startswith('#')})
    nxt = {a: b for a, b in zip(S, S[1:])}
    rows = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not m: continue
        va = int(m.group(2), 16)
        s = stock_io_writes(va, nxt.get(va, va + 0x400))
        body = re.sub(r'/\*.*?\*/', '', t[t.find('{'):], flags=re.S)
        c = len(IOLHS.findall(body))
        if s - c >= minmiss: rows.append((s - c, s, c, os.path.relpath(p, ROOT)))
    rows.sort(reverse=True)
    for d, s, c, p in rows: print('%4d missing  stock %4d  C %4d  %s' % (d, s, c, p))
    print('%d functions with fewer I/O writes in C than in stock' % len(rows))

if __name__ == '__main__':
    main()
