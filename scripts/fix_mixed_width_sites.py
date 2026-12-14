#!/usr/bin/env python3
"""fix_mixed_width_sites.py -- IOn(addr) at the wrong width where stock uses one address at two widths.

regen_companion_from_ghidra.py used to give an address one width per function (the first stock access it
found). dispatch_pending_event_flags_000d71a6 builds a link reply at 0x3c2ca as a halfword and also writes its
low byte; every halfword store became a byte store and the reply's halfwords went out wrong.

For each regenerated file and each address that stock accesses at more than one width in that function, the
IOn() occurrences in the C are matched in order with the same address's occurrences in the corrected
decompile, whose name gives each site's width (regen_companion_from_ghidra.site_width). Applied only where the
counts agree; otherwise the file is listed.

  K10D_TREE=companion python3 scripts/fix_mixed_width_sites.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import regen_companion_from_ghidra as R
from declare_new_globals import widths_in_stock

def main():
    apply = '--apply' in sys.argv
    fixed = 0; listed = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'companion', 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h or 'IO' not in t: continue
        va = int(h.group(2), 16); ref = os.path.join(R.NEW, '0x%x.c' % va)
        if not os.path.exists(ref): continue
        allw = widths_in_stock(va, every=True)
        mixed = {a for a, ws in allw.items() if len(ws) > 1 and (a < 0x1000 or 0x3c000 <= a < 0x40000)}
        if not mixed: continue
        raw = open(ref, errors='replace').read(); raw = raw[raw.index('{'):]
        new = t; changes = []
        for a in sorted(mixed):
            want = [R.site_width(m.group(0), allw[a]) for m in R.SYM.finditer(raw) if int(m.group(1), 16) == a]
            have = list(re.finditer(r'\bIO(8|16|32)\(0x%x\)' % a, new))
            if not have: continue
            if len(want) != len(have):
                listed.append('%s 0x%x: %d sites in C, %d in the decompile' % (h.group(1), a, len(have), len(want))); continue
            for m, w in reversed(list(zip(have, want))):
                if w is None: listed.append('%s 0x%x: ambiguous site' % (h.group(1), a)); continue
                if int(m.group(1)) != w:
                    new = new[:m.start()] + 'IO%d(0x%x)' % (w, a) + new[m.end():]; changes.append('0x%x %s->%d' % (a, m.group(1), w))
        if changes:
            fixed += 1; print('  %-44s %s' % (h.group(1), ', '.join(changes)))
            if apply: open(p, 'w').write(new)
    for l in listed: print('  ?  ' + l)
    print('%d files with sites at the wrong one of two stock widths%s; %d listed' % (fixed, ' (fixed)' if apply else '', len(listed)))

if __name__ == '__main__':
    main()
