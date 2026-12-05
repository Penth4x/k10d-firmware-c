#!/usr/bin/env python3
"""export_stock_functions.py — refresh scripts/data/stock_functions.tsv from the Ghidra catalog.

etr.py names stock code in effect traces from this table (function ranges + names), so the trace
tools work without the 242 MB catalog database. Re-run after functions are renamed or re-bounded in
the Ghidra project / catalog.
  export_stock_functions.py [CATALOG]   (default /home/memorai/k10d-re/harness2/catalog.sqlite)
"""
import os, sqlite3, sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'data', 'stock_functions.tsv')

def main():
    db = sys.argv[1] if len(sys.argv) > 1 else '/home/memorai/k10d-re/harness2/catalog.sqlite'
    c = sqlite3.connect(db)
    rows = sorted(c.execute('SELECT f.va, r.body_start, r.body_end FROM functions f JOIN ranges r USING(va)'))
    names = {va: (s or a) for va, a, s in c.execute('SELECT va, name_auto, name_assigned FROM functions')}
    with open(OUT, 'w') as f:
        f.write('# stock function ranges exported from the Ghidra catalog (k10d-re harness2/catalog.sqlite)\n')
        f.write('# va\tbody_start\tbody_end\tname   (one row per range; names for every catalog function)\n')
        for va, bs, be in rows:
            f.write('%08x\t%08x\t%08x\t%s\n' % (va, bs or va, be or 0, names.get(va) or ''))
        for va in sorted(set(names) - {r[0] for r in rows}):
            f.write('%08x\t-\t-\t%s\n' % (va, names[va] or ''))
    print('%s: %d ranges, %d functions' % (OUT, len(rows), len(names)))

if __name__ == '__main__':
    main()
