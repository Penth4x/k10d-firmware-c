#!/usr/bin/env python3
"""check_merged_tail_constants.py — stock code where several branches enter ONE shared tail, each having
loaded a different constant into the same register in its delay slot (or just before an unconditional
jump). Ghidra merges such tails and keeps one constant.

set_status_flag_by_code: seven cases `bra:d tail / ldi #bit,r5` into one `set_flg_obj(obj, r5)`; the C
always passed 0x40, so case 0x10036 raised 0x40 instead of 0x10 and the task waiting for 0x10 never ran
(t3 #93, t13 #104).

For every C-backed function: map each jump target to the constants the incoming transfers set in their
delay slots (`ldi #K,rN` right after `bra:d`/`jmp:d`, or right before a plain `jmp`/`bra`). Reported when
one target receives >= 2 different constants for the same register.
  check_merged_tail_constants.py
"""
import glob, os, re, sys
from collections import defaultdict
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import audit_regunset_subst as A
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

ARGS = ('r4', 'r5', 'r6', 'r7')
LDI = re.compile(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),(r\d+)$')
XFER = re.compile(r'(bra|bno|beq|bne|bc|bnc|bn|bp|bv|bnv|blt|bge|ble|bgt|bls|bhi|jmp|call|ret|reti|int)\b')
UNCOND = re.compile(r'(bra|jmp|ret|reti)\b')
DELAYED = re.compile(r'\w+:d\b')

EXT = re.compile(r'(extsb|extub|extsh|extuh) (r\d+)$')

def ext(op, k):
    if op == 'extsb': k &= 0xff; return k - 0x100 & 0xffffffff if k & 0x80 else k
    if op == 'extub': return k & 0xff
    if op == 'extsh': k &= 0xffff; return k - 0x10000 & 0xffffffff if k & 0x8000 else k
    return k & 0xffff

def writes(t, reg):
    """A.writes plus the one-operand extensions (`extsb r6` rewrites r6: `ldi:8 #0xff,r6; extsb r6` is -1)"""
    m = EXT.match(t)
    return (m.group(2) == reg) if m else A.writes(t, reg)

def consts_before(ins, k):
    """{reg: K} for each argument register whose value at the end of the straight-line run ending just
    before ins[k] (no control transfer, no delay slot in between) is a constant: `ldi #K,reg`, optionally
    followed by extensions of reg (applied)"""
    got, seen, pend = {}, set(), defaultdict(list)
    for j in range(k - 1, max(-1, k - 12), -1):
        t = ins[j][1]
        if XFER.match(t) or (j > 0 and DELAYED.match(ins[j - 1][1])): break
        for reg in ARGS:
            if reg in seen or not writes(t, reg): continue
            e = EXT.match(t)
            if e: pend[reg].append(e.group(1)); continue          # still looking for the load
            seen.add(reg); d = LDI.match(t)
            if d and d.group(2) == reg:
                K = int(d.group(1), 0)
                for op in reversed(pend[reg]): K = ext(op, K)
                got[reg] = K
    return got

def scan(va):
    """[(tail call pc, reg, sorted constants, callee)]: a CALL reached by several paths (transfers and the
    fall-through) that each set a DIFFERENT constant in the same argument register -- in the transfer's delay
    slot or in the straight-line run before it (`ldi #0x800,r5; bra:d tail; ldi #0xcc,r4`, or
    `ldi #0x4,r5; ldi:32 #tail,r12; jmp:d @r12`). Entry points that fall into the same call (`…eb0a` loads
    r4, then `…eb0c`) are merged by keying on the call."""
    ins = A.stock_insns(va, 0x3000)
    lo, hi = ins[0][0], ins[-1][0] + 2
    idx = {pc: k for k, (pc, _, _) in enumerate(ins)}
    r12 = None; incoming = defaultdict(list)        # entry pc -> [{reg: K}], one per incoming path
    for k, (pc, t, L) in enumerate(ins):
        m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
        if m: r12 = int(m.group(1), 16)
        if not XFER.match(t) or t.startswith(('call', 'ret', 'reti', 'int')): continue
        tg = re.search(r'0x([0-9a-f]{8})', t)
        tgt = int(tg.group(1), 16) if tg else (r12 if '@r12' in t else None)
        if tgt is None or not (lo <= tgt < hi) or tgt not in idx: continue
        regs = consts_before(ins, k)
        if DELAYED.match(t) and k + 1 < len(ins):
            ds = ins[k + 1][1]; d = LDI.match(ds)
            for reg in ARGS:
                if writes(ds, reg):
                    if d and d.group(2) == reg: regs[reg] = int(d.group(1), 0)
                    else: regs.pop(reg, None)
        incoming[tgt].append(regs)
    for tgt in list(incoming):                        # the fall-through is one more path into an entry
        k = idx[tgt]
        if k >= 2 and not UNCOND.match(ins[k - 1][1]) and not (UNCOND.match(ins[k - 2][1]) and DELAYED.match(ins[k - 2][1])):
            incoming[tgt].append(consts_before(ins, k))
    per_call = defaultdict(lambda: defaultdict(set))
    for tgt, paths in incoming.items():
        walked = set(); r12 = None; call = None
        for j in range(idx[tgt], min(idx[tgt] + 10, len(ins))):
            pc, t, L = ins[j]
            m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
            if m: r12 = int(m.group(1), 16)
            if t.startswith('call'):
                tg = re.search(r'0x([0-9a-f]{8})', t)
                call = (pc, int(tg.group(1), 16) if tg else r12); break
            if XFER.match(t): break
            walked |= {reg for reg in ARGS if writes(t, reg)}
        if not call: continue
        for regs in paths:                            # a reg rewritten on the way to the call is not this path's
            for reg, K in regs.items():
                if reg not in walked: per_call[call][reg].add(K)
    return [(cpc, reg, sorted(ks), callee) for (cpc, callee), regs in per_call.items()
            for reg, ks in regs.items() if len(ks) >= 2]

