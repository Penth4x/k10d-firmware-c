#!/usr/bin/env python3
"""irq_align.py — compare interrupt contexts invocation by invocation, tolerant of timing.

A timer IRQ fires every N emulated instructions. Recompiled code takes a different number of instructions
to reach the same point, so a tick that lands before a handler registration in stock lands after it in
the candidate (irq41: stock registers its handler after 4 ticks, the candidate after 7). etr.py diff then
reports a divergence at call #12 that is not a code difference.

Each IRQ context is split into invocations (IRQ entry .. RETI). An invocation's signature is its sequence of
callee names (registers are the interrupted code's leftovers at entry, not arguments). The two invocation
lists are aligned with difflib; reported: how many invocations match after alignment, and the first
mismatching block (stock vs candidate signatures).
  irq_align.py stock.etr cand.etr [--ctx irq41,irq43]
"""
import difflib, os, sys
from collections import defaultdict
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

def invocations(path, cand, want):
    M = etr.Maps(); inv = defaultdict(list); cur = {}
    for r in etr.decode(path):
        ctx = r[1]
        if not ctx.startswith('irq') or (want and ctx not in want): continue
        if r[2] == 0x23:
            cur[ctx] = []
        elif r[2] == 0x20 and ctx in cur:
            v, _ = M.fn(r[3], cand); cur[ctx].append(M.name.get(v) or ('cand' if cand else hex(r[3])))
        elif r[2] == 0x22 and ctx in cur:
            inv[ctx].append(tuple(n for n in cur.pop(ctx) if n != 'cand'))
    return inv

def main():
    want = set(sys.argv[sys.argv.index('--ctx') + 1].split(',')) if '--ctx' in sys.argv else None
    S = invocations(sys.argv[1], False, want); C = invocations(sys.argv[2], True, want)
    for ctx in sorted(set(S) | set(C), key=lambda c: -len(S.get(c, []))):
        s, c = S.get(ctx, []), C.get(ctx, [])
        sm = difflib.SequenceMatcher(None, s, c, autojunk=False)
        same = sum(b.size for b in sm.get_matching_blocks())
        print('%-6s stock %6d invocations, cand %6d, aligned-equal %6d (%.1f%% of stock)' % (
            ctx, len(s), len(c), same, 100.0 * same / max(1, len(s))))
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal' or (i1 == 0 and j1 == 0) or i1 >= len(s) - 1:
                continue
            print('    first mismatch at stock invocation #%d (%s):' % (i1, tag))
            for k in range(i1, min(i2, i1 + 2)): print('      S: %s' % ' > '.join(s[k][:8]))
            for k in range(j1, min(j2, j1 + 2)): print('      C: %s' % ' > '.join(c[k][:8]))
            break

if __name__ == '__main__':
    main()
