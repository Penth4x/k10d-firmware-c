#!/usr/bin/env python3
"""merged_tails.py -- find functions whose C lost constants where the decompiler merged branch tails.

Stock pattern: several paths each load a different constant into the same register and branch to one shared tail
(`ldi #K,rN ; bra L` or `bra:d L` with `ldi #K,rN` in its delay slot). Ghidra may merge those paths and keep a
single constant (dispatch_event_by_id_1050b652: eight flag bits became one 0x200000, so the capture's waiter never
woke). For every stock function with such a group -- >= 2 distinct constants into the same register at the same
tail -- report the constants that appear nowhere in the function's C source.

Usage: merged_tails.py [--all]      (default: only functions with a missing constant)
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

LDI = re.compile(r'^ldi:(?:8|20|32) #(0x[0-9a-f]+|\d+),(r\d+)$')
BRA = re.compile(r'^bra(:d)? (0x[0-9a-f]+)$')


def groups(a, e):
    """{(tail, reg): {constant: [load address]}} for constants that reach a branch to `tail`"""
    ins, pc = [], a
    while pc <= e:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        ins.append((pc, t.split('  ')[0].split(' <')[0].strip())); pc += L
    out = {}
    for i, (pc, t) in enumerate(ins):
        m = BRA.match(t)
        if not m: continue
        tail = int(m.group(2), 16)
        cand = []
        if m.group(1) and i + 1 < len(ins): cand.append(ins[i + 1])       # delay slot
        if i > 0: cand.append(ins[i - 1])                                 # just before the branch
        for cpc, ct in cand:                     # both: `ldi #K,r5; bra:d T; ldi #0x68,r4` loads one per slot
            mm = LDI.match(ct)
            if mm:
                k = int(mm.group(1), 0)
                out.setdefault((tail, mm.group(2)), {}).setdefault(k, []).append(cpc)
    return {g: v for g, v in out.items() if len(v) >= 2}


_DEFINES = None
def defines():
    """NAME -> value for the numeric #defines in cpu/include (E_ID, E_OBJ, ...)"""
    global _DEFINES
    if _DEFINES is None:
        _DEFINES = {}
        d = os.path.join(ROOT, TREE, 'include')
        for f in os.listdir(d):
            if not f.endswith('.h'): continue
            for m in re.finditer(r'(?m)^\s*#\s*define\s+(\w+)\s+\(?\s*(-?\s*(?:0x[0-9a-fA-F]+|\d+))[uUlL]*\s*\)?\s*(?:/[/*].*)?$',
                                 open(os.path.join(d, f), encoding='latin-1').read()):
                try: _DEFINES[m.group(1)] = int(m.group(2).replace(' ', ''), 0) & 0xffffffff
                except ValueError: pass
    return _DEFINES


def c_constants(path):
    """every value the C names: literals (negative ones as their 32-bit pattern) and numeric #define names"""
    t = open(path, encoding='latin-1').read()
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    vals = set()
    for neg, x in re.findall(r'(-\s*)?\b(0x[0-9a-fA-F]+|\d+)\b', t):
        v = int(x, 0); vals.add(v)
        if neg: vals.add(-v & 0xffffffff)
    D = defines()
    vals |= {D[w] for w in re.findall(r'\b([A-Z_][A-Z0-9_]*)\b', t) if w in D}
    return vals


def present(k, have):
    """a stock 8-bit load of k is sign-extended when the code follows it with extsb: accept either form"""
    return k in have or (0x80 <= k <= 0xff and (k | 0xffffff00) in have)


def main():
    show_all = '--all' in sys.argv
    srcs = {}
    for dp, _, fs in os.walk(os.path.join(ROOT, TREE, 'src')):
        for f in fs:
            if f.endswith('.c'):
                p = os.path.join(dp, f)
                with open(p, encoding='latin-1') as fh:
                    m = re.search(r'@k10d (\S+) @ 0x([0-9a-fA-F]+)', fh.read(400))
                if m: srcs[int(m.group(2), 16)] = (m.group(1), p)
    n = 0
    for line in open(os.path.join(HERE, 'data', FUNCS_TSV)):
        if line.startswith('#'): continue
        f = line.rstrip('\n').split('\t')
        if len(f) < 4 or f[1] == '-': continue
        va, a, e = int(f[0], 16), int(f[1], 16), int(f[2], 16)
        if va not in srcs: continue
        g = groups(a, e)
        if not g: continue
        have = c_constants(srcs[va][1])
        miss = [(tail, reg, sorted(k for k in ks if not present(k, have))) for (tail, reg), ks in sorted(g.items())]
        miss = [m for m in miss if m[2]]
        if miss or show_all:
            n += 1
            print('%s 0x%08x %s' % (srcs[va][0], va, os.path.relpath(srcs[va][1], ROOT)))
            for tail, reg, ks in miss:
                print('    tail 0x%08x %s: missing in C: %s (all: %s)' % (tail, reg, ', '.join('0x%x' % k for k in ks),
                      ', '.join('0x%x' % k for k in sorted(g[(tail, reg)]))))
    print('%d function(s)' % n)


if __name__ == '__main__':
    main()
