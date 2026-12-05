#!/usr/bin/env python3
"""first_calls_after.py — functions an effect trace calls for the FIRST time after an instruction
count (typically the ic an input_run.py key step logged). Used to find the function that marks a
screen or reaction (a screen's constructor / event method), to use as an fn= trigger in a scenario.

  first_calls_after.py TRACE.etr IC [--task tN] [--max 60]
Prints: ic  task  function   (in first-call order; constructors and *_screen names are the usual
screen markers). Names come from the stock map unless ETR_MAP points elsewhere.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr

def main():
    path, k = sys.argv[1], int(sys.argv[2], 0)
    task = sys.argv[sys.argv.index('--task') + 1] if '--task' in sys.argv else None
    mx = int(sys.argv[sys.argv.index('--max') + 1]) if '--max' in sys.argv else 60
    M = etr.Maps(); before = set(); seen = set(); out = []
    for r in etr.decode(path):
        if r[2] != 0x20: continue
        if r[0] < k: before.add(r[3]); continue
        if r[3] in before or r[3] in seen: continue
        if task and r[1] != task: continue
        seen.add(r[3])
        out.append((r[0], r[1], M.name.get(M.fn(r[3], False)[0], '0x%x' % r[3]), r[5]))
    for ic, t, n, r4 in out[:mx]:
        print('%10d %-6s %s(r4=0x%x)' % (ic, t, n, r4))
    print('%d function(s) first called after ic %d' % (len(out), k))

if __name__ == '__main__':
    main()
