#!/usr/bin/env python3
"""fix_defaulted_io_widths.py -- IOn(addr) sites whose width the regenerator defaulted to 8.

regen_companion_from_ghidra.py took an address's width from the stock code of the SAME function and fell back
to 8 bits when that function has no access at exactly that address. Stock often has none there: it tests a
halfword's bit with a byte instruction on the other byte. process_mode_transition's `_DAT_0003c00e & 0x40`
(bit 6 of the halfword; stock: btsth #4,@0x3c00f) became IO8(0x3c00e) & 0x40 -- bit 6 of the wrong byte -- so
the companion took a mode branch stock does not, and sent the sensor an extra command.

For each such site (the function's stock code has no access at the address), the width now comes from every
stock function's accesses to the address, decided per site by Ghidra's name (site_width: DAT_/bRam/cRam = the
byte, _DAT_/Ram/uRam = the other width); an address stock never accesses anywhere keeps its width.
Sites are matched to Ghidra's names in order per address (the regenerator made one from each name).

  K10D_TREE=companion python3 scripts/fix_defaulted_io_widths.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import regen_companion_from_ghidra as R
from declare_new_globals import widths_in_stock
from k10d_tree import TREE, FUNCS_TSV

def main():
    apply = '--apply' in sys.argv
    allw = {}
    for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
        if l.startswith('#'): continue
        for a, ws in widths_in_stock(int(l.split('\t')[0], 16), every=True).items(): allw.setdefault(a, set()).update(ws)
    files = n = 0; listed = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h or 'IO' not in t: continue
        va = int(h.group(2), 16); ref = os.path.join(R.NEW, '0x%x.c' % va)
        if not os.path.exists(ref): continue
        local = widths_in_stock(va, every=True)
        raw = open(ref, errors='replace').read(); raw = raw[raw.index('{'):]
        names = {}
        for m in R.SYM.finditer(raw):
            a = int(m.group(1), 16)
            if a < 0x1000 or 0x3c000 <= a < 0x40000: names.setdefault(a, []).append(m.group(0))
        new = t; ch = []
        for a, nl in names.items():
            if local.get(a) or not allw.get(a): continue              # stock evidence in this function, or none anywhere
            have = list(re.finditer(r'\bIO(8|16|32)\(0x%x\)' % a, new))
            if not have: continue
            if len(have) != len(nl): listed.append('%s 0x%x: %d sites, %d names' % (h.group(1), a, len(have), len(nl))); continue
            for m, nm in reversed(list(zip(have, nl))):
                w = R.site_width(nm, allw[a])
                if w and int(m.group(1)) != w:
                    new = new[:m.start()] + 'IO%d(0x%x)' % (w, a) + new[m.end():]; ch.append('0x%x %s %s->%d' % (a, nm.split('_')[0] or '_DAT', m.group(1), w))
        if ch:
            files += 1; n += len(ch); print('  %-44s %s' % (h.group(1), ', '.join(ch[:5]) + (' ...' if len(ch) > 5 else '')))
            if apply: open(p, 'w').write(new)
    for l in listed[:20]: print('  ?  ' + l)
    print('%d defaulted sites in %d files take stock\'s width%s; %d listed' % (n, files, ' (fixed)' if apply else '', len(listed)))

if __name__ == '__main__':
    main()
