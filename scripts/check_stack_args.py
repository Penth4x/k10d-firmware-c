#!/usr/bin/env python3
"""check_stack_args.py -- calls whose stack arguments the candidate drops, tree-wide, from machine code.

Stock passes arguments past r7 on the stack: it stores them into its outgoing-argument area
(@(r15+N), as words, or a byte/halfword into a word slot: stb @(r13=3,r15)) right before the call.
The decompile often shows that area as a local array (puVarN = auStack_X; puVarN[3] = v;) and leaves
the values out of the call, so fcc writes them into a dead local and the callee reads garbage.

For every function with C source, both images are disassembled; for each call the number of distinct
outgoing word slots stored since the previous call is counted, per call target (candidate targets
mapped back to stock addresses through the link map and the @k10d headers). A function is reported
when stock makes calls to a target with more stack-argument slots than any of the candidate's calls
to that target.

Usage: check_stack_args.py [--cand IMAGE] [--map MAP] [-v]   (defaults: cpu/out build)
"""
import argparse, glob, json, os, re, subprocess, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')

WORKER = r'''
import json, os, re, sys
PERSIST = os.environ.get('CSA_PERSIST') == '1'
sys.path.insert(0, %(here)r)
import frdis
jobs = json.load(sys.stdin); out = {}
for name, start, length in jobs:
    pc, end = start, start + length
    calls = []; slots = set(); r13 = None; tgt = None; prev = None; regs = {}
    while pc < end:
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        m = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r13$', t)
        if m: r13 = int(m.group(1), 16)
        m = re.match(r'st[bh]? r\d+,@\(r13,r15\)$', t)
        if m and r13 is not None and r13 < 0x40: slots.add(r13 // 4)
        m = re.match(r'st[bh]? r\d+,@\(r15,(\d+)\)$', t)
        if m and int(m.group(1)) < 0x40: slots.add(int(m.group(1)) // 4)
        if re.match(r'st[bh]? r\d+,@r15$', t): slots.add(0)
        m = re.match(r'ldi:32 #(0x1[0-9a-f]{7})(?: <[^>]*>)?,(r\d+)$', t)   # frdis names known targets: '#0x... <name>,r12'
        if m: regs[m.group(2)] = int(m.group(1), 16)       # per register: a ROM pointer in r7 is an argument, not the target
        if t.startswith('call'):
            m = re.match(r'call(?::d)? (0x[0-9a-f]+)', t)
            mr = re.match(r'call(?::d)? @(r\d+)', t)
            tgt = regs.get(mr.group(1)) if mr else None
            if t.startswith('call:d'):          # the delay-slot instruction runs BEFORE the call
                try:
                    d, _ = frdis.dis1(pc + max(sz, 2))
                    md = re.match(r'st[bh]? r\d+,@\(r15,(\d+)\)$', d) or re.match(r'st[bh]? r\d+,@r15$', d)
                    if md: slots.add(int(md.group(1)) // 4 if md.groups() else 0)
                except Exception: pass
            calls.append((int(m.group(1), 16) if m else tgt, len(slots)))
            if not PERSIST: slots = set()
        if t in ('ret', 'ret:d') and prev not in ('call', ): pass
        prev = t.split()[0]
        pc += max(sz, 2)
    out[name] = calls
json.dump(out, sys.stdout)
'''

CALLEE = r'''
import json, re, sys
sys.path.insert(0, %(here)r)
import frdis
out = {}
for a in json.load(sys.stdin):
    # stack parameters start above the callee's frame: r14 points at the saved r14 (enter), above it
    # whatever the callee pushed before enter, then the caller's outgoing-argument words
    pc, r13, pushed, entered, need = a, None, 0, False, 0
    for _ in range(0x400):
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        if not entered:
            if re.match(r'st (r\d+|sr1|rp),@-r15$', t): pushed += 4
            m = re.match(r'stm[01] \((0x[0-9a-f]+)\)$', t)
            if m: pushed += 4 * bin(int(m.group(1), 16)).count('1')
            if t.startswith('enter'): entered = True
        else:
            base = 4 + pushed
            m = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r13$', t)
            if m: r13 = int(m.group(1), 16)
            m = re.match(r'ld(ub|uh)? @\(r14,(\d+)\),', t)
            off = int(m.group(2)) if m else (r13 if re.match(r'ld(ub|uh)? @\(r13,r14\),', t) and r13 is not None and r13 < 0x80 else None)
            if off is not None and off >= base: need = max(need, (off - base) // 4 + 1)
        if t in ('ret', 'reti', 'ret:d'): break
        pc += max(sz, 2)
    out[str(a)] = need
json.dump(out, sys.stdout)
'''

