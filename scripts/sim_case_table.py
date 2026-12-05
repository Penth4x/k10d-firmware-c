#!/usr/bin/env python3
"""sim_case_table.py — what a stock switch does per (case, sub-value): concrete simulation.

For switch-by-jump-table functions whose cases end in ONE shared tail (set_flg_obj(obj, r5) etc.),
each case block is executed for every sub-value s (the second discriminator, in SUBREG) with a tiny
interpreter: cmp #K,reg / beq / bne / bra / jmp @r12 (+ delay slots) / ldi into any register. It stops
at TAIL (records the watched register) or REJECT. Gives the exact table to write the C switch from
(Ghidra merges the tails and keeps one constant: validate_and_store_event_params passed 0x400000 for
all 23 event ids).
  sim_case_table.py TABLE N BASE TAIL REJECT [--sub r6] [--watch r5] [--subs 0-15]
"""
import re, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frdis

def run(pc, regs, TAIL, REJECT, steps=200):
    z = False
    def setz(t):
        nonlocal z
        m = re.match(r'cmp #(-?\d+|0x[0-9a-f]+),(r\d+)$', t)
        if m: z = regs.get(m.group(2)) == int(m.group(1), 0); return True
        return False
    def ldi(t):
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,(r\d+)$', t)
        if m: regs[m.group(2)] = int(m.group(1), 0); return True
        return False
    for _ in range(steps):
        if pc == TAIL: return 'TAIL'
        if pc == REJECT: return 'REJECT'
        t, L = frdis.dis1(pc)
        if setz(t) or ldi(t): pc += L; continue
        mn = t.split()[0]
        if mn.startswith(('beq', 'bne', 'bra', 'jmp')):
            if '@r12' in t: tgt = regs.get('r12')
            else: tgt = int(re.search(r'0x([0-9a-f]+)', t).group(1), 16)
            take = mn.startswith(('bra', 'jmp')) or (mn.startswith('beq') and z) or (mn.startswith('bne') and not z)
            if ':d' in mn:
                d, Ld = frdis.dis1(pc + L)
                setz(d) or ldi(d)
                nxt = pc + L + Ld
            else:
                nxt = pc + L
            pc = tgt if take else nxt
            continue
        return 'UNKNOWN ' + t
    return 'LOOP'

def main():
    a = sys.argv[1:]
    TABLE, N, BASE, TAIL, REJECT = int(a[0], 16), int(a[1]), int(a[2], 16), int(a[3], 16), int(a[4], 16)
    sub = a[a.index('--sub') + 1] if '--sub' in a else 'r6'
    watch = a[a.index('--watch') + 1] if '--watch' in a else 'r5'
    lo, hi = (0, 15)
    if '--subs' in a: lo, hi = map(int, a[a.index('--subs') + 1].split('-'))
    for i in range(N):
        e = frdis.r32(TABLE + 4 * i); res = {}
        for s in list(range(lo, hi + 1)) + [1000]:
            regs = {sub: s}
            r = run(e, regs, TAIL, REJECT)
            res[s] = hex(regs.get(watch)) if r == 'TAIL' and regs.get(watch) is not None else ('-' if r == 'REJECT' else r)
        vals = {v for v in res.values() if v != '-'}
        acc = [s for s, v in res.items() if v != '-']
        print('0x%x  accept %s  -> %s' % (BASE + i, 'ANY' if 1000 in acc else acc, ', '.join(sorted(vals))))

if __name__ == '__main__' and '--func' not in sys.argv:
    main()

