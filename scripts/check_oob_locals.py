#!/usr/bin/env python3
"""check_oob_locals.py — find accesses that run past the end of a LOCAL array into its neighbour.

In stock, Ghidra's separate locals are adjacent slots of one frame, and the code reads across them:
init_object_with_two_ids_1052b824 copied its result out of tmp_buf as `cfg_block + 0x14 / + 0x18`
(cfg_block is 0x14 bytes). fcc lays separate arrays out independently, so the read finds garbage.

Reported: in a function, `arr[K]` with K >= the element count, or `(int)arr + K` / `arr + K` /
`(int)arr + v + K` with a constant byte offset K >= the array's size in bytes.
  check_oob_locals.py [--list]
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'bool': 1,
      'uint16_t': 2, 'int16_t': 2, 'short': 2, 'ushort': 2, 'undefined2': 2,
      'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4, 'float': 4}
DECL = re.compile(r'^\s+(\w+)\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;', re.M)

def scan(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    t = re.sub(r'//[^\n]*', ' ', t)
    t = re.sub(r'\bstruct\s*\{[^{}]*\}', ' ', t, flags=re.S)
    out = []
    for m in DECL.finditer(t):
        ty, name, n = m.group(1), m.group(2), int(m.group(3), 0)
        es = SZ.get(ty)
        if es is None: continue
        size = es * n
        for k in re.finditer(r'\b%s\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]' % re.escape(name), t):
            if k.start() == m.start(2): continue                      # the declaration itself
            if int(k.group(1), 0) >= n: out.append((name, size, k.group(0)))
        for k in re.finditer(r'\(int\)\s*%s\s*\+\s*(\w+\s*\+\s*)?(0x[0-9a-fA-F]+|\d+)\b' % re.escape(name), t):
            K = int(k.group(2), 0)
            # `+ var + K`: a loop/step variable adds at least one word on top of K
            if K + (4 if k.group(1) else 0) >= size: out.append((name, size, k.group(0)))
    # address arithmetic on a SCALAR local: (int)&x + K  with K >= sizeof(x)
    for m in re.finditer(r'^\s+(\w+)\s+(\w+)\s*;', t, re.M):
        ty, name = m.group(1), m.group(2)
        es = SZ.get(ty)
        if es is None: continue
        for k in re.finditer(r'\(int\)\s*&\s*%s\s*\+\s*(\w+\s*\+\s*)?(0x[0-9a-fA-F]+|\d+|\w+)\b' % re.escape(name), t):
            v = k.group(2)
            K = int(v, 0) if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', v) else es   # a variable offset: >= 1 word
            if K + (4 if k.group(1) else 0) >= es: out.append((name, es, k.group(0)))
    return out

if __name__ == '__main__':
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        for h in scan(open(p, encoding='utf-8', errors='replace').read()):
            hits.append((os.path.relpath(p, ROOT),) + h)
    print('check_oob_locals: %d access(es) past a local array in %d file(s)' % (len(hits), len({h[0] for h in hits})))
    for h in hits[:None if '--list' in sys.argv else 20]:
        print('  %s  %s[%d bytes]  %s' % h)
