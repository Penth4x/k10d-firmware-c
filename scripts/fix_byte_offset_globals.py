#!/usr/bin/env python3
"""fix_byte_offset_globals.py -- (&DAT_x + n) where DAT_x is declared wider than a byte.

Ghidra writes an address computed from a global as `&DAT_x + n` with n in BYTES (its DAT_ is a byte).
Our globals.h gives a global the width stock accesses it with, or the widest the alignment allows, so in C
the offset was scaled by 2 or 4: copy_buffer_with_transform wrote the EEPROM words of a link reply at
0x3c2ce, 0x3c2d6, ... instead of 0x3c2ce, 0x3c2d0, and the main CPU got the wrong payload.
The site becomes ((uint8_t *)&DAT_x + n).

  K10D_TREE=companion python3 scripts/fix_byte_offset_globals.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
TREE = os.environ.get('K10D_TREE', 'companion')
BYTE = {'undefined1', 'byte', 'char', 'uint8_t', 'int8_t', 'uchar', 'bool'}

def main():
    apply = '--apply' in sys.argv
    decl = {}
    for l in open(os.path.join(ROOT, TREE, 'include', 'globals.h')):
        m = re.match(r'extern\s+(?:volatile\s+)?(\w+)\s+(\w+)\s*(\[[^\]]*\])?;', l)
        if m: decl[m.group(2)] = m.group(1)
    n = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        def sub(m):
            global n
            if decl.get(m.group(1), 'uint32_t') in BYTE: return m.group(0)
            return '((uint8_t *)&%s%s+' % (m.group(1), m.group(2))
        new, k = re.subn(r'\(\s*&(_?DAT_[0-9a-f]{8})(\s*)\+', lambda m: m.group(0) if decl.get(m.group(1), 'uint32_t') in BYTE else '(((uint8_t *)&%s)%s+' % (m.group(1), m.group(2)), t)
        if new != t:
            c = sum(1 for m in re.finditer(r'\(\s*&(_?DAT_[0-9a-f]{8})\s*\+', t) if decl.get(m.group(1), 'uint32_t') not in BYTE)
            n += c; print('  %-48s %d' % (os.path.basename(p), c))
            if apply: open(p, 'w').write(new)
    print('%d byte offsets from a wider-declared global%s' % (n, ' (fixed)' if apply else ''))

if __name__ == '__main__':
    main()
