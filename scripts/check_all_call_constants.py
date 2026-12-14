#!/usr/bin/env python3
"""check_all_call_constants.py -- every call's constant FIRST argument, C vs stock, for every C function.

Generalises check_call_constants.py (one callee) to all callees. The decompile sometimes attaches a
call's constant to the wrong call (delay-slot shifts), invents one where stock passes a value, or drops
a value for a constant; none of these changes the call sequence, so trace diffs see them only as
timing or data differences far downstream (the kernel delays of 4720652b / b776b0ed).

Per C function (its stock extent = entry .. next catalogued function, since catalog ends stop short):
  stock: each direct call (ldi:32 #callee,r12 ; call[:d] @r12, or call[:d] <label>) with its r4 -- a
         constant from 'ldi #N,r4' (delay slot first, else the last r4 write before the call in the
         same straight-line run), otherwise VAR;
  C:     each call `name(first_arg, ...)` with a literal first argument, otherwise VAR.
Reported per (caller, callee):
  VALUES  the multisets of constants differ (a constant one side never uses);
  PLACES  same constants, but attached after different preceding calls (only when the callee is
          called with more than one distinct constant).
VAR on either side is not judged. Output is sorted by caller; a summary goes to stderr.

  check_all_call_constants.py [--only CALLER ...] [--callee NAME]
"""
import argparse, bisect, collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import frdis
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(HERE)

CAT = [l.split() for l in open(os.path.join(HERE, 'data', FUNCS_TSV)) if not l.startswith('#')]
STARTS = sorted({int(f[1], 16) for f in CAT})
A2N = {}
N2A = {}
for f in CAT:
    a = int(f[1], 16); A2N.setdefault(a, f[3]); N2A.setdefault(f[3], a)
for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')) + glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm')):
    m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', open(f, errors='replace').read(2000))
    if m: N2A[m.group(1)] = int(m.group(2), 16); A2N[int(m.group(2), 16)] = m.group(1)

def c_addr(n):
    if n in N2A: return N2A[n]
    m = re.search(r'_([0-9a-f]{8})$', n)
    return int(m.group(1), 16) if m else None

def extent(a):
    k = bisect.bisect_right(STARTS, a)
    return a, (STARTS[k] if k < len(STARTS) else a + 0x1000)

R4C = re.compile(r'ldi:(?:8|20|32) #(-?0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,r4$')
def r4val(x):
    m = R4C.match(x)
    return (int(m.group(1), 0) & 0xffffffff) if m else 'VAR'

