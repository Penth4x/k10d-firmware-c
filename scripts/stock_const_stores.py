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

def stores(va, n=0x200, base='r8'):
    """[(offset, width, value or None)] in program order"""
    out = []
    regs = {}; bases = {}; pc = va
    while pc < va + n:
        t, L = frdis.dis1(pc); pc += L
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),(r\d+)', t)
        if m: regs[m.group(2)] = int(m.group(1), 0); continue
        m = re.match(r'(?:addn|add)2? #(-?\d+|0x[0-9a-f]+),(r\d+)', t)   # rX += K (e.g. addn #1,r13)
        if m and isinstance(regs.get(m.group(2)), int):
            regs[m.group(2)] += int(m.group(1), 0); continue
        m = re.match(r'mov (r\d+),(r\d+)', t)
        if m:
            regs[m.group(2)] = regs.get(m.group(1)); bases.pop(m.group(2), None)
            if m.group(1) == base: bases[m.group(2)] = 0
            continue
        m = re.match(r'addn %s,(r\d+)' % base, t)                  # rX = base + K  (K from an earlier ldi)
        if m and isinstance(regs.get(m.group(1)), int):
            bases[m.group(1)] = regs[m.group(1)]; continue
        m = re.match(r'(st|sth|stb) (r\d+),@\(r13,(r\d+)\)', t)
        if m and (m.group(3) == base or m.group(3) in bases):
            w = {'st': 4, 'sth': 2, 'stb': 1}[m.group(1)]
            v = regs.get(m.group(2)); k = 0 if m.group(3) == base else bases[m.group(3)]
            out.append((regs.get('r13', -1) + k, w, v))
            continue
        m = re.match(r'(st|sth|stb) (r\d+),@(r\d+)$', t)
        if m and (m.group(3) == base or m.group(3) in bases):
            k = 0 if m.group(3) == base else bases[m.group(3)]
            out.append((k, {'st': 4, 'sth': 2, 'stb': 1}[m.group(1)], regs.get(m.group(2))))
            continue
        if t.startswith(('ret', 'jmp', 'call')):
            regs = {k: v for k, v in regs.items() if k in ('r8', 'r9', 'r10', 'r11')}   # callee-saved survive
        if t.startswith('ret'): break
    return out

def main():
    va = int(sys.argv[1], 16)
    n = int(sys.argv[sys.argv.index('--len') + 1], 0) if '--len' in sys.argv else 0x200
    base = sys.argv[sys.argv.index('--base') + 1] if '--base' in sys.argv else 'r8'
    for o, w, v in stores(va, n, base):
        print('  +0x%02x  w%d  %s' % (o, w, '?' if v is None else hex(v)))

if __name__ == '__main__':
    main()
