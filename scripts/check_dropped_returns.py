#!/usr/bin/env python3
"""check_dropped_returns.py -- functions the C declares `void` whose stock callers USE the value in r4 after
the call: the decompiler dropped a return value.

Run 26: dispatch_object_event_and_notify is `void` in C but also a vtable method; stock leaves the last child
call's result in r4 and a virtual caller reads it, so the candidate's caller worked on garbage and crashed
after MENU (a NULL vtable call). Ghidra shows the caller side of the same bug as `extraout_r4` (it saw r4 read
after a call to a function it believed void).

Observed, not guessed: every call in a STOCK trace gives (callee, return address). For each call to a function
whose C prototype is void, the caller's stock code is followed from the return address until r4 is
  read                  -> USED (the caller consumes the callee's r4),
  written first         -> unused,
  passed to a call      -> USED when that callee reads r4 (stock arity), else unused,
  returned (ret)        -> PASS (the caller hands r4 on to ITS caller).
Branches are followed on both sides (delay slots executed first).

  check_dropped_returns.py STOCK_TRACE [ARITY_FILE]     report: callee, call sites USED / seen, callers
"""
import os, re, sys
from collections import defaultdict
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis, etr
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

REG = 'r4'
WRITE_ONLY = ('ldi', 'ld', 'lduh', 'ldub', 'mov')
COND = re.compile(r'(beq|bne|bc|bnc|bn|bp|bv|bnv|blt|bge|ble|bgt|bls|bhi)(:d)?\b')


def void_functions():
    """C function names whose prototype in cpu/include/funcs.h returns void"""
    out = set()
    for line in open(os.path.join(ROOT, TREE, 'include', 'funcs.h'), encoding='latin-1'):
        m = re.match(r'\s*void\s+(\w+)\s*\(', line)
        if m: out.add(m.group(1))
    return out


def r4_effect(t):
    """'read' / 'write' / None: what instruction text t does to r4"""
    parts = t.split(None, 1)
    if len(parts) < 2: return None
    op, ops = parts[0].split(':')[0], parts[1]
    if op in ('ldm0', 'ldm1'):
        return None                       # r4 never comes from ldm in practice; callee-saved r8+ do
    if not re.search(r'\br4\b', ops): return None
    if op in ('stm0', 'stm1'): return 'read'
    tail_dst = re.search(r',\s*r4$', ops) is not None
    in_addr = re.search(r'@[^,]*\br4\b', ops) is not None
    others = re.sub(r',\s*r4$', '', ops)
    if op in WRITE_ONLY and tail_dst and not in_addr and not re.search(r'\br4\b', others):
        return 'write'
    return 'read'


def use_after(ret_addr, arity, budget=48):
    """'USED' / 'unused' / 'PASS': how the stock code at ret_addr treats r4 (the callee's return)"""
    seen = set()
    def walk(pc, n, l12=None):
        res = 'unused'
        while n > 0:
            if pc in seen: return res
            seen.add(pc)
            t, L = frdis.dis1(pc); n -= 1
            mn = t.split()[0]
            m12 = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
            if m12: l12 = int(m12.group(1), 16)
            elif re.search(r',\s*r12$', t): l12 = None
            if mn.startswith('ret'): return 'PASS'
            if mn.startswith(('call', 'jmp', 'bra')) or COND.match(t):
                delayed = ':d' in mn
                if delayed:
                    dt, dL = frdis.dis1(pc + L)
                    e = r4_effect(dt)
                    if e == 'read': return 'USED'
                    if e == 'write': return 'unused'
                if mn.startswith('call'):
                    tg = re.search(r'0x([0-9a-f]{8})', t)
                    callee = int(tg.group(1), 16) if tg else (l12 if '@r12' in t else None)
                    a = arity.get(callee) if callee is not None else None
                    return 'USED' if a is None or a & 1 else 'unused'    # unknown callee: assume it reads r4
                tg = re.search(r'0x([0-9a-f]{8})', t)
                nxt = pc + L + (frdis.dis1(pc + L)[1] if delayed else 0)
                if mn.startswith('jmp') and not tg: return 'USED'          # computed jump: cannot follow, be safe
                if mn.startswith(('bra', 'jmp')):
                    pc = int(tg.group(1), 16); continue
                a_ = walk(int(tg.group(1), 16), n, l12)
                b_ = walk(nxt, n, l12)
                for v in ('USED', 'PASS'):
                    if v in (a_, b_): return v
                return 'unused'
            e = r4_effect(t)
            if e == 'read': return 'USED'
            if e == 'write': return 'unused'
            pc += L
        return res
    return walk(ret_addr, budget)


