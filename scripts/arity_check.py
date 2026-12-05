#!/usr/bin/env python3
"""arity_check.py — compare the OBSERVED argument arity of stock functions (qemu FRN_ARITY) with the
parameter count the tree declares (funcs.h).

  FRN_ETRACE=x.etr FRN_ARITY=stock_arity.txt qemu-system-frn -bios FWDC162B.BIN ...
  arity_check.py stock_arity.txt

A function declared with FEWER parameters than stock uses makes every call site drop arguments
(t1 #22258: dispatch_mode_event_request forwards r6 into a virtual call; Ghidra gave it 2 parameters,
so callers stopped passing &obj->reply). Observed arity is exact for executed paths: a register counts
only if the function (or a callee it forwards to) READ it before anything wrote it.
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import k10d_headers as K

def declared():
    out = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*[\w\s\*]+?\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if not m: continue
        a = m.group(2).strip()
        out[m.group(1)] = 0 if a in ('', 'void') else (99 if '...' in a else a.count(',') + 1)
    return out

def main():
    obs = {}
    for l in open(sys.argv[1]):
        va, ar, mask, calls = l.split()
        obs[int(va, 16)] = (int(ar), int(mask, 16), int(calls))
    D = declared()
    names = {va: (n, p) for n, va, p in K.all_entries(asm=True) if K.entries(p)[0][1] == va}
    short, asm_short, unknown = [], [], 0
    for va, (ar, mask, calls) in sorted(obs.items()):
        if va not in names: unknown += 1; continue
        n, p = names[va]
        d = D.get(n)
        if d is None or d >= ar: continue
        (asm_short if p.endswith(('.asm', '.s')) else short).append((va, n, d, ar, mask, calls, os.path.relpath(p, ROOT)))
    print('arity_check: %d executed functions; %d C functions declared SHORT of observed arity; '
          '%d asm; %d not in the tree' % (len(obs), len(short), len(asm_short), unknown))
    for va, n, d, ar, mask, calls, p in short:
        print('  %08x %-48s declared %d  observed %d (r4..r7 mask %x, %d calls)' % (va, n, d, ar, mask, calls))

if __name__ == '__main__':
    main()
