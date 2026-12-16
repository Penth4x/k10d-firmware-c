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

def _parse_imm(s):
    return int(s, 16) if s.startswith(('0x', '-0x')) else int(s, 10)

def _check_store(t, r13, sp_off, slots):
    m = re.match(r'st[bh]? r\d+,@\(r13,(r\d+)\)$', t)
    if m and r13 is not None:
        base = 0 if m.group(1) == 'r15' else sp_off.get(m.group(1))
        if base is not None and 0 <= base + r13 < 0x40:
            slots.add((base + r13) // 4)
    m = re.match(r'st[bh]? r\d+,@\(r15,(\d+)\)$', t)
    if m and int(m.group(1)) < 0x40:
        slots.add(int(m.group(1)) // 4)
    m = re.match(r'st[bh]? r\d+,@(r\d+)$', t)
    if m:
        base = 0 if m.group(1) == 'r15' else sp_off.get(m.group(1))
        if base is not None and 0 <= base < 0x40:
            slots.add(base // 4)

jobs = json.load(sys.stdin); out = {}
for name, start, length in jobs:
    pc, end = start, start + length
    calls = []; slots = set(); r13 = None; tgt = None; prev = None
    regs = {}       # rN -> direct ROM target address (invalidated on overwrite)
    sp_off = {}     # rN -> offset from r15 (for GCC mov r15,rY; addn K,rY; st rX,@rY)
    consts = {}     # rN -> known small constant
    alias = {}      # rN -> rM copied via mov rM,rN
    last_cmp = None # (imm, rX) from cmp #imm,rX
    while pc < end:
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        # Track outgoing stack-argument stores (direct @r15 / @(r15,K) / @(r13,r15) and sp-derived base regs)
        _check_store(t, r13, sp_off, slots)

        # Track fallthrough equality from cmp #K,rX; bne (e.g. mov r5,r13; cmp #8,r5; bne ... -> r13==8)
        mc = re.match(r'cmp #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$', t)
        if mc:
            last_cmp = (_parse_imm(mc.group(1)), mc.group(2))
        elif t.startswith('bne') and last_cmp is not None:
            k_val, r_cmp = last_cmp
            consts[r_cmp] = k_val
            for rk, rv in list(alias.items()):
                if rv == r_cmp:
                    consts[rk] = k_val
                    if rk == 'r13':
                        r13 = k_val
            last_cmp = None
        elif not t.startswith(('st', 'mov')):
            last_cmp = None

        # Update register state (invalidate overwritten destinations so indirect loads do not inherit stale ldi:32)
        op = t.split()[0]
        if op == 'addsp':
            sp_off.clear()
        elif op in ('ldi:8', 'ldi:20', 'ldi:32'):
            m = re.match(r'ldi:\d+ #(0x[0-9a-f]+)(?: <[^>]*>)?,(r\d+)$', t)
            if m:
                val, dst = int(m.group(1), 16), m.group(2)
                sp_off.pop(dst, None); alias.pop(dst, None)
                for rk in [k for k, v in alias.items() if v == dst]: alias.pop(rk, None)
                consts[dst] = val
                if dst == 'r13': r13 = val
                if op == 'ldi:32' and 0x10000000 <= val < 0x20000000:
                    regs[dst] = val
                else:
                    regs.pop(dst, None)
        elif op == 'mov':
            m = re.match(r'mov (r\d+),(r\d+)$', t)
            if m:
                src, dst = m.group(1), m.group(2)
                for rk in [k for k, v in alias.items() if v == dst]: alias.pop(rk, None)
                if src in regs: regs[dst] = regs[src]
                else: regs.pop(dst, None)
                if src == 'r15': sp_off[dst] = 0
                elif src in sp_off: sp_off[dst] = sp_off[src]
                else: sp_off.pop(dst, None)
                if src in consts:
                    consts[dst] = consts[src]
                    alias.pop(dst, None)
                    if dst == 'r13': r13 = consts[dst]
                else:
                    consts.pop(dst, None)
                    alias[dst] = src
                    if dst == 'r13': r13 = None
        elif op in ('addn', 'addn2', 'add', 'add2'):
            m = re.match(r'addn?2? #(-?(?:0x[0-9a-f]+|\d+)),(r\d+)$', t)
            if m:
                imm, dst = _parse_imm(m.group(1)), m.group(2)
                regs.pop(dst, None); alias.pop(dst, None)
                for rk in [k for k, v in alias.items() if v == dst]: alias.pop(rk, None)
                if dst in sp_off: sp_off[dst] += imm
                if dst in consts:
                    consts[dst] += imm
                    if dst == 'r13': r13 = consts[dst]
                elif dst == 'r13':
                    r13 = None
            else:
                md = re.search(r',(r\d+)$', t)
                if md:
                    dst = md.group(1)
                    regs.pop(dst, None); sp_off.pop(dst, None); consts.pop(dst, None); alias.pop(dst, None)
                    for rk in [k for k, v in alias.items() if v == dst]: alias.pop(rk, None)
                    if dst == 'r13': r13 = None
        elif not op.startswith(('st', 'cmp', 'btst', 'call', 'b', 'jmp', 'ret', 'nop')):
            md = re.search(r',(r\d+)$', t)
            if md:
                dst = md.group(1)
                regs.pop(dst, None); sp_off.pop(dst, None); consts.pop(dst, None); alias.pop(dst, None)
                for rk in [k for k, v in alias.items() if v == dst]: alias.pop(rk, None)
                if dst == 'r13': r13 = None

        if t.startswith('call'):
            m = re.match(r'call(?::d)? (0x[0-9a-f]+)', t)
            mr = re.match(r'call(?::d)? @(r\d+)', t)
            tgt = regs.get(mr.group(1)) if mr else None
            if t.startswith('call:d'):          # the delay-slot instruction runs BEFORE the call
                try:
                    d, _ = frdis.dis1(pc + max(sz, 2))
                    _check_store(d, r13, sp_off, slots)
                except Exception: pass
            calls.append((int(m.group(1), 16) if m else tgt, len(slots)))
            if not PERSIST: slots = set()
            # Caller-saved regs (r0..r7, r12, r13) are clobbered by the call
            for clob in ('r0','r1','r2','r3','r4','r5','r6','r7','r12','r13'):
                regs.pop(clob, None); sp_off.pop(clob, None); consts.pop(clob, None); alias.pop(clob, None)
            r13 = None
        if t in ('ret', 'ret:d') and prev not in ('call', ): pass
        prev = op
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
    pc, r13, pushed, entered, need, seen_ret = a, None, 0, False, 0, False
    for _ in range(0x400):
        try: t, sz = frdis.dis1(pc)
        except Exception: break
        if not entered:
            if re.match(r'st (r\d+|sr1|rp),@-r15$', t): pushed += 4
            m = re.match(r'stm[01] \((0x[0-9a-f]+)\)$', t)
            if m: pushed += 4 * bin(int(m.group(1), 16)).count('1')
            if t.startswith('enter'): entered = True
            elif t in ('ret', 'reti', 'ret:d'): break
        else:
            if seen_ret and (t.startswith(('st sr1,@-r15', 'enter ')) or re.match(r'stm[01] ', t)):
                break
            base = 4 + pushed
            m = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r13$', t)
            if m: r13 = int(m.group(1), 16)
            elif re.search(r',r13$', t): r13 = None
            m = re.match(r'ld(ub|uh)? @\(r14,(\d+)\),', t)
            off = int(m.group(2)) if m else (r13 if re.match(r'ld(ub|uh)? @\(r13,r14\),', t) and r13 is not None and r13 < 0x80 else None)
            if off is not None and off >= base: need = max(need, (off - base) // 4 + 1)
            if t in ('ret', 'reti', 'ret:d'): seen_ret = True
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
    ap.add_argument('--cand', default=os.path.join(ROOT, TREE, 'out', 'candidate_FWDC162B.BIN'))
    ap.add_argument('--map', default=os.path.join(ROOT, TREE, 'out', 'firmware.map'))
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
