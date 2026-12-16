#!/usr/bin/env python3
"""check_signed_compares.py -- variables declared unsigned but compared as signed.

Ghidra prints `-1 < v`, `v > -1`, `v >= 0` and `v < 0` only when the machine code branches on a
SIGNED comparison (bge/blt/bgt/ble). When it also types `v` unsigned (uint32_t, uint, ...), fcc
compiles the C as written: `-1 < v` becomes the unsigned 0xFFFFFFFF < v (never true) and
`v >= 0` is always true. The typical victim is a counted loop `do { ... } while (-1 < counter)`,
which then runs once instead of N times (invoke_virtual_slot2_on_four_objects_105294d2: four
objects initialised instead of sixteen, so the capture pipeline never reached JPEG).

Fix: declare the variable as int (the comparison is signed in stock).

Exit status 1 if any site is found.
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
UNSIGNED = r'(?:uint32_t|uint16_t|uint8_t|uint|ushort|uchar|ulong|unsigned(?:\s+(?:int|short|char|long))?|uintptr_t|size_t)'
COMPARES = [r'\(\s*-1\s*<\s*(\w+)\s*\)', r'\(\s*(\w+)\s*>\s*-1\s*\)', r'\b(\w+)\s*>=\s*0\s*[)&|;]',
            r'\b(\w+)\s*<\s*0\s*[)&|;]']


def scan(root=ROOT):
    hits = []
    for f in sorted(glob.glob(os.path.join(root, TREE, 'src', '*', '*.c'))):
        src = open(f, errors='replace').read()
        unsigned = set(re.findall(r'\b' + UNSIGNED + r'\s+\**\s*(\w+)\s*[;,)=\[]', src))
        body = src[src.find('{'):]
        for pat in COMPARES:
            for m in re.finditer(pat, body):
                if m.group(1) in unsigned:
                    prefix = body[max(0, m.start(1) - 24):m.start(1)]
                    if re.search(r'\(\s*(?:int|short|signed(?:\s+(?:char|short|int|long))?|schar|int8_t|int16_t|int32_t|int64_t)\s*\)\s*$', prefix):
                        continue
                    hits.append((os.path.relpath(f, root), m.group(1), m.group(0).strip()))
    return sorted(set(hits))


def main():
    hits = scan()
    for f, v, expr in hits:
        print('%-80s %-12s %s' % (f, v, expr))
    print('%d unsigned variable(s) compared as signed' % len(hits))
    return 1 if hits else 0


if __name__ == '__main__':
    sys.exit(main())
