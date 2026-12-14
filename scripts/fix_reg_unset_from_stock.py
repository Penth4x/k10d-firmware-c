#!/usr/bin/env python3
"""fix_reg_unset_from_stock.py -- resolve __frv_reg_unset(k) call arguments from stock's own code.

Ghidra writes __frv_reg_unset(k) where a callee reads argument register rk and the decompiler lost where rk
came from. Stock's code says it. The n-th call to a callee in the C is matched with the n-th call to the same
address in stock's function; walking back from that stock call to the last instruction that set rk (straight
line only -- a branch target, a call or the function entry in between ends the walk):

  LDI #c,rk                       -> the constant c
  LD/LDUH/LDUB @rX,rk  (rX = constant address A, set by LDI)
  DMOV/DMOVH/DMOVB @A,r13 ; MOV r13,rk
                                  -> IO32/IO16/IO8(A): the global at A
  and if, after rk was set, it was stored with ST/STH/STB rk,@rX (rX = constant A) before the call
                                  -> the global at A ("the value it just stored" -- FUN_000d084e's last
                                     clear_bit3_and_halt; the transfer it sent was garbage)

Anything else (computed values, parameters already handled by fix_passthrough_args.py) is listed, not changed.
Only RAM/I-O addresses (0x0-0xfff, 0x3c000-0x3ffff) become IOn(); others stay constants.

  K10D_TREE=companion python3 scripts/fix_reg_unset_from_stock.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

FN, NAME2VA = {}, {}
for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
    if l.startswith('#'): continue
    f = l.rstrip('\n').split('\t'); FN[int(f[0], 16)] = (int(f[1], 16), int(f[2], 16), f[3]); NAME2VA[f[3]] = int(f[0], 16)
W = {'ld': 32, 'lduh': 16, 'ldub': 8, 'st': 32, 'sth': 16, 'stb': 8, 'dmov': 32, 'dmovh': 16, 'dmovb': 8}

def lowaddr(a): return a < 0x1000 or 0x3c000 <= a < 0x40000

def stock_calls(va):
    """[(callee address, [instructions before the call, newest first, straight-line])] in stock order"""
    lo, hi, _ = FN[va]; ins = []; pc = lo
    while pc <= hi:
        t, L = frdis.dis1(pc); ins.append((pc, t)); pc += L
    targets = set()
    for p, t in ins:
        k, tg, d, _ = frdis.flow(p)
        if tg: targets.add(tg)
    out = []; r12 = None
    for i, (p, t) in enumerate(ins):
        m = re.match(r'ldi:20 #0x([0-9a-f]+),r12$', t)
        if m: r12 = int(m.group(1), 16)
        c = None
        m = re.match(r'call(:d)? 0x([0-9a-f]+)$', t)
        if m: c = int(m.group(2), 16)
        elif re.match(r'call(:d)? @r12$', t): c = r12
        if c is None: continue
        back = []
        if t.startswith('call:d') and i + 1 < len(ins): back.append(ins[i + 1])     # the delay slot runs first
        for q in range(i - 1, -1, -1):
            back.append(ins[q])
            if ins[q][0] in targets or ins[q][1].startswith(('call', 'ret', 'jmp', 'bra', 'b')) and not ins[q][1].startswith(('btst', 'band', 'bor', 'beor')): break
            if ins[q][0] in targets: break
        out.append((c, back))
    return out

def resolve(back, reg):
    """the C expression for register reg at the call, or None"""
    consts = {}
    stored = None
    # walk newest-first; remember a store of reg to a constant address seen AFTER (i.e. earlier in the walk) its set
    for j, (p, t) in enumerate(back):
        op = t.split(None, 1)[0].split(':')[0]; args = [a.strip() for a in t.split(None, 1)[1].split(',')] if ' ' in t else []
        if op in ('st', 'sth', 'stb') and len(args) == 2 and args[0] == reg:
            m = re.fullmatch(r'@(r\d+)', args[1])
            if m:
                # the address register's value: an LDI further back
                for p2, t2 in back[j + 1:]:
                    m2 = re.match(r'ldi:(?:20|32|8) #(0x[0-9a-f]+|\d+),%s$' % m.group(1), t2)
                    if m2:
                        a = int(m2.group(1), 0)
                        if lowaddr(a) and stored is None: stored = 'IO%d(0x%x)' % (W[op], a)
                        break
                    if re.search(r',%s$' % m.group(1), t2): break
            continue
        if args and args[-1] == reg and not op.startswith(('st', 'cmp', 'btst', 'b')):
            if stored: return stored
            m = re.match(r'ldi:(?:8|20|32) #(-?0x[0-9a-f]+|-?\d+),', t)
            if m: return hex(int(m.group(1), 0) & 0xffffffff)
            if op in ('ld', 'lduh', 'ldub'):
                m = re.fullmatch(r'@(r\d+)', args[0])
                if m:
                    for p2, t2 in back[j + 1:]:
                        m2 = re.match(r'ldi:(?:20|32) #(0x[0-9a-f]+),%s$' % m.group(1), t2)
                        if m2:
                            a = int(m2.group(1), 16)
                            return 'IO%d(0x%x)' % (W[op], a) if lowaddr(a) else None
                        if re.search(r',%s$' % m.group(1), t2): return None
            if op == 'mov' and args[0] == 'r13':
                for p2, t2 in back[j + 1:]:
                    m2 = re.match(r'(dmovb?h?) @0x([0-9a-f]+),r13$', t2)
                    if m2: return 'IO%d(0x%x)' % (W[m2.group(1)], int(m2.group(2), 16))
                    if re.search(r',r13$', t2): return None
            return None
    return stored

def main():
    apply = '--apply' in sys.argv; fixed = 0; left = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        if '__frv_reg_unset' not in t: continue
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h or int(h.group(2), 16) not in FN: continue
        calls = stock_calls(int(h.group(2), 16))
        new = t; changes = []
        for m in reversed(list(re.finditer(r'\b(\w+)\s*\(([^;()]*(?:\([^;()]*\)[^;()]*)*)\)\s*;', t))):
            if '__frv_reg_unset' not in m.group(2) or m.group(1) not in NAME2VA: continue
            callee = NAME2VA[m.group(1)]
            nth = sum(1 for x in re.finditer(r'\b%s\s*\(' % re.escape(m.group(1)), t[:m.start()]))
            sc = [b for c, b in calls if c == callee]
            if nth >= len(sc): left.append('%s: %s call #%d not found in stock' % (h.group(1), m.group(1), nth)); continue
            seg = m.group(0); nseg = seg
            for k in re.findall(r'__frv_reg_unset\((\d+)\)', seg):
                e = resolve(sc[nth], 'r%s' % k)
                if e: nseg = nseg.replace('__frv_reg_unset(%s)' % k, e, 1); changes.append('%s r%s=%s' % (m.group(1), k, e))
                else: left.append('%s: %s r%s not resolvable from stock' % (h.group(1), m.group(1), k))
            if nseg != seg: new = new[:m.start()] + nseg + new[m.end():]
        if changes:
            fixed += len(changes); print('  %-44s %s' % (h.group(1), '; '.join(reversed(changes))))
            if apply:
                if 'IO' in ''.join(changes) and 'bits8.h' not in new:
                    new = new.replace('#include "funcs.h"\n', '#include "funcs.h"\n#include "bits8.h"\n', 1)
                open(p, 'w').write(new)
    for l in left[:40]: print('  ?  ' + l)
    print('%d arguments resolved from stock%s; %d left' % (fixed, ' (fixed)' if apply else '', len(left)))

if __name__ == '__main__':
    main()
