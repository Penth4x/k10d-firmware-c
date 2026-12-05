#!/usr/bin/env python3
"""stock_share.py — how much of a candidate run executes ORIGINAL (stock) code.

A candidate that matches stock in `etr.py diff` proves nothing if it is running stock code: an overlay
that does not redirect execution into the recompiled code (reset entry, vector table, vtables, rodata
function-pointer tables) boots the original firmware. The fcc build calls into stock code for ~0.3%
of calls (kernel paths reached through tables kept by design); a GNU image measured 100% while
"matching" stock in every context. Check this BEFORE trusting a diff.

  stock_share.py TRACE.etr [--top 20]
Prints total calls, calls into 0x10000000-0x1083ffff (the stock image), and the most-called stock
functions (names from the stock function table).
"""
import collections, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

STOCK_LO, STOCK_HI = 0x10000000, 0x10840000

def main():
    path = sys.argv[1]
    top = int(sys.argv[sys.argv.index('--top') + 1]) if '--top' in sys.argv else 20
    M = etr.Maps(); tot = 0; c = collections.Counter()
    for r in etr.decode(path):
        if r[2] != 0x20: continue
        tot += 1
        if STOCK_LO <= r[3] < STOCK_HI: c[r[3]] += 1
    n = sum(c.values())
    print('%s: %d calls, %d (%.2f%%) into stock code, %d distinct stock functions'
          % (path, tot, n, 100.0 * n / max(tot, 1), len(c)))
    for va, k in c.most_common(top):
        f, _ = M.fn(va, False)
        print('  %8d  %08x  %s' % (k, va, M.name.get(f, '?')))

if __name__ == '__main__':
    main()
