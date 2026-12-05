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

def scan(va):
    ins = A.stock_insns(va, 0x3000)
    r12 = None; incoming = defaultdict(lambda: defaultdict(set))
    for k, (pc, t, L) in enumerate(ins):
        m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
        if m: r12 = int(m.group(1), 16)
        mn = t.split()[0]
        if not (mn.startswith(('bra', 'jmp')) or (mn.startswith('b') and ':d' in mn)): continue
        if mn.startswith(('band', 'bor', 'beor', 'btst')): continue
        tg = re.search(r'0x([0-9a-f]{8})', t)
        tgt = int(tg.group(1), 16) if tg else (r12 if '@r12' in t else None)
        if tgt is None: continue
        if ':d' in mn and k + 1 < len(ins):
            d = re.match(r'ldi(?::\d+)? #(0x[0-9a-f]+|\d+),(r\d+)$', ins[k + 1][1])
            if d: incoming[tgt][d.group(2)].add(int(d.group(1), 0))
    lo, hi = ins[0][0], ins[-1][0] + 2
    idx = {pc: k for k, (pc, _, _) in enumerate(ins)}
    out = []
    for tgt, regs in incoming.items():
        if not (lo <= tgt < hi) or tgt not in idx: continue
        for reg, ks in regs.items():
            if len(ks) < 2 or reg not in ("r4", "r5", "r6", "r7"): continue
            # the tail must reach a CALL that still sees reg (no write in between): then the constant is an
            # argument, not a return value or a local
            r12 = None
            for pc, t, L in ins[idx[tgt]:idx[tgt] + 8]:
                m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12$', t)
                if m: r12 = int(m.group(1), 16)
                if t.startswith('call'):
                    tg = re.search(r'0x([0-9a-f]{8})', t)
                    callee = int(tg.group(1), 16) if tg else r12
                    out.append((tgt, reg, sorted(ks), callee)); break
                if A.writes(t, reg) or t.startswith(('ret', 'jmp', 'bra')): break
    return out

if __name__ == '__main__':
    hits = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        m = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', open(p, encoding='utf-8', errors='replace').read())
        if not m: continue
        text = open(p, encoding='utf-8', errors='replace').read()
        for tgt, reg, ks, callee in scan(int(m.group(2), 16)):
            # the C file passes ONE literal there: the merge lost the other constants
            nm = frdis.nm(callee) if callee else ''
            ai = int(reg[1:]) - 4
            lits = set()
            if nm:
                for a, b, args in A.calls(text, nm):
                    if ai < len(args):
                        mm = re.fullmatch(r'\s*(?:\(\w+\)\s*)?(0x[0-9a-fA-F]+|\d+)\s*', args[ai])
                        lits.add(int(mm.group(1), 0) if mm else None)
            if lits and None not in lits and len(lits) < len(ks):
                hits.append((os.path.relpath(p, ROOT), tgt, reg, ks, nm, sorted(lits)))
    print('check_merged_tail_constants: %d call(s) where C passes fewer constants than stock\'s merged tail' % len(hits))
    for p, tgt, reg, ks, nm, lits in hits:
        print('  %s  %s() %s: stock {%s}  C {%s}' % (p, nm, reg, ', '.join(hex(k) for k in ks), ', '.join(hex(k) for k in lits)))
