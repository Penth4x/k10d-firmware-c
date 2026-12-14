#!/usr/bin/env python3
"""companion_volatile.py -- which companion globals must be volatile, computed from stock.

fcc, like any C compiler, may keep a global in a register across a loop or merge two stores to it. That is
wrong for exactly two kinds of global in the companion (there is no RTOS and no other bus master: the main
CPU's link bytes reach RAM only through the companion's own receive code, in its interrupt handlers):
  (a) the on-chip I/O registers, 0x0-0xfff -- hardware changes them and every access is an action;
  (b) RAM shared between an interrupt handler and the code it interrupts: touched in the call tree of a
      handler AND in the call tree of the reset entry (main loop).
Everything else stays an ordinary global.

"Touched" is taken from stock, per function: every RAM address loaded/stored at a constant address
(declare_new_globals.widths_in_stock) plus every RAM address loaded into a register by LDI (a base for
indexed or pointer access -- the reply buffer at 0x3c2ca is only ever reached through its base). Call
trees follow CALL / LDI #fn,R12; CALL @R12 between the functions in data/companion_functions.tsv.

  K10D_TREE=companion python3 scripts/companion_volatile.py [--apply]
--apply rewrites companion/include/globals.h: `extern volatile T name;` for the names in (a) and (b),
plain `extern T name;` for the rest.
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
os.environ.setdefault('K10D_TREE', 'companion')
sys.path.insert(0, HERE)
import frdis
from declare_new_globals import widths_in_stock

RESET = 0xd55ba
VECTORS = 0xffc00
RAM = (0x3c000, 0x40000)

FN = {}
for l in open(os.path.join(HERE, 'data', 'companion_functions.tsv')):
    if l.startswith('#'): continue
    f = l.rstrip('\n').split('\t'); FN[int(f[0], 16)] = (int(f[1], 16), int(f[2], 16), f[3])

import json
CODE_TABLES = {int(k, 16): v for k, v in json.load(open(os.path.join(HERE, 'data', 'companion_code_tables.json'))).items()}

def scan(va):
    """(callees, RAM addresses loaded as LDI constants) of one function, over its table extent"""
    lo, hi = FN[va][0], FN[va][1]
    calls, consts = set(), set(); pc = lo; r12 = None
    while pc <= hi:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        m = re.match(r'ldi:(?:20|32) #0x([0-9a-f]+),(r\d+)$', t)
        if m:
            v = int(m.group(1), 16)
            if RAM[0] <= v < RAM[1]: consts.add(v)
            for b, ents in CODE_TABLES.items():                 # any address inside a code table (copy loops
                if b <= v <= b + 4 * len(ents):                 # start at its end) reaches every entry
                    calls.update(ents)
            if m.group(2) == 'r12': r12 = v
        m = re.match(r'call(?::d)? 0x([0-9a-f]+)$', t)
        if m: calls.add(int(m.group(1), 16))
        if re.match(r'call(?::d)? @r12$', t) and r12 is not None: calls.add(r12)
        pc += L
    return {c for c in calls if c in FN}, consts

def handlers():
    """the interrupt handlers stock's vector table names (vector n at TBR + 0x3fc - 4n; 0xffffffff = none)"""
    out = set()
    for n in range(256):
        a = VECTORS + 0x3fc - 4 * n
        v = (frdis.r16(a) << 16) | frdis.r16(a + 2)
        if v in FN and v != RESET: out.add(v)
    return out

def closure(roots, graph):
    seen = set(); work = list(roots)
    while work:
        f = work.pop()
        if f in seen: continue
        seen.add(f); work += graph.get(f, ())
    return seen

def main():
    graph, touched = {}, {}
    for va in FN:
        c, k = scan(va); graph[va] = c
        touched[va] = k | {a for a in widths_in_stock(va) if RAM[0] <= a < RAM[1]}
    isr = closure(handlers(), graph)
    main_ = closure([RESET], graph)
    in_isr = set().union(*(touched[f] for f in isr))
    in_main = set().union(*(touched[f] for f in main_ - isr)) | set().union(*(touched[f] for f in main_ & isr))
    # a function reachable from both trees is both: what it touches is shared if the other tree touches it too
    only_main = set().union(*(touched[f] for f in main_ - isr))
    shared = (in_isr & only_main) | set().union(*(touched[f] for f in main_ & isr))
    # every function must be placed: one neither tree reaches means a dispatch form the graph does not follow
    orphans = set(FN) - isr - main_
    print('%d interrupt handlers, %d functions in their call trees, %d reachable from reset (%d in both)'
          % (len(handlers()), len(isr), len(main_), len(main_ & isr)))
    print('%d functions reached by neither tree%s' % (len(orphans), ': ' + ' '.join(sorted(FN[f][2] for f in orphans)[:40]) if orphans else ''))
    print('%d RAM addresses shared between interrupt and main code' % len(shared))
    gh = os.path.join(ROOT, 'companion', 'include', 'globals.h')
    lines = open(gh).read().split('\n'); out = []; nv = nio = nram = 0; kept = 0
    for l in lines:
        m = re.match(r'^extern\s+(volatile\s+)?(.+?)(\s*\*+\s*(?:volatile\s+)?|\s+)(\w+)(\s*\[[^\]]*\])?\s*;(.*)$', l)
        if not m or '(' in l: out.append(l); continue
        _, typ, sep, name, arr, rest = m.groups()
        am = re.search(r'(?:DAT|Ram)_?([0-9a-f]{8})$', name)
        a = int(am.group(1), 16) if am else None
        want = a is not None and (a < 0x1000 or a in shared)
        ptr = '*' in sep
        if ptr: decl = 'extern %s %s%s %s%s;%s' % (typ, sep.replace('volatile', '').strip(), ' volatile' if want else '', name, arr or '', rest)
        else: decl = 'extern %s%s %s%s;%s' % ('volatile ' if want else '', typ, name, arr or '', rest)
        if want:
            nv += 1
            if a < 0x1000: nio += 1
            else: nram += 1
        out.append(decl)
    print('globals.h: %d volatile (%d I/O, %d shared RAM), %d plain' % (nv, nio, nram, sum(1 for l in out if l.startswith('extern')) - nv))
    if '--apply' in sys.argv:
        open(gh, 'w').write('\n'.join(out)); print('applied')

if __name__ == '__main__':
    main()
