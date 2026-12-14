#!/usr/bin/env python3
"""check_interrupt_state.py -- interrupt-state instructions in stock that the C does not have.

Ghidra drops instructions that change only the PS register: STILM #n (interrupt level mask), ANDCCR #0xef /
ORCCR #0x10 (interrupt enable flag I), and PS saved to / restored from the stack. They change no memory and no
general register, so its data flow considers them dead -- but they decide which interrupts can run. The
recompiled companion ran its main loop at ILM 15 where stock runs at 17, so the link-request interrupt
(vector 37) never fired and the main CPU's commands went unanswered.

For each function, stock's counts of each kind are compared with the C's:
  STILM #n      __set_il(n)            (values compared)
  ANDCCR #0xef  __DI()
  ORCCR #0x10   __EI()
  ST PS,@-R15   companion_read_ps()  / LD @R15+,PS  companion_write_ps(v)   (gen/crt0.asm)
A function is listed when stock has more of any kind than the C.

  K10D_TREE=companion python3 scripts/check_interrupt_state.py
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE
import frdis
from k10d_tree import FUNCS_TSV

BOUNDS = {}
for _l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
    if _l.startswith('#'): continue
    _f = _l.split('\t')
    BOUNDS[int(_f[0], 16)] = (int(_f[1], 16), int(_f[2], 16))

def function_insns(va):
    """the function's instructions reachable from its entry, within its extent in the function table.
    An extent can hold more than one stock function (a boundary the table missed); code no branch of this
    function reaches is someone else's and is returned separately."""
    lo, hi = BOUNDS.get(va, (va, va))
    ins = {}; pc = lo
    while pc <= hi:
        t, L = frdis.dis1(pc); ins[pc] = (t, L); pc += L
    reach = set(); work = [va]
    while work:
        p = work.pop()
        if p in reach or p not in ins: continue
        reach.add(p); t, L = ins[p]; k, tg, d, _ = frdis.flow(p)
        if d and p + L in ins: reach.add(p + L)
        if tg and lo <= tg <= hi: work.append(tg)
        if k not in ('ret', 'jmp', 'bra'): work.append(p + L + (ins[p + L][1] if d and p + L in ins else 0))
    UNREACHED[va] = sorted(p for p in ins if p not in reach)
    return [(p, ins[p][0]) for p in sorted(reach)]

UNREACHED = {}

def stock_ops(va):
    ilm, di, ei, sps, lps = [], 0, 0, 0, 0
    if va >= 0xffc00: return [], 0, 0, 0, 0          # the vector table, not code
    try: insns = function_insns(va)
    except IndexError: insns = []
    for pc, t in insns:
        t = t.lower()
        m = re.match(r'stilm #(0x[0-9a-f]+|\d+)', t)
        if m: ilm.append(int(m.group(1), 0) & 0x1f)
        elif re.match(r'andccr #0xef', t): di += 1
        elif re.match(r'orccr #0x10', t): ei += 1
        elif re.match(r'st ps,', t): sps += 1
        elif re.match(r'ld @r15\+,ps', t): lps += 1
    return sorted(ilm), di, ei, sps, lps

def c_ops(t):
    body = re.sub(r'/\*.*?\*/', '', t, flags=re.S)
    ilm = sorted(int(x, 0) & 0x1f for x in re.findall(r'__set_il\(\s*(0x[0-9a-fA-F]+|\d+)\s*\)', body))
    asm = ' '.join(re.findall(r'__asm\s*\(\s*"([^"]*)"', body)).lower().replace('\\t', ' ').replace('\\n', ' ')
    return (ilm, len(re.findall(r'__DI\(\)', body)), len(re.findall(r'__EI\(\)', body)),
            len(re.findall(r'st\s+ps', asm)) + len(re.findall(r'\bcompanion_read_ps\(\)', body)),
            len(re.findall(r'ld\s+@r15\+\s*,\s*ps', asm)) + len(re.findall(r'\bcompanion_write_ps\(', body)))

def main():
    n = 0; merged = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h: continue
        s = stock_ops(int(h.group(2), 16)); c = c_ops(t)
        miss = []
        si, ci = list(s[0]), list(c[0])
        for x in ci:
            if x in si: si.remove(x)
        if si: miss.append('STILM %s' % ','.join('#%d' % x for x in si))
        for k, name in ((1, 'DI'), (2, 'EI'), (3, 'ST PS'), (4, 'LD PS')):
            if s[k] > c[k]: miss.append('%s x%d' % (name, s[k] - c[k]))
        if miss:
            n += 1; print('  %-48s %s' % (h.group(1), ', '.join(miss)))
        un = UNREACHED.get(int(h.group(2), 16), [])
        if any(re.match(r'(st ps,|ld @r15\+,ps|stilm|andccr #0xef|orccr #0x10)', frdis.dis1(x)[0]) for x in un):
            merged.append('%s (%d instructions past its own code)' % (h.group(1), len(un)))
    print('%d functions with interrupt-state instructions the C lacks' % n)
    if merged:
        print('%d table extents hold another, unrecovered function with interrupt-state code (boundary gaps):' % len(merged))
        for m in merged: print('    ' + m)

if __name__ == '__main__':
    main()