NO_DST = ('cmp', 'btst0l', 'btst0h', 'btst1l', 'btst1h', 'mul', 'mulu', 'mulh', 'muluh', 'div0s', 'div0u', 'div1',
          'st', 'sth', 'stb', 'stm0', 'stm1')

def writes_r4(t):
    """the instruction leaves a new value in r4 (r4 is its destination operand)"""
    parts = t.split(None, 1)
    if len(parts) < 2: return False
    op = parts[0].split(':')[0]
    if op in NO_DST: return False
    return re.search(r',\s*r4$', parts[1]) is not None or (op.startswith('ext') and parts[1].strip() == 'r4')

def stock_r4_sources(va, limit=4000):
    """{ret pc: set of what r4 holds when stock's function at va returns there}: 'param_1' (untouched), the
    instruction that last wrote r4 ('ldi:8 #0x1,r4', 'ld @(r13,r8),r4', ...), or 'return of <callee>'.
    Every path from the entry is walked (both sides of each branch; delay slots run first)."""
    def name(a):
        return frdis.nm(a) or '0x%08x' % a
    res = defaultdict(set); seen = set()
    todo = [(va, 'param_1', None)]
    r12 = {}
    steps = 0
    while todo and steps < limit:
        pc, st, l12 = todo.pop(); steps += 1
        while steps < limit:
            if (pc, st) in seen: break
            seen.add((pc, st)); steps += 1
            t, L = frdis.dis1(pc); mn = t.split()[0]
            m12 = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
            if m12: l12 = int(m12.group(1), 16)
            elif re.search(r',\s*r12$', t) and t.split()[0].split(':')[0] not in NO_DST: l12 = None   # r12 reloaded (vtable slot)
            delayed = ':d' in mn
            if mn.startswith('ret') and not mn.startswith('reti'):
                if delayed:
                    dt, _ = frdis.dis1(pc + L)
                    if writes_r4(dt): st = dt
                res[pc].add(st); break
            if mn.startswith(('call', 'jmp', 'bra')) or COND.match(t):
                tg = re.search(r'0x([0-9a-f]{8})', t)
                if delayed:
                    dt, dL = frdis.dis1(pc + L)
                    if writes_r4(dt): st = dt
                nxt = pc + L + (frdis.dis1(pc + L)[1] if delayed else 0)
                if mn.startswith('call'):
                    callee = int(tg.group(1), 16) if tg else (l12 if '@r12' in t else None)
                    st = 'return of %s' % (name(callee) if callee else 'an indirect call (%s)' % t)
                    pc = nxt; continue
                if mn.startswith('jmp') and not tg:
                    if '@r12' in t and l12:                    # tail call via jmp @r12
                        res[pc].add('tail call to %s' % name(l12)); break
                    res[pc].add('computed jump (%s)' % t); break
                if mn.startswith(('bra', 'jmp')):
                    pc = int(tg.group(1), 16); continue
                todo.append((int(tg.group(1), 16), st, l12))
                pc = nxt; continue
            if writes_r4(t): st = t
            pc += L
    return res


def load_arity(path):
    """stock arity file: '<va hex> <nargs> <mask hex> <calls>' -> {va: mask}"""
    out = {}
    if path and os.path.exists(path):
        for line in open(path):
            p = line.split()
            if len(p) >= 3:
                try: out[int(p[0], 16)] = int(p[2], 16)
                except ValueError: pass
    return out


def scan(trace, arity_path=None):
    """{callee name: {'sites': {ret_addr: verdict}, 'callers': {name}, 'calls': n}} for void callees"""
    M = etr.Maps(); voids = void_functions(); arity = load_arity(arity_path)
    va_void = {va for va, nm in M.name.items() if nm in voids}
    sites = defaultdict(set); calls = defaultdict(int)
    for r in etr.decode(trace):
        if r[2] == 0x20 and r[3] in va_void:
            sites[r[3]].add(r[4]); calls[r[3]] += 1
    out = {}
    for va, rets in sites.items():
        v = {ra: use_after(ra, arity) for ra in rets}
        callers = set()
        for ra in rets:
            f, _ = M.fn(ra - 2, False)
            callers.add(M.name.get(f, hex(ra)))
        out[M.name[va]] = dict(va=va, sites=v, callers=callers, calls=calls[va])
    return out