def _ops(t):
    ops = t.split(None, 1)[1] if ' ' in t else ''
    return [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []

def _step(regs, t):
    """constant propagation over one instruction: ldi / mov set, any other write to a register clears it"""
    p = _ops(t)
    if not p: return
    dst = p[-1]
    if not re.fullmatch(r'r\d+', dst):
        return
    m = re.match(r'ldi:(?:8|20|32) #(-?0x[0-9a-f]+|-?\d+)', t)
    if m: regs[dst] = int(m.group(1), 0) & 0xffffffff; return
    m = re.match(r'mov (r\d+),(r\d+)$', t)
    if m:
        if m.group(1) in regs: regs[dst] = regs[m.group(1)]
        else: regs.pop(dst, None)
        return
    if t.startswith(('st', 'cmp', 'btst')): return
    regs.pop(dst, None)

def stock_calls(a):
    """[(callee va, previous callee va or 'START'/'INDIRECT', r4 constant or 'VAR')]; r4 is tracked as a
    constant through ldi / mov (callee-saved r8-r11 survive calls) along the straight-line code"""
    lo, hi = extent(a); out = []; pc = lo; prev = 'START'; regs = {}
    while pc < hi:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        tgt = None; is_call = False; delayed = t.split(None, 1)[0].endswith(':d')
        m = re.match(r'call(:d)? (0x[0-9a-f]+)', t)
        if m: tgt = int(m.group(2), 16); is_call = True
        elif re.match(r'call(:d)? @r\d+$', t):
            is_call = True
            r = t.split('@')[1]
            if r in regs: tgt = regs[r]
        if is_call:
            if delayed:
                t2, L2 = frdis.dis1(pc + L); _step(regs, t2); L += L2
            v = regs.get('r4', 'VAR')
            if tgt is not None: out.append((tgt, prev, v))
            prev = tgt if tgt is not None else 'INDIRECT'
            for r in ['r%d' % i for i in range(8)] + ['r12', 'r13']: regs.pop(r, None)
        elif re.match(r'(jmp|ret|bra)\b', t):
            if delayed:
                t2, L2 = frdis.dis1(pc + L); L += L2
            regs = {}                                  # the next instruction is reached from elsewhere
        else:
            if delayed:                                # conditional branch: its slot runs on both paths
                t2, L2 = frdis.dis1(pc + L); _step(regs, t2); L += L2
            _step(regs, t)
        pc += L
    return out

KW = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do'}
TYPES = re.compile(r'u?int\d+_t|u?char|u?short|u?int|u?long|void|bool|float|double|undefined\d?')
def first_arg(body, i):
    """body[i] is '(' of a call: its first argument text"""
    depth = 0; j = i
    while j < len(body):
        ch = body[j]
        if ch == '(': depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0: return body[i + 1:j]
        elif ch == ',' and depth == 1: return body[i + 1:j]
        j += 1
    return ''

LIT = re.compile(r'\(*\s*(?:\(\s*[\w\s\*]+\)\s*)*(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*\s*\)*')
def c_calls(body):
    """[(callee va, previous callee va or 'START'/'INDIRECT', literal or 'VAR')]"""
    out = []; prev = 'START'
    for m in re.finditer(r'(\w+)\s*\(|\.fn\)\s*\(|\)\)\s*\(', body):
        nm = m.group(1)
        if nm is None:
            prev = 'INDIRECT'; continue
        if nm in KW or TYPES.fullmatch(nm) or nm.startswith('__'): continue
        a = c_addr(nm)
        if a is None: continue
        arg = first_arg(body, m.end() - 1).strip()
        mm = LIT.fullmatch(arg)
        v = (int(mm.group(1), 0) & 0xffffffff) if mm else 'VAR'
        out.append((a, prev, v)); prev = a
    return out

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--only', nargs='*'); ap.add_argument('--callee')
    ap.add_argument('--files', nargs='*', help='check these C files instead of cpu/src')
    a = ap.parse_args()
    only = set(a.only) if a.only else None
    want = c_addr(a.callee) if a.callee else None
    checked = bad = 0
    for f in (a.files or sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')))):
        nm = os.path.basename(f)[:-2]
        if only and nm not in only: continue
        src = open(f, errors='replace').read()
        m = re.search(r'@k10d \w+ @ 0x([0-9a-f]+)', src)
        if not m: continue
        body = re.sub(r'/\*.*?\*/|//[^\n]*', '', src, flags=re.S)
        body = body[body.find('{'):] if '{' in body else body
        cc = c_calls(body)
        if not any(v != 'VAR' for _, _, v in cc): continue
        sc = stock_calls(int(m.group(1), 16)); checked += 1
        for callee in sorted({x for x, _, _ in cc} | {x for x, _, _ in sc}):
            if want is not None and callee != want: continue
            cl = [(p, v) for x, p, v in cc if x == callee]; sl = [(p, v) for x, p, v in sc if x == callee]
            if not cl or not sl: continue                    # call-set differences are the trace diff's job
            cv = collections.Counter(v for _, v in cl if v != 'VAR'); sv = collections.Counter(v for _, v in sl if v != 'VAR')
            if not cv and not sv: continue
            kind = None
            if len(cl) == len(sl) and cv != sv and (cv or sv):
                # only judge when both sides call it equally often (else unrolled/merged paths confuse it)
                if sum(cv.values()) == sum(sv.values()) or not cv or not sv: kind = 'VALUES'
                else: kind = 'VALUES?'
            elif len(cl) == len(sl) and len(set(cv)) > 1:
                keys = {p for p, _ in cl} & {p for p, _ in sl}
                if any(sorted(v for p, v in cl if p == k and v != 'VAR') != sorted(v for p, v in sl if p == k and v != 'VAR') for k in keys):
                    kind = 'PLACES'
            if kind:
                bad += 1
                vs = lambda v: v if isinstance(v, str) else hex(v)
                if kind == 'PLACES':        # which call each constant follows is the information here
                    fmt = lambda L: ', '.join('after %s: %s' % (p if isinstance(p, str) else A2N.get(p, hex(p)), vs(v)) for p, v in L)
                else:
                    fmt = lambda L: ', '.join(vs(v) for _, v in L)
                print('%-8s %-50s -> %-40s C [%s]  stock [%s]' % (kind, nm, A2N.get(callee, hex(callee)), fmt(cl), fmt(sl)))
    print('%d callers checked, %d (caller, callee) pairs differ' % (checked, bad), file=sys.stderr)

if __name__ == '__main__':
    main()