def file_missing(p):
    """for one C file: [(tail call pc, reg, stock constants, callee name, constants the file never writes)].
    Strict form for a fix's acceptance: every stock constant must appear as a literal somewhere in the file
    (at the call, or assigned to the variable the call passes)."""
    text = open(p, encoding='utf-8', errors='replace').read()
    m = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', text)
    if not m: return []
    body = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
    have = {int(x, 0) for x in re.findall(r'\b(0x[0-9a-fA-F]+|\d+)[uUlL]*\b', body)}
    have |= {-int(x, 0) & 0xffffffff for x in re.findall(r'-\s*(0x[0-9a-fA-F]+|\d+)[uUlL]*\b', body)}
    have |= {ord(c) for c in re.findall(r"'([^'\\])'", body)}
    have |= {int(x, 16) for x in re.findall(r"'\\x([0-9a-fA-F]{1,2})'", body)}
    have |= {int(x, 8) for x in re.findall(r"'\\([0-7]{1,3})'", body)}
    have |= {int(x, 16) for x in re.findall(r'_([0-9a-fA-F]{8})\b', body)}     # DAT_105a8500, s_..._105b3410
    if re.search(r'\btrue\b', body): have.add(1)
    if re.search(r'\b(false|NULL)\b', body): have.add(0)
    out = []
    for tgt, reg, ks, callee in scan(int(m.group(2), 16)):
        miss = [k for k in ks if k not in have]
        if miss: out.append((tgt, reg, ks, frdis.nm(callee) if callee else '', miss))
    return out

def file_report(p):
    """[(path, tail pc, reg, stock constants, callee, C literals)] for one file: the C passes only literals
    at the tail callee's calls and misses one of stock's constants"""
    text = open(p, encoding='utf-8', errors='replace').read()
    m = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', text)
    if not m: return []
    hits = []
    for tgt, reg, ks, callee in scan(int(m.group(2), 16)):
        nm = frdis.nm(callee) if callee else ''
        ai = int(reg[1:]) - 4
        lits = set()
        if nm:
            for a, b, args in A.calls(text, nm):
                if ai < len(args):
                    mm = re.fullmatch(r'\s*(?:\(\w+\)\s*)?(0x[0-9a-fA-F]+|\d+)\s*', args[ai])
                    lits.add(int(mm.group(1), 0) if mm else None)
        # a stock constant the C never passes there: the merge kept other constants (the C may pass
        # 0x400/0x8000/0x8000000 at three sites and still lose stock's 0x4/0x10/0x40)
        if lits and None not in lits and not set(ks) <= lits:
            hits.append((os.path.relpath(p, ROOT), tgt, reg, ks, nm, sorted(lits)))
    return hits

def report():
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        hits += file_report(p)
    return hits

if __name__ == '__main__':
    hits = report()
    print('check_merged_tail_constants: %d call(s) where C never passes some constant of stock\'s merged tail' % len(hits))
    for p, tgt, reg, ks, nm, lits in hits:
        print('  %s  %s() %s: stock {%s}  C {%s}' % (p, nm, reg, ', '.join(hex(k) for k in ks), ', '.join(hex(k) for k in lits)))
