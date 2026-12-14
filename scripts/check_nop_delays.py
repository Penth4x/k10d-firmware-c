#!/usr/bin/env python3
"""check_nop_delays.py -- stock functions whose NOP runs the C does not have.

Ghidra drops NOP instructions (they compute nothing), but stock uses them for timing: calibrated delay loops
(busy_wait_on_mode_flag: 25-32 NOPs a pass), fixed delays (empty_stub_000e33c4: 32 NOPs), and the settle
sequence after writing standby control 0x481 (two reads + 5 NOPs). Without them the companion's delays were
~10x short and every timing loop above them raced ahead (the main link fell out of step with stock).

Lists every function (below the RAM-copied flash programmer) with a run of >= 3 NOPs in stock, and how many
__asm NOPs its C has.

  K10D_TREE=companion python3 scripts/check_nop_delays.py
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
from k10d_tree import TREE, FUNCS_TSV

def main():
    src = {}
    for p in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
        t = open(p, errors='replace').read(); m = re.search(r'@k10d (\w+) @', t[:400])
        if m: src[m.group(1)] = t
    short = 0
    for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
        if l.startswith('#'): continue
        f = l.rstrip('\n').split('\t'); lo, hi, name = int(f[1], 16), int(f[2], 16), f[3]
        if lo >= 0xf8000: continue
        pc = lo; n = run = mx = 0
        while pc <= hi:
            try: t, L = frdis.dis1(pc)
            except Exception: break
            if t == 'nop': n += 1; run += 1; mx = max(mx, run)
            else: run = 0
            pc += L
        if mx >= 3:
            c = len(re.findall(r'__asm\s*\(\s*"\\tNOP"', src.get(name, '')))
            flag = '' if c >= n else '   <-- C has fewer'
            short += bool(flag)
            print('  %-40s stock %3d NOPs (run %2d)  C %3d%s' % (name, n, mx, c, flag))
    print('%d functions with fewer NOPs in C than in stock' % short)

if __name__ == '__main__':
    main()
