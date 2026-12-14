#!/usr/bin/env python3
"""fix_lone_frame_arrays.py -- a scalar stack local used as the base of an indexed access.

Ghidra splits a frame array into scalars; when it then indexes from one of them (`*(uint *)((int)&uStack_b4 +
i)`) and no other local lies above it in stock's frame (frame_struct.py handles that case), C still has room
for one element: the writes run over the rest of fcc's frame -- compute_shift_parameter overwrote its saved
return address and the companion jumped to 0. In stock, Stack_NN sits at fp-NN, so the array can reach at most
NN bytes, up to the frame pointer.

The declaration `T xStack_NN;` becomes `T xStack_NN[NN / sizeof T];` (element type kept), `&xStack_NN` becomes
`xStack_NN` (same address), and every other use becomes `xStack_NN[0]`.

  K10D_TREE=companion python3 scripts/fix_lone_frame_arrays.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
TREE = os.environ.get('K10D_TREE', 'companion')
SZ = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'bool': 1, 'uint16_t': 2, 'int16_t': 2,
      'short': 2, 'ushort': 2, 'undefined2': 2, 'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4}

def main():
    apply = '--apply' in sys.argv; n = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read(); new = t; ch = []
        for m in re.finditer(r'\(int\)&(\w*Stack_([0-9a-f]+))\s*\+', t):
            name, off = m.group(1), int(m.group(2), 16)
            d = re.search(r'^(\s*)((?:signed |unsigned )?\w+)\s+%s;\s*$' % re.escape(name), new, re.M)
            if not d or d.group(2) not in SZ or name in [c[0] for c in ch]: continue
            k = max(1, off // SZ[d.group(2)])
            new = new[:d.start()] + '%s%s %s[%d];   /* stock frame fp-0x%x reaches up to the frame pointer */' % (d.group(1), d.group(2), name, k, off) + new[d.end():]
            body = new[d.start():]
            body = re.sub(r'&%s\b' % re.escape(name), name + '@@', body)
            body = re.sub(r'(?<!\w)%s\b(?!@@|\s*\[)' % re.escape(name), name + '[0]', body)
            body = body.replace(name + '@@', name)
            new = new[:d.start()] + body; ch.append((name, k))
        if ch:
            n += len(ch); print('  %-48s %s' % (os.path.basename(p), ', '.join('%s[%d]' % c for c in ch)))
            if apply: open(p, 'w').write(new)
    print('%d lone frame scalars made arrays%s' % (n, ' (fixed)' if apply else ''))

if __name__ == '__main__':
    main()