def callee_reads_stack_params(targets):
    env = dict(os.environ, K10D_BIN=STOCK)
    r = subprocess.run([sys.executable, '-c', CALLEE % {'here': HERE}], input=json.dumps(targets), capture_output=True,
                       text=True, env=env)
    if r.returncode: sys.exit(r.stderr[-2000:])
    return {int(k): v for k, v in json.loads(r.stdout).items()}

def disasm(image, jobs, persist=False):
    # persist: an outgoing-argument slot keeps its value until overwritten -- fcc may store an argument
    # once before a branch that leads to two calls, which a linear scan would charge to the first call
    env = dict(os.environ, K10D_BIN=image, CSA_PERSIST='1' if persist else '0')
    r = subprocess.run([sys.executable, '-c', WORKER % {'here': HERE}], input=json.dumps(jobs), capture_output=True,
                       text=True, env=env)
    if r.returncode: sys.exit(r.stderr[-2000:])
    return json.loads(r.stdout)

def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument('--cand', default=os.path.join(ROOT, 'cpu', 'out', 'candidate_FWDC162B.BIN'))
    ap.add_argument('--map', default=os.path.join(ROOT, 'cpu', 'out', 'firmware.map'))
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    # stock address of every C function (its @k10d header)
    stock_at = {}
    for f in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]{8})', open(f, errors='replace').readline())
        if m: stock_at[m.group(1)] = (int(m.group(2), 16), os.path.relpath(f, ROOT))
    # candidate addresses from the link map
    cand_at = {}
    for line in open(a.map, errors='replace'):
        m = re.match(r'\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)$', line.rstrip())
        if m: cand_at[m.group(2)] = int(m.group(1), 16)
    names = sorted(n for n in stock_at if n in cand_at)
    # extent: up to the next known function start (bounded), on each side
    def extents(addrs):
        srt = sorted(set(addrs.values())); nxt = {x: y for x, y in zip(srt, srt[1:])}
        return {n: min(nxt.get(v, v + 0x800) - v, 0x2000) for n, v in addrs.items()}
    s_addr = {n: stock_at[n][0] for n in names}; c_addr = {n: cand_at[n] for n in names}
    s_len = extents({n: v[0] for n, v in stock_at.items()}); c_len = extents(cand_at)
    S = disasm(STOCK, [(n, s_addr[n], s_len[n]) for n in names])
    C = disasm(a.cand, [(n, c_addr[n], c_len[n]) for n in names], persist=True)
    back = {v: stock_at[n][0] for n, v in cand_at.items() if n in stock_at}   # candidate target -> stock address
    # a callee takes stack parameters only if it reads above its frame pointer (ld @(r14,+N)); without
    # this, stores to the locals of a frame-pointer-less caller (also at r15+N) look like arguments
    targets = sorted({t for n in names for t, k in S.get(n, []) if k and t is not None})
    takes = callee_reads_stack_params(targets)
    found = []
    for n in names:
        need = {}
        for t, k in S.get(n, []):
            if k and t is not None and takes.get(t): need[t] = max(need.get(t, 0), min(k, takes[t]))
        if not need: continue
        have = {}
        for t, k in C.get(n, []):
            if t is None: continue          # an indirect call whose target the scan did not see loaded
            t2 = back.get(t, t); have[t2] = max(have.get(t2, 0), k)
        short = {t: (k, have.get(t, 0)) for t, k in need.items() if have.get(t, 0) < k and t in have}
        if short: found.append((n, short))
    print('%d of %d functions call a target with fewer stack arguments than stock' % (len(found), len(names)))
    sname = {v[0]: n for n, v in stock_at.items()}
    for n, short in found:
        print('  %-56s %s' % (stock_at[n][1], '; '.join('%s: stock %d slot(s), candidate %d' % (sname.get(t, hex(t)), k, h)
                                                     for t, (k, h) in sorted(short.items()))))
    # INDIRECT calls (call @rN through a vtable or function pointer): no static target, so they are
    # compared per calling function -- the most stack-argument slots stock stores before any indirect call
    # against the candidate's. dispatch_state_to_virtual_slot (d-12-13) passed 4 of the 5 arguments of its
    # slot-32 handler: stock stores the 5th with stb @(3,r15) before each call; the handler read a stale
    # stack byte and the camera concluded the card was full. Callee parameter counts are unknown here, so
    # verify each against the stock disassembly before changing the C.
    ind = []
    for n in names:
        s_k = max([k for t, k in S.get(n, []) if t is None] or [0])
        c_k = max([k for t, k in C.get(n, []) if t is None] or [0])
        if s_k > c_k: ind.append((n, s_k, c_k))
    print('%d function(s) whose indirect calls pass fewer stack arguments than stock (verify each)' % len(ind))
    for n, s_k, c_k in ind:
        print('  %-56s indirect: stock %d slot(s), candidate %d' % (stock_at[n][1], s_k, c_k))
    return 1 if (found or ind) else 0

if __name__ == '__main__':
    sys.exit(main())