ALL = '--all' in sys.argv
def run_func(va, param_reg, value, stop_callee, watch, steps=2000):
    """execute the stock function from entry with param_reg=value; return watch at the first call to
    stop_callee, 'NO-CALL' at ret, or 'UNKNOWN <insn>' when the path needs an unmodelled instruction"""
    regs = {param_reg: value}; flags = {}; pc = va; seen = []
    def val(r): return regs.get(r)
    def s32(x): return x - (1 << 32) if x & 0x80000000 else x
    def cmp(a, b):
        if a is None or b is None: return False
        flags.update(z=(a == b), lt=(s32(a) < s32(b)), c=((a & 0xffffffff) < (b & 0xffffffff)))
        return True
    def step_simple(t):
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,(r\d+)$', t)
        if m: regs[m.group(2)] = int(m.group(1), 0) & 0xffffffff; return True
        m = re.match(r'mov (r\d+),(r\d+)$', t)
        if m: regs[m.group(2)] = regs.get(m.group(1)); return True
        m = re.match(r'cmp #(-?\d+|0x[0-9a-f]+),(r\d+)$', t)
        if m: return cmp(val(m.group(2)), int(m.group(1), 0) & 0xffffffff) or True
        m = re.match(r'cmp (r\d+),(r\d+)$', t)          # cmp Ri,Rj : Rj - Ri
        if m: return cmp(val(m.group(2)), val(m.group(1))) or True
        m = re.match(r'(st|stb|sth|stm|enter|addsp|ld @r15\+|st sr1|ldm|leave)', t)
        if m: return True
        m = re.match(r'(addn|add|sub|subn|and|or|eor|lsl|lsr|asr|ld|ldub|lduh|extub|extuh|extsb|extsh)\S* .*,(r\d+)$', t)
        if m: regs[m.group(2)] = None; return True
        return False
    COND = {'beq': lambda: flags.get('z'), 'bne': lambda: not flags.get('z'),
            'blt': lambda: flags.get('lt'), 'bge': lambda: not flags.get('lt'),
            'ble': lambda: flags.get('lt') or flags.get('z'), 'bgt': lambda: not (flags.get('lt') or flags.get('z')),
            'bc': lambda: flags.get('c'), 'bnc': lambda: not flags.get('c'),
            'bls': lambda: flags.get('c') or flags.get('z'), 'bhi': lambda: not (flags.get('c') or flags.get('z'))}
    for _ in range(steps):
        t, L = frdis.dis1(pc)
        mn = t.split()[0]; base = mn.split(':')[0]
        if base == 'call':
            tg = re.search(r'0x([0-9a-f]{8})', t)
            tgt = int(tg.group(1), 16) if tg else regs.get('r12')
            if ':d' in mn: step_simple(frdis.dis1(pc + L)[0])
            if tgt == stop_callee:
                if not ALL: return regs.get(watch)
                seen.append(regs.get(watch))
            # another call: it returns; r4..r7 and r12/r13 are clobbered
            for r in ('r4', 'r5', 'r6', 'r7', 'r12', 'r13'): regs[r] = None
            pc += L + (frdis.dis1(pc + L)[1] if ':d' in mn else 0)
            continue
        if base in ('ret', 'reti'): return tuple(seen) if ALL and seen else 'NO-CALL'
        if base in COND or base in ('bra', 'jmp'):
            tgt = regs.get('r12') if '@r12' in t else int(re.search(r'0x([0-9a-f]+)', t).group(1), 16)
            take = True if base in ('bra', 'jmp') else COND[base]()
            if take is None: return 'UNKNOWN flags'
            nxt = pc + L
            if ':d' in mn:
                d, Ld = frdis.dis1(nxt); step_simple(d); nxt += Ld
            pc = tgt if take else nxt
            continue
        if not step_simple(t): return 'UNKNOWN ' + t
        pc += L
    return 'LOOP'

if __name__ == '__main__' and '--func' in sys.argv:
    a = sys.argv
    va = int(a[a.index('--func') + 1], 16); preg = a[a.index('--param') + 1]
    callee = int(a[a.index('--call') + 1], 16); watch = a[a.index('--watch') + 1] if '--watch' in a else 'r5'
    consts = set()
    pc = va
    for _ in range(600):
        t, L = frdis.dis1(pc); pc += L
        m = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+)(?: <[^>]*>)?,r\d+$', t)
        if m: consts.add(int(m.group(1), 16))
        m = re.match(r'cmp #(\d+),%s' % preg, t)
        if m: consts.add(int(m.group(1)))
        if t.startswith('ret'): break
    res = {}
    for c in sorted(consts) + [0x7fffffff]:
        r = run_func(va, preg, c, callee, watch)
        res[c] = r
    groups = {}
    for c, r in res.items():
        k = r if not isinstance(r, (int, tuple)) else (hex(r) if isinstance(r, int) else ' '.join(hex(x) if isinstance(x, int) else str(x) for x in r))
        groups.setdefault(k, []).append(hex(c))
    for k, v in sorted(groups.items()): print('%-14s <- %s' % (k, ' '.join(v)))
    sys.exit(0)
