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
    regs = {}; bases = {}; slot = None; used = False; pc = va
    while pc < va + n:
        t, L = frdis.dis1(pc); pc += L
        # the base register (or a register derived from it) overwritten: it no longer names the object.
        # Anything stored through it afterwards belongs to some other object (r8 reused for a sub-object).
        mw = re.match(r'(?!st|cmp|btst)\S+\s+.*,(r\d+)$', t) or re.match(r'(?:ld|ldi\S*|mov|lduh|ldub)\s+\S+,(r\d+)$', t)
        if mw:
            wr = mw.group(1)
            if wr == base and used and not t.startswith(('st', 'cmp')): base = '__dead__'   # setup writes before the first store are fine
            if wr in bases and not t.startswith(('st', 'cmp')) and not re.match(r'ld @\(r14,', t): bases.pop(wr, None)
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),(r\d+)', t)
        if m: regs[m.group(2)] = int(m.group(1), 0); continue
        # the object kept in a frame slot (stock reloads it per store): the first `st rX,@(r14,K)` names it
        m = re.match(r'st (r\d+),@\(r14,(-?\d+)\)', t)
        if m and slot is None and pc - va < 0x40: slot = int(m.group(2))
        m = re.match(r'ld @\(r14,(-?\d+)\),(r\d+)', t)
        if m and slot is not None and int(m.group(1)) == slot:
            bases[m.group(2)] = 0; regs.pop(m.group(2), None); continue
        m = re.match(r'(?:addn|add)2? #(-?\d+|0x[0-9a-f]+),(r\d+)', t)   # rX += K (e.g. addn #1,r13)
        if m and isinstance(regs.get(m.group(2)), int):
            regs[m.group(2)] += int(m.group(1), 0); continue
        m = re.match(r'mov (r\d+),(r\d+)', t)
        if m:
            regs[m.group(2)] = regs.get(m.group(1)); bases.pop(m.group(2), None)
            if m.group(1) == base: bases[m.group(2)] = 0
            continue
        m = re.match(r'addn (r\d+),(r\d+)', t)                     # rX = base + K  (K from an earlier ldi)
        if m and (m.group(1) == base or m.group(1) in bases) and isinstance(regs.get(m.group(2)), int):
            bases[m.group(2)] = regs[m.group(2)] + (0 if m.group(1) == base else bases[m.group(1)]); continue
        m = re.match(r'(st|sth|stb) (r\d+),@\(r13,(r\d+)\)', t)
        if m and (m.group(3) == base or m.group(3) in bases):
            w = {'st': 4, 'sth': 2, 'stb': 1}[m.group(1)]
            v = regs.get(m.group(2)); k = 0 if m.group(3) == base else bases[m.group(3)]
            r13 = regs.get('r13')
            if isinstance(r13, int): out.append((r13 + k, w, v)); used = True   # unknown offset: not a constant store
            continue
        m = re.match(r'(st|sth|stb) (r\d+),@(r\d+)$', t)
        if m and (m.group(3) == base or m.group(3) in bases):
            k = 0 if m.group(3) == base else bases[m.group(3)]
            out.append((k, {'st': 4, 'sth': 2, 'stb': 1}[m.group(1)], regs.get(m.group(2)))); used = True
            continue
        # a conditional/unconditional branch ends the straight-line stretch: record a BREAK so callers never
        # treat stores from different paths as one sequence
        mn = t.split()[0].split(':')[0]
        # a CALL also ends it: a C store run never spans a call, and stock stores after a call are a separate run
        if (mn.startswith('b') and mn not in ('band', 'bandl', 'bandh', 'bor', 'borl', 'borh', 'beor', 'beorl', 'beorh', 'btstl', 'btsth')) or mn in ('jmp', 'call'):
            out.append(None)
        if t.startswith(('ret', 'jmp', 'call')):
            regs = {k: v for k, v in regs.items() if k in ('r8', 'r9', 'r10', 'r11')}   # callee-saved survive
        if t.startswith('ret'): break
    return out

def main():
    va = int(sys.argv[1], 16)
    n = int(sys.argv[sys.argv.index('--len') + 1], 0) if '--len' in sys.argv else 0x200
    base = sys.argv[sys.argv.index('--base') + 1] if '--base' in sys.argv else 'r8'
    for s in stores(va, n, base):
        if s is None: print('  ----'); continue
        o, w, v = s
        print('  +0x%02x  w%d  %s' % (o, w, '?' if v is None else hex(v)))

if __name__ == '__main__':
    main()
