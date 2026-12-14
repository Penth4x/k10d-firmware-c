#!/usr/bin/env python3
"""check_struct_offsets.py — every `field_0xNN` must sit at offset 0xNN under C layout rules.

Field names encode the offset the original code accesses. Recompute each member's real offset
(natural alignment: 1/2/4-byte scalars and pointers; arrays align as their element; structs of
unknown layout make the rest of that struct unverifiable and are reported as such) and list every
field whose real offset differs from its name. Run after ANY edit to structs.h; exit 1 on a mismatch.
"""
import os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SZ = {'uint8_t':1,'int8_t':1,'char':1,'unsigned char':1,'signed char':1,'byte':1,'uint16_t':2,'int16_t':2,'short':2,
      'unsigned short':2,'uint32_t':4,'int32_t':4,'int':4,'unsigned int':4,'long':4,'unsigned long':4,'float':4,'uintptr_t':4}
def main(path):
    text = open(path, encoding='utf-8').read()
    bad = unk = n = 0; ex = []
    for m in re.finditer(r'typedef struct (\w+) \{(.*?)\} \1;', text, re.S):
        name, body = m.group(1), m.group(2); off = 0
        for line in body.split('\n'):
            l = line.split('/*')[0].strip()
            if not l: continue
            mm = re.match(r'([\w ]+?)\s*(\*?)\s*(\w+)\s*(\[(0x[0-9a-fA-F]+|\d+)\])?\s*;$', l)
            if not mm: unk += 1; break
            ty, ptr, fn, cnt = mm.group(1).strip(), mm.group(2), mm.group(3), mm.group(5)
            if ptr: es = 4
            elif ty in SZ: es = SZ[ty]
            else: unk += 1; break          # nested struct/unknown type: rest of struct unverifiable
            off = (off + es - 1) // es * es
            fm = re.match(r'field\d*_0x([0-9a-f]+)$', fn)   # Ghidra also emits ordinal names: field5_0x18
            if fm:
                n += 1
                if int(fm.group(1), 16) != off:
                    bad += 1
                    if len(ex) < 12: ex.append('%s.%s at real offset 0x%x' % (name, fn, off))
            off += es * (int(cnt, 0) if cnt else 1)
    print('%s: %d fields checked, %d at the WRONG offset, %d structs not fully verifiable' % (os.path.basename(path), n, bad, unk))
    for e in ex: print('   ' + e)
    return bad
if __name__ == '__main__':
    sys.exit(1 if main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, TREE, 'include', 'structs.h')) else 0)
