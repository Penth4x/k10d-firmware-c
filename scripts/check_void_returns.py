#!/usr/bin/env python3
"""check_void_returns.py -- functions the C declares void whose return value stock's callers USE.

A value-returning function declared void compiles cleanly; its C callers then test whatever is left in
r4 (the decompile's extraout_r4) -- cpucom_spi_transaction, d343: the user update failed after NOW
LOADING. From stock's code alone:
  - at every call site of F in stock, r4 is READ after the call before anything writes it (including
    being passed on unchanged as the next call's first argument);
  - F's own body writes r4 before a ret (or ends in a tail call, whose value it returns).
Reported: void-declared functions with stock call sites that use r4, with those sites and the C
callers that reference extraout_r4.

Usage: check_void_returns.py [--funcs cpu/include/funcs.h] [-v]
"""
import argparse, collections, glob, json, os, re, subprocess, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')

WORKER = r'''
import json, re, sys
sys.path.insert(0, %(here)r)
import frdis
W_ONLY = ('ldi', 'mov', 'ld', 'ldub', 'lduh', 'extsb', 'extub', 'extsh', 'extuh')
def regs_of(t):
    return re.findall(r'\br(\d+)\b', t)
def r4_effect(t):
    """'read' / 'write' / None for instruction text t"""
    op = t.split()[0]; ops = t[len(op):].strip()
    if 'r4' not in re.findall(r'\br\d+\b', ops): return None
    parts = [p.strip() for p in re.split(r',(?![^(]*\))', ops)]
    base = op.split(':')[0]
    if parts and parts[-1] == 'r4' and base in W_ONLY and not any('r4' in p for p in parts[:-1]):
        return 'write' if base not in ('extsb', 'extub', 'extsh', 'extuh') else 'read'
    return 'read'
jobs = json.load(sys.stdin); out = {'calls': [], 'sets': {}}
for name, start, length in jobs['callers']:
    pc, end, regs = start, start + length, {}
    while pc < end:
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        m = re.match(r'ldi:32 #(0x1[0-9a-f]{7})(?: <[^>]*>)?,(r\d+)$', t)
        if m: regs[m.group(2)] = int(m.group(1), 16)
        if t.startswith('call'):
            m = re.match(r'call(?::d)? (0x[0-9a-f]+)', t); mr = re.match(r'call(?::d)? @(r\d+)', t)
            tgt = int(m.group(1), 16) if m else regs.get(mr.group(1)) if mr else None
            q = pc + max(sz, 2) + (2 if t.startswith('call:d') else 0)   # skip the delay slot
            use = None
            for _ in range(12):
                try: u, usz = frdis.dis1(q)
                except Exception: break
                if u.startswith(('call', 'jmp', 'ret', 'bra', 'reti', 'int')):
                    use = 'arg' if u.startswith('call') else ('ret' if u.startswith('ret') else None)
                    if u.startswith(('call:d', 'jmp:d', 'ret:d', 'bra:d')):   # its delay slot runs first
                        try:
                            d, _ = frdis.dis1(q + max(usz, 2)); e = r4_effect(d)
                            if e == 'write': use = None
                            elif e == 'read': use = 'read'
                        except Exception: pass
                    break
                e = r4_effect(u)
                if e == 'read': use = 'read'; break
                if e == 'write': break
                if re.match(r'b[a-z]+(:d)? ', u): break                     # conditional branch: stop
                q += max(usz, 2)
            if tgt is not None: out['calls'].append([name, pc, tgt, use])
        pc += max(sz, 2)
for a in jobs['callees']:
    pc, sets = a, False
    for _ in range(0x600):
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        if r4_effect(t) == 'write': sets = True
        if t.startswith(('ret', 'reti')): break
        if t.startswith(('jmp', 'call')) and not t.startswith('call'): pass
        pc += max(sz, 2)
    out['sets'][str(a)] = sets
json.dump(out, sys.stdout)
'''

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--funcs', default=os.path.join(ROOT, TREE, 'include', 'funcs.h'))
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    voids = {m.group(1) for m in re.finditer(r'^\s*void\s+(\w+)\s*\(', open(a.funcs, errors='replace').read(), re.M)}
    at, path = {}, {}
    for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]{8})', open(f, errors='replace').readline())
        if m: at[m.group(1)] = int(m.group(2), 16); path[m.group(1)] = os.path.relpath(f, ROOT)
    srt = sorted(set(at.values())); nxt = {x: y for x, y in zip(srt, srt[1:])}
    callers = [(n, v, min(nxt.get(v, v + 0x800) - v, 0x2000)) for n, v in at.items()]
    void_addrs = {at[n]: n for n in voids if n in at}
    env = dict(os.environ, K10D_BIN=STOCK)
    r = subprocess.run([sys.executable, '-c', WORKER % {'here': HERE}],
                       input=json.dumps({'callers': callers, 'callees': sorted(void_addrs)}),
                       capture_output=True, text=True, env=env)
    if r.returncode: sys.exit(r.stderr[-3000:])
    res = json.loads(r.stdout)
    used = collections.defaultdict(list); total = collections.Counter()
    for caller, pc, tgt, use in res['calls']:
        if tgt in void_addrs:
            total[tgt] += 1
            if use: used[tgt].append((caller, pc, use))
    found = [(void_addrs[t], sites) for t, sites in used.items() if res['sets'].get(str(t))]
    found.sort(key=lambda x: -len(x[1]))
    print('%d of %d void-declared functions return a value stock callers use' % (len(found), len(void_addrs)))
    for n, sites in found:
        ext = [c for c in sorted({s[0] for s in sites}) if c in path and 'extraout_r4' in open(os.path.join(ROOT, path[c]), errors='replace').read()]
        print('  %-50s %2d of %2d stock call sites use r4%s' % (n, len(sites), total[at[n]],
              ('; C callers with extraout_r4: ' + ', '.join(ext[:4]) + (' ...' if len(ext) > 4 else '')) if ext else ''))
        if a.v:
            for c, pc, use in sites[:6]: print('      %s @ 0x%08x (%s)' % (c, pc, use))
    # the harmful ones: a C caller reads extraout_r4 right after calling such a function
    fset = {n for n, _ in found}
    harmful = []
    for f in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        src = open(f, errors='replace').read()
        if 'extraout_r4' not in src: continue
        body = src[src.find('{'):]
        stmts = re.split(r';', body)
        for i, st in enumerate(stmts):
            # skip the declaration ("uint extraout_r4"), not a read that ends a statement ("x = extraout_r4")
            if 'extraout_r4' not in st or re.match(r'\s*(?:unsigned\s+)?\w+\s*\**\s*extraout_r4\s*$', st): continue
            prev = next((stmts[j] for j in range(i - 1, max(-1, i - 6), -1) if re.search(r'\b\w+\s*\(', stmts[j])), '')
            called = [c for c in re.findall(r'\b(\w+)\s*\(', prev) if c in fset]
            if called: harmful.append((os.path.relpath(f, ROOT), called[-1]))
    harmful = sorted(set(harmful))
    print('\n%d C caller site(s) read extraout_r4 right after calling one of them (the harmful ones):' % len(harmful))
    for f, c in harmful: print('  %-70s after %s' % (f, c))
    return 1 if harmful else 0

if __name__ == '__main__':
    sys.exit(main())
