#!/usr/bin/env python3
"""check_alias_overflow.py — writes through an ALIAS of a local array that run past the array's end.

sr_cal_transfer: `uint8_t auStackY_24[2]; puVar2 = auStackY_24; *(uint16_t *)(puVar2 + 6) = 0x280;` —
Ghidra's outgoing-argument area, sized from the one slot it saw. fcc placed the 2-byte array under the
saved frame pointer / return address; the store at +6 rewrote the return address (qemu BADPC, t2).
check_oob_locals sees `arr[K]` and `(int)arr + K`, not stores through a pointer alias.

Reported: P = arr (or (T *)arr / &arr[0]) and an access `*(T *)(P + K)`, `P[K]` or `*(T *)((int)P + K)`
with K + sizeof(T) > sizeof(arr) (element-scaled for P[K] by P's declared element type).
  check_alias_overflow.py [--list] | --fix [--apply]
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'bool': 1, 'uint16_t': 2, 'int16_t': 2,
      'short': 2, 'ushort': 2, 'undefined2': 2, 'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4,
      'float': 4, 'void': 1}

def scan(t):
    arrays = {m.group(2): SZ[m.group(1)] * int(m.group(3), 0)
              for m in re.finditer(r'^\s+(\w+)\s+(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;', t, re.M) if m.group(1) in SZ}
    ptrs = {m.group(2): SZ.get(m.group(1), 1) for m in re.finditer(r'^\s+(\w+)\s*\*\s*(\w+)\s*;', t, re.M)}
    out = []
    for m in re.finditer(r'\b(\w+)\s*=\s*(?:\([\w ]+\*\)\s*)?&?\s*(\w+)(?:\s*\[\s*0\s*\])?\s*;', t):
        P, arr = m.group(1), m.group(2)
        if arr not in arrays or P not in ptrs or P == arr: continue
        size = arrays[arr]; es = ptrs[P]
        for a in re.finditer(r'\*\((\w+) \*\)\(\(?(?:int\)\s*)?%s \+ (0x[0-9a-fA-F]+|\d+)\)' % P, t):
            k = int(a.group(2), 0) * (1 if '(int)' in a.group(0) else es); w = SZ.get(a.group(1), 4)
            if k + w > size: out.append((arr, size, a.group(0)))
        for a in re.finditer(r'\b%s\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]' % P, t):
            k = int(a.group(1), 0) * es
            if k + es > size: out.append((arr, size, a.group(0)))
    return out

if __name__ == '__main__' and '--fix' not in sys.argv:
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        for h in scan(open(p, encoding='utf-8', errors='replace').read()):
            hits.append((os.path.relpath(p, ROOT),) + h)
    files = sorted({h[0] for h in hits})
    print('check_alias_overflow: %d access(es) past a local array through an alias, in %d file(s)' % (len(hits), len(files)))
    for h in hits[:None if '--list' in sys.argv else 40]:
        print('  %s  %s[%d bytes]  %s' % h)

def fix(t):
    """grow each overflowed array to the largest extent accessed through its aliases: an outgoing-argument
    area then absorbs the (dead) stores, a buffer a callee reads stays contiguous as in stock"""
    need = {}
    for arr, size, acc in scan(t):
        m = re.match(r'\*\((\w+) \*\)\(\(?(?:int\)\s*)?\w+ \+ (0x[0-9a-fA-F]+|\d+)\)', acc)
        if m:
            P = re.search(r'(\w+) \+', acc).group(1)
            es = 1 if '(int)' in acc else (SZ.get(re.search(r'^\s+(\w+)\s*\*\s*%s\s*;' % P, t, re.M).group(1), 1)
                                          if re.search(r'^\s+(\w+)\s*\*\s*%s\s*;' % P, t, re.M) else 1)
            end = int(m.group(2), 0) * es + SZ.get(m.group(1), 4)
        else:
            m = re.match(r'(\w+)\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]', acc)
            d = re.search(r'^\s+(\w+)\s*\*\s*%s\s*;' % m.group(1), t, re.M)
            es = SZ.get(d.group(1), 1) if d else 1
            end = (int(m.group(2), 0) + 1) * es
        need[arr] = max(need.get(arr, 0), end)
    n = 0
    for arr, end in need.items():
        m = re.search(r'^(\s+)(\w+)\s+%s\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*\]\s*;' % arr, t, re.M)
        es = SZ[m.group(2)]; cnt = (end + es - 1) // es
        if cnt <= int(m.group(3), 0): continue
        t = t[:m.start()] + '%s%s %s[%d];   /* grown: written through an alias up to +%d */' % (
            m.group(1), m.group(2), arr, cnt, end) + t[m.end():]
        n += 1
    return t, n

if __name__ == '__main__' and '--fix' in sys.argv:
    tot = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        new, k = fix(t)
        if k:
            tot += k
            if '--apply' in sys.argv: open(p, 'w', encoding='utf-8').write(new)
    print('grew %d array(s)%s' % (tot, '' if '--apply' in sys.argv else ' (dry run)'))
