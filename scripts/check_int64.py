#!/usr/bin/env python3
"""check_int64.py — find code whose meaning depends on a 64-bit integer type fcc does not have.

fcc911s's `long long` is a 32-bit type (sizeof 4, `x >> 32` compiles to LSR R0=32, which FR masks to
a shift by 0; W1450B "long long is nonstandard" is the only sign). Ghidra types an r4:r5 register pair
as uint64_t/longlong (hi = r4, lo = r5) and splits it with `>> 0x20` / CONCAT44, so in the tree every
such value silently collapses to r4: the hi half reads r4 (right by accident), the lo half ALSO reads r4.

The 64-bit type fcc does have is `double` (8 bytes, passed/returned in r4:r5 then r6:r7, hi word in the
lower register) — the representation the stock code's soft-double calls actually use.

A file is reported when it depends on more than 32 bits:
  SHIFT32   a shift by >= 32 (hi-word extraction or placement)
  CONCAT    CONCAT44/CONCAT4x building a pair
  RET64     defines a function returning a 64-bit integer type
  CALL64    uses the result of a function prototyped as returning a 64-bit integer type
Byte/half slices of <= 32-bit variables written as `(uint64_t)(x) >> 8` etc. are NOT reported: they
are correct in 32 bits.
  check_int64.py [--list]       # summary, or every site
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
T64 = r'(?:uint64_t|int64_t|ulonglong|longlong|unsigned\s+long\s+long|long\s+long|undefined8)'
SHIFT = re.compile(r'(?:>>|<<)\s*(?:0x(?:2[0-9a-fA-F]|3[0-9a-fA-F])|3[2-9]|[4-6][0-9])\b')
CONCAT = re.compile(r'\bCONCAT(?:44|35|26|17|53|62|71)\s*\(')

def protos64():
    out = set()
    for h in glob.glob(os.path.join(ROOT, TREE, 'include', '*.h')):
        for m in re.finditer(r'^\s*(?:extern\s+)?' + T64 + r'\s+\**\s*(\w+)\s*\(', open(h, errors='replace').read(), re.M):
            out.add(m.group(1))
    return out

def scan():
    p64 = protos64()
    callre = re.compile(r'\b(' + '|'.join(sorted(p64, key=len, reverse=True)) + r')\s*\(') if p64 else None
    res = {}
    for c in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        sites = []
        for i, line in enumerate(open(c, encoding='utf-8', errors='replace'), 1):
            s = line.split('//')[0]
            if SHIFT.search(s): sites.append((i, 'SHIFT32', line.strip()))
            if CONCAT.search(s): sites.append((i, 'CONCAT', line.strip()))
            m = re.match(r'\s*' + T64 + r'\s+\**\s*(\w+)\s*\(', s)
            if m and not s.rstrip().endswith(';'): sites.append((i, 'RET64', line.strip()))
            elif callre:
                for cm in callre.finditer(s):
                    # a bare statement call discards the pair: harmless
                    if not re.match(r'\s*' + re.escape(cm.group(1)) + r'\s*\(', s):
                        sites.append((i, 'CALL64', line.strip())); break
        if sites: res[os.path.relpath(c, ROOT)] = sites
    return res

if __name__ == '__main__':
    res = scan()
    from collections import Counter
    kinds = Counter(k for v in res.values() for _, k, _ in v)
    print('check_int64: %d file(s) depend on >32-bit integers  %s' % (len(res), dict(kinds)))
    for f, v in res.items():
        print('  %s  (%s)' % (f, ', '.join('%s×%d' % kv for kv in Counter(k for _, k, _ in v).items())))
        if '--list' in sys.argv:
            for i, k, l in v: print('      %5d %-7s %s' % (i, k, l[:150]))
    sys.exit(1 if res else 0)
