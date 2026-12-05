#!/usr/bin/env python3
"""param_liveness.py — find functions whose recovered prototype has FEWER parameters than the stock
code actually uses.

Ghidra guesses an arity per function; when it guesses short, every call site drops the extra
arguments (t1 #22258: dispatch_mode_event_request forwards r5/r6 unchanged into a virtual call, Ghidra
gave it 2 parameters, so callers stopped passing r6 = &obj->reply and the gate wrote nowhere).

Entry liveness of r4..r7 over the stock code (frdis), all paths from the entry, not into callees:
  READ before WRITE on some path                      -> live
  reaches a CALL / JMP unwritten:
      direct callee     -> live iff the callee uses that register (recursive, memoised)
      indirect (@rN)    -> live (unknown target: a virtual forward)
  RET / write first                                   -> dead on that path
A register counts as a parameter if it, or a higher-numbered one, is live (C passes them in order).
Compared against funcs.h; prints every function whose stock arity exceeds its declared arity.
  param_liveness.py [--va 0x...]
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis, k10d_headers as K
ARGS = ('r4', 'r5', 'r6', 'r7')
_memo = {}
FORWARDS = {}      # va -> registers that reach a virtual call unwritten (possible forwarded args)

def operands(t):
    ops = t.split(None, 1)[1] if ' ' in t else ''
    return [x.strip() for x in re.split(r',(?![^()]*\))', ops)] if ops else []

def step_effect(t, reg):
    """'read' | 'write' | None for one instruction and one register."""
    op = t.split()[0]
    parts = operands(t)
    rx = re.compile(r'\b%s\b' % reg)
    if op.startswith(('stm', 'ldm')): return None          # frame save/restore of r8+ only
    if not parts: return None
    # two-operand ALU ops read their destination too (add r5,r4 reads r4)
    reads_dst = op.split(':')[0] in ('add', 'add2', 'addn', 'addn2', 'sub', 'subc', 'subn', 'and', 'or', 'eor',
                                     'lsl', 'lsr', 'asr', 'lsl2', 'lsr2', 'asr2', 'mul', 'mulu', 'cmp', 'cmp2',
                                     'btsth', 'btstl', 'extsb', 'extub', 'extsh', 'extuh', 'addc')
    dst = parts[-1]; srcs = parts[:-1]
    if op.startswith(('st', 'dmov')) and not op.startswith('stilm'):
        return 'read' if any(rx.search(x) for x in parts) else None
    if any(rx.search(x) for x in srcs) or ('@' in dst and rx.search(dst)) or (reads_dst and rx.fullmatch(dst)):
        return 'read'
    if rx.fullmatch(dst): return 'write'
    return None

def live_in(va, reg, depth=0):
    key = (va, reg)
    if key in _memo: return _memo[key]
    _memo[key] = False                                        # recursion guard
    seen, work, res = set(), [va], False
    while work and not res:
        pc = work.pop()
        for _ in range(400):
            if pc in seen: break
            seen.add(pc)
            try:
                t, L = frdis.dis1(pc); kind, tgt, delayed, _l = frdis.flow(pc)
            except Exception:
                break
            e = step_effect(t, reg)
            if e == 'read': res = True; break
            if e == 'write' and kind == 'other': break
            if kind in ('call', 'jmp') or t.startswith(('call', 'jmp')):
                if delayed:                                   # the delay slot executes first
                    t2, _ = frdis.dis1(pc + L)
                    e2 = step_effect(t2, reg)
                    if e2 == 'read': res = True; break
                    if e2 == 'write': break
                if tgt is None:                               # indirect: switch jump or virtual call
                    if t.startswith('jmp'): break
                    FORWARDS.setdefault(va, set()).add(reg)
                    pc += L * (2 if delayed else 1); continue
                if depth < 6 and live_in(tgt, reg, depth + 1): res = True; break
                if kind == 'jmp' or t.startswith('jmp'): break  # tail transfer
                pc += L * (2 if delayed else 1); continue
            if kind == 'ret' or t.startswith(('ret', 'reti')): break
            if kind in ('bra', 'bcc'):
                if tgt is not None: work.append(tgt)
                if kind == 'bra': break
            pc += L
    _memo[key] = res
    return res

def stock_arity(va):
    n = 0
    for i, r in enumerate(ARGS):
        if live_in(va, r): n = i + 1
    return n

def declared():
    out = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*[\w\s\*]+?\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if not m: continue
        a = m.group(2).strip()
        out[m.group(1)] = 0 if a in ('', 'void') else (99 if '...' in a else a.count(',') + 1)
    return out

def main():
    D = declared()
    if '--va' in sys.argv:
        va = int(sys.argv[sys.argv.index('--va') + 1], 16)
        print('0x%08x stock arity %d  live: %s' % (va, stock_arity(va), [r for r in ARGS if live_in(va, r)])); return
    short = []
    for n, va, p in K.all_entries(asm=False):
        if K.entries(p)[0][1] != va or n not in D: continue
        a = stock_arity(va)
        if a > D[n]: short.append((n, va, D[n], a))
    print('param_liveness: %d function(s) declared with fewer parameters than stock READS' % len(short))
    for n, va, d, a in short: print('  %08x %-50s declared %d  stock %d' % (va, n, d, a))
    # possible forwarders: an argument register reaches a virtual call unwritten, beyond the declared arity
    fw = []
    for n, va, p in K.all_entries(asm=False):
        if K.entries(p)[0][1] != va or n not in D: continue
        regs = FORWARDS.get(va, set())
        k = max([ARGS.index(r) + 1 for r in regs] or [0])
        if k > max(D[n], stock_arity(va)): fw.append((n, va, D[n], k))
    print('possible forwarders (virtual call receives an argument register this function never set): %d' % len(fw))
    if '--forwarders' in sys.argv:
        for n, va, d, k in fw: print('  %08x %-50s declared %d  forwards up to r%d' % (va, n, d, 3 + k))

if __name__ == '__main__':
    main()