def returned_r4(trace, watch, cand, M):
    """{(callee name, context): [r4 at each return]} for callees in `watch` (names), in call order"""
    names = {}
    out = defaultdict(list); stack = defaultdict(list)
    for r in etr.decode(trace):
        if r[2] == 0x20:
            if cand and r[3] in M.traps:
                stack[r[1]].append(None); continue
            f = names.get(r[3])
            if f is None:
                va, _ = M.fn(r[3], cand); f = names[r[3]] = M.name.get(va, '')
            stack[r[1]].append(f if f in watch else None)
        elif r[2] == 0x21:
            st = stack[r[1]]
            if st:
                f = st.pop()
                if f: out[(f, r[1])].append(r[4])
    return out


def ram(v): return 0x80000000 <= v < 0x90000000 or 0x6a000000 <= v < 0x6a100000


def compare_returns(stock_trace, cand_trace, watch, cand_map=None):
    """{name: (same, heap?, DIFFERENT, example)}: what each watched void function leaves in r4, stock vs
    candidate, call by call within each context. 'heap?' = both RAM pointers (allocation may differ)."""
    M = etr.Maps()
    if cand_map:
        old = etr.MAPF; etr.MAPF = cand_map; MC = etr.Maps(); etr.MAPF = old
    else:
        MC = M
    S = returned_r4(stock_trace, watch, False, M)
    C = returned_r4(cand_trace, watch, True, MC)
    res = {}
    for (f, ctx), sv in S.items():
        cv = C.get((f, ctx), [])
        same = heap = diff = 0; ex = None
        for a, b in zip(sv, cv):
            if a == b: same += 1
            elif etr.ROM_LO <= a < etr.ROM_HI and etr.ROM_LO <= b < etr.ROM_HI and M.fn(a, False)[0] == MC.fn(b, True)[0]: same += 1
            elif ram(a) and ram(b): heap += 1
            else:
                diff += 1
                if ex is None: ex = (ctx, a, b)
        t = res.get(f, (0, 0, 0, None))
        res[f] = (t[0] + same, t[1] + heap, t[2] + diff, t[3] or ex)
    return res


if __name__ == '__main__':
    if sys.argv[1] == '--runtime':
        # check_dropped_returns.py --runtime STOCK_TRACE CAND_TRACE CAND_MAP [ARITY]: the flagged functions whose
        # returned r4 actually DIFFERS between stock and candidate (the decisive filter)
        st, ct, cm = sys.argv[2:5]
        ar = sys.argv[5] if len(sys.argv) > 5 and not sys.argv[5].startswith('--') else os.path.splitext(st)[0] + '.arity'
        if '--names' in sys.argv:
            # VERIFY a sweep: compare an explicit list. The default list is the void functions, so a function
            # the sweep fixed (no longer void) would silently drop out and look "matched"
            flagged = {l.strip() for l in open(sys.argv[sys.argv.index('--names') + 1]) if l.strip()}
        else:
            flagged = {n for n, d in scan(st, ar).items() if 'USED' in d['sites'].values()}
        rc = compare_returns(st, ct, flagged, cm)
        bad = sorted(((n, v) for n, v in rc.items() if v[2]), key=lambda x: -x[1][2])
        print('check_dropped_returns --runtime: %d flagged, %d return a DIFFERENT r4 in the candidate' % (len(flagged), len(bad)))
        for n, (s_, h_, d_, ex) in bad:
            print('  %-50s same %5d  heap? %5d  DIFFERENT %5d   e.g. %s: stock 0x%x cand 0x%x' % (n, s_, h_, d_, ex[0], ex[1], ex[2]))
        sys.exit(0)
    tr = sys.argv[1]
    ar = sys.argv[2] if len(sys.argv) > 2 else os.path.splitext(tr)[0] + '.arity'
    res = scan(tr, ar)
    used = {n: d for n, d in res.items() if 'USED' in d['sites'].values()}
    print('check_dropped_returns: %d void function(s) called in the trace, %d with a caller that USES r4' % (len(res), len(used)))
    for n, d in sorted(used.items(), key=lambda x: -sum(v == 'USED' for v in x[1]['sites'].values())):
        u = [hex(ra) for ra, v in sorted(d['sites'].items()) if v == 'USED']
        print('  %-50s 0x%08x  USED at %d/%d call sites (%d calls)  e.g. ret->%s' % (
            n, d['va'], len(u), len(d['sites']), d['calls'], ', '.join(u[:3])))
