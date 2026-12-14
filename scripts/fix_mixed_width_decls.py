#!/usr/bin/env python3
"""fix_mixed_width_decls.py -- DAT_x / _DAT_x declarations where stock uses address x at two widths.

Ghidra names one address twice when it is accessed at two sizes: DAT_x is the data's own type (a byte where
nothing defined it), _DAT_x an access at the other size. Our globals.h typed them independently and sometimes
backwards: _DAT_0003c374 was uint8_t while every C use stores a halfword (stock: sth), so the button mask the
companion reports to the main CPU went out as 0x2000 instead of 0x0020. check_global_widths.py judges by
address and lists such addresses as "mixed", never changing them.

For every address that stock code (all functions) accesses at exactly two widths, one of them a byte:
DAT_x -> uint8_t, _DAT_x -> the other width. Each change is printed; volatile is kept.

  K10D_TREE=companion python3 scripts/fix_mixed_width_decls.py [--apply]
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
from declare_new_globals import widths_in_stock
TYPE = {8: 'uint8_t', 16: 'uint16_t', 32: 'uint32_t'}
W = {'uint8_t': 8, 'int8_t': 8, 'char': 8, 'uchar': 8, 'byte': 8, 'undefined1': 8, 'bool': 8, 'uint16_t': 16,
     'int16_t': 16, 'short': 16, 'ushort': 16, 'undefined2': 16, 'uint32_t': 32, 'int32_t': 32, 'int': 32,
     'uint': 32, 'undefined4': 32, 'long': 32, 'ulong': 32}

def main():
    apply = '--apply' in sys.argv
    allw = {}
    for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
        if l.startswith('#'): continue
        va = int(l.split('\t')[0], 16)
        for a, ws in widths_in_stock(va, every=True).items(): allw.setdefault(a, set()).update(ws)
    gh = os.path.join(ROOT, TREE, 'include', 'globals.h'); L = open(gh).read().split('\n'); n = 0
    for i, l in enumerate(L):
        m = re.match(r'^extern (volatile )?(\w+) (_?)DAT_([0-9a-f]{8});(.*)$', l)
        if not m: continue
        vol, typ, us, hx, rest = m.groups(); a = int(hx, 16); ws = allw.get(a, set())
        if len(ws) != 2 or 8 not in ws or typ not in W: continue
        want = 8 if not us else max(ws)
        if W[typ] != want:
            n += 1; print('  %sDAT_%s: %s -> %s   (stock %s)' % (us, hx, typ, TYPE[want], sorted(ws)))
            L[i] = 'extern %s%s %sDAT_%s;%s' % (vol or '', TYPE[want], us, hx, rest)
    if apply: open(gh, 'w').write('\n'.join(L))
    print('%d declarations changed to the width their Ghidra name stands for%s' % (n, ' (applied)' if apply else ''))

if __name__ == '__main__':
    main()
