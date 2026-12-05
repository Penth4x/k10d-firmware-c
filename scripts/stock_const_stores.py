#!/usr/bin/env python3
"""stock_const_stores.py — the constant stores a stock function makes through one base register.

For straight-line initialisers (constructors): tracks ldi/mov constants per register and prints every
`st/sth/stb rS,@(r13,rB)` and `st rS,@rB` with the offset (r13), width and value, in program order.
It is the oracle for which fields stock writes, at what width, with what value.
  stock_const_stores.py <hex va> [--len 0x200] [--base r8]
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import frdis

def main():
    va = int(sys.argv[1], 16)
    n = int(sys.argv[sys.argv.index('--len') + 1], 0) if '--len' in sys.argv else 0x200
    base = sys.argv[sys.argv.index('--base') + 1] if '--base' in sys.argv else 'r8'
    regs = {}; pc = va
    while pc < va + n:
        t, L = frdis.dis1(pc); pc += L
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),(r\d+)', t)
        if m: regs[m.group(2)] = int(m.group(1), 0); continue
        m = re.match(r'mov (r\d+),(r\d+)', t)
        if m: regs[m.group(2)] = regs.get(m.group(1)); continue
        m = re.match(r'(st|sth|stb) (r\d+),@\(r13,%s\)' % base, t)
        if m:
            w = {'st': 4, 'sth': 2, 'stb': 1}[m.group(1)]
            v = regs.get(m.group(2))
            print('  +0x%02x  w%d  %s' % (regs.get('r13', -1), w, '?' if v is None else hex(v)))
            continue
        m = re.match(r'(st|sth|stb) (r\d+),@%s$' % base, t)
        if m:
            v = regs.get(m.group(2))
            print('  +0x00  w%d  %s' % ({'st': 4, 'sth': 2, 'stb': 1}[m.group(1)], '?' if v is None else hex(v)))
            continue
        if t.startswith(('ret', 'jmp', 'call')):
            regs = {k: v for k, v in regs.items() if k in ('r8', 'r9', 'r10', 'r11')}   # callee-saved survive
        if t.startswith('ret'): break

if __name__ == '__main__':
    main()
