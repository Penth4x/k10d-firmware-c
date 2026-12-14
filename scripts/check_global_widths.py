#!/usr/bin/env python3
"""check_global_widths.py -- every absolute global (extern in cpu/include/globals.h, .EQU in cpu/gen/syms.asm)
declared with a scalar type whose width differs from the width STOCK uses at that address, in the stock code of
the functions whose C uses it.

A NARROWER declaration silently truncates: `extern uint8_t uRam8000ff00;` read one byte (0x10) of the pointer
0x105aa434 that stock loads with `ld` -- a string parser was then handed address 0x10 and the SD card scan
quietly did nothing. A WIDER one reads/writes the neighbouring bytes.

Widths come from declare_new_globals.widths_in_stock (constant-register tracking; known answer 12/12).
A global is reported only when every stock access found agrees on one width; mixed widths (a union, a
struct base) are listed separately, never changed.
--apply rewrites the declared type (keeping volatile) to the stock width for the agreeing cases.
"""
import collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from declare_new_globals import widths_in_stock, GLOBALS, SYMS, TYPES
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

WIDTH = {'uint8_t': 8, 'int8_t': 8, 'char': 8, 'uchar': 8, 'byte': 8, 'undefined1': 8, 'bool': 8,
         'uint16_t': 16, 'int16_t': 16, 'short': 16, 'ushort': 16, 'undefined2': 16,
         'uint32_t': 32, 'int32_t': 32, 'int': 32, 'uint': 32, 'undefined4': 32, 'long': 32, 'ulong': 32}
SIGNED = {'int8_t': 'int8_t', 'char': 'int8_t', 'int16_t': 'int16_t', 'short': 'int16_t',
          'int32_t': 'int32_t', 'int': 'int32_t', 'long': 'int32_t'}

def main():
    apply = '--apply' in sys.argv
    g = open(GLOBALS).read()
    addr = {m.group(1): int(m.group(2), 16)
            for m in re.finditer(r'^_(\w+)\t\.EQU\t0x([0-9a-fA-F]+)', open(SYMS).read(), re.M)}
    decl = {}                                          # name -> (whole line, volatile, type)
    for m in re.finditer(r'^extern\s+(volatile\s+)?(\w+)\s+(\w+)\s*;[^\n]*$', g, re.M):
        if m.group(2) in WIDTH and m.group(3) in addr:
            decl[m.group(3)] = (m.group(0), m.group(1) or '', m.group(2))
    users = collections.defaultdict(set)              # name -> {stock fn va}
    addrof = set()                                    # names whose address C takes: a type change rescales &x + n
    for p in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d \w+ @ 0x([0-9a-f]+)', t[:2000])
        if not m: continue
        va = int(m.group(1), 16)
        for w in set(re.findall(r'\b[A-Za-z_]\w*\b', t)) & decl.keys():
            users[w].add(va)
            if re.search(r'&\s*%s\b' % w, t): addrof.add(w)
    narrow, wide, mixed, nostock = [], [], [], 0
    for name, (line, vol, typ) in sorted(decl.items()):
        ws = {widths_in_stock(va).get(addr[name]) for va in users.get(name, ())} - {None}
        if not ws: nostock += 1; continue
        if len(ws) > 1: mixed.append((name, typ, sorted(ws))); continue
        if name in addrof and WIDTH[typ] != min(ws): mixed.append((name, typ, sorted(ws) + ['&taken'])); continue
        w = ws.pop(); have = WIDTH[typ]
        if w == have: continue
        (narrow if have < w else wide).append((name, typ, w, vol, line))
    print('%d scalar absolute globals; %d used by C with a stock access found; %d unused/undecided'
          % (len(decl), len(decl) - nostock, nostock))
    print('NARROWER than stock (truncates): %d' % len(narrow))
    for n, t, w, _, _ in narrow: print('   %-28s declared %-10s stock %d-bit' % (n, t, w))
    print('WIDER than stock: %d' % len(wide))
    for n, t, w, _, _ in wide: print('   %-28s declared %-10s stock %d-bit' % (n, t, w))
    print('mixed widths in stock, or address taken in C (not changed, check by hand): %d' % len(mixed))
    for n, t, ws in mixed[:20]: print('   %-28s declared %-10s stock %s' % (n, t, ws))
    if apply:
        for n, t, w, vol, line in narrow + wide:
            nt = TYPES[w] if t not in SIGNED else {8: 'int8_t', 16: 'int16_t', 32: 'int32_t'}[w]
            g = g.replace(line, 'extern %s%s %s;' % (vol, nt, n), 1)
        open(GLOBALS, 'w').write(g)
        print('rewrote %d declarations' % (len(narrow) + len(wide)))
    return 1 if (narrow or wide) else 0

if __name__ == '__main__':
    sys.exit(main())
