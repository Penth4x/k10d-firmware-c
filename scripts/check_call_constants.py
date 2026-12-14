#!/usr/bin/env python3
"""check_call_constants.py -- constant arguments at calls of one function: C vs stock, per caller.

The decompile sometimes takes a call's constant argument from the wrong delay slot (each constant
shifted to the next call, or swapped between branches): dispatch_event_queue_items slept 0x28 ticks
instead of field_0x298 = 1, toggle_state_machine had 4,5,5 / 1,3 for stock's 1,3,4 / 5,5. Neither
shows as a call-sequence difference; both change timing.

For each C caller of CALLEE, the multiset of literal first arguments in the C is compared with the
multiset of r4 constants at the stock call sites in that caller's real extent (from its entry to the
next catalogued function -- catalog ends stop short). Stock r4 = 'ldi #N,r4' in the call's delay slot
or the last write of r4 before the call in the same block; a non-constant r4 there is 'VAR'.

  check_call_constants.py [CALLEE_NAME CALLEE_VA]   (default: the kernel delay 0x10459fea)
"""
import bisect, collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import frdis
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
ROOT = os.path.dirname(HERE)
name = sys.argv[1] if len(sys.argv) > 2 else 'check_kernel_call_success_10459fea'
va = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0x10459fea

starts = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, 'data', FUNCS_TSV)) if not l.startswith('#')})
def extent(a):
    k = bisect.bisect_right(starts, a)
    return a, (starts[k] if k < len(starts) else a + 0x1000)

def _r4_const(x):
    m = re.match(r'ldi:(?:8|20|32) #(-?0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,r4$', x)
    return (int(m.group(1), 0) & 0xffffffff) if m else 'VAR'

def stock_consts(a):
    """[(previous callee, r4 constant or 'VAR')] for each call of va in the function at a"""
    lo, hi = extent(a); out = []; pc = lo; win = []; prev = 'START'
    while pc < hi:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        win.append((pc, t)); win = win[-10:]
        if re.match(r'call(:d)? @r\d+', t):
            tgt = None
            if t.endswith('@r12'):
                tgt = next((int(m.group(1), 16) for _, x in reversed(win[:-1])
                            for m in [re.match(r'ldi:32 #0x([0-9a-f]+)(?: <[^>]*>)?,r12', x)] if m), None)
            if tgt == va:
                v = None
                if t.startswith('call:d'):
                    t2, _ = frdis.dis1(pc + L)
                    if re.search(r',r4$', t2): v = _r4_const(t2)
                if v is None:
                    v = 'VAR'
                    for _, x in reversed(win[:-1]):
                        if re.search(r',r4$', x) and not x.startswith(('st', 'cmp', 'btst')): v = _r4_const(x); break
                        if re.match(r'(call|jmp|ret|b[a-z]+)', x): break
                out.append((prev, v))
            nm = ('0x%x' % tgt) if tgt is not None else 'INDIRECT'
            prev = nm if tgt != va else prev
        pc += L
    return out

_NAMES = None
def frdis_name(a):
    global _NAMES
    if _NAMES is None:
        _NAMES = {}
        for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
            if l.startswith('#'): continue
            f = l.split(); _NAMES[int(f[1], 16)] = f[3]
        for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
            m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', open(f, errors='replace').read(2000))
            if m: _NAMES.setdefault(int(m.group(2), 16), m.group(1))
    return _NAMES.get(a, '0x%x' % a)

_C2A = None
def c_addr(n):
    """a C callee name -> its stock address (@k10d header, else a _XXXXXXXX suffix, else the catalog)"""
    global _C2A
    if _C2A is None:
        _C2A = {}
        for l in open(os.path.join(HERE, 'data', FUNCS_TSV)):
            if l.startswith('#'): continue
            f = l.split(); _C2A.setdefault(f[3], int(f[1], 16))
        for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')) + glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm')):
            m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', open(f, errors='replace').read(2000))
            if m: _C2A[m.group(1)] = int(m.group(2), 16)
    if n in ('START', 'INDIRECT'): return n
    a = _C2A.get(n)
    if a is None:
        m = re.search(r'_([0-9a-f]{8})$', n)
        a = int(m.group(1), 16) if m else None
    return ('0x%x' % a) if a is not None else n

KW = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'do'}
def c_consts(body):
    """[(previous callee, constant or 'VAR')] for each call of `name` in the C body"""
    out = []
    calls = [(m.start(), m.group(1)) for m in re.finditer(r'(\w+)\s*\(', body) if m.group(1) not in KW]
    ind = [m.start() for m in re.finditer(r'\.fn\)\s*\(|\)\)\s*\(', body)]
    for m in re.finditer(re.escape(name) + r'\(([^;]*?)\)\s*;', body):
        a = m.group(1).strip()
        mm = re.fullmatch(r'\(?(?:\w+\s*\)\s*)?(0x[0-9a-fA-F]+|\d+)', a)
        v = (int(mm.group(1), 0) & 0xffffffff) if mm else 'VAR'
        before = [(pos, n) for pos, n in calls if pos < m.start() and n != name and not re.fullmatch(r'u?int\d+_t|char|short|int|uint|void|bool', n)]
        bi = [pos for pos in ind if pos < m.start()]
        p = before[-1] if before else (0, 'START')
        prev = 'INDIRECT' if bi and bi[-1] > p[0] else c_addr(p[1])
        out.append((prev, v))
    return out

bad = 0; checked = 0
only = set(sys.argv[3:]) if len(sys.argv) > 3 else None
for f in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
    src = open(f, errors='replace').read()
    if name + '(' not in src or os.path.basename(f) == name + '.c': continue
    if only and os.path.basename(f)[:-2] not in only: continue
    m = re.search(r'@k10d \w+ @ 0x([0-9a-f]+)', src)
    if not m: continue
    body = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    cc = c_consts(body)
    if not cc: continue
    sc = stock_consts(int(m.group(1), 16)); checked += 1
    fmt = lambda L: ', '.join('%s:%s' % (p, v if isinstance(v, str) else hex(v)) for p, v in sorted(L, key=str))
    # compare the constants only where both sides have one: a VAR on either side is not judged
    ck = collections.Counter((p, v) for p, v in cc if v != 'VAR'); sk = collections.Counter((p, v) for p, v in sc if v != 'VAR')
    cv = collections.Counter(v for p, v in cc if v != 'VAR'); sv = collections.Counter(v for p, v in sc if v != 'VAR')
    if cv != sv:
        bad += 1; print('VALUES  %-55s C {%s}  stock {%s}' % (os.path.relpath(f, ROOT), fmt(cc), fmt(sc)))
    elif len({v for _, v in cc if v != 'VAR'}) > 1 and any(sorted(v for q, v in cc if q == k and v != 'VAR') != sorted(v for q, v in sc if q == k and v != 'VAR')
             for k in {q for q, _ in cc} & {q for q, _ in sc}):
        bad += 1; print('PLACES  %-55s C {%s}  stock {%s}' % (os.path.relpath(f, ROOT), fmt(cc), fmt(sc)))
print('%d callers checked, %d differ (VALUES: a constant stock does not use; PLACES: same constants, attached '
      'to different calls)' % (checked, bad), file=sys.stderr)
