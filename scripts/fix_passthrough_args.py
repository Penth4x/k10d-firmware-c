#!/usr/bin/env python3
"""fix_passthrough_args.py -- __frv_reg_unset(k) that is really one of the function's own parameters.

Ghidra writes __frv_reg_unset(k) where a callee reads argument register rk that the caller did not set
*in the decompiled view*. Very often the caller is forwarding its own incoming argument: rk still holds
param_(k-3) because nothing wrote rk between the function's entry and the call. (check_and_run_two_routines
passes its two parameters straight to compare_and_adjust_value_000ea04e; with placeholders the EEPROM test
write never happened.)

This handles the provable case: the FIRST call in the C body, when stock's code from the entry up to its first
call instruction never writes rk, and the function has that parameter. Each replacement is printed.

  K10D_TREE=companion python3 scripts/fix_passthrough_args.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

def stock_prefix_writes(va, limit=0x200):
    """registers written before the first call (straight-line from entry; stop at any branch)"""
    w = set(); pc = va
    while pc < va + limit:
        t, L = frdis.dis1(pc); k, tg, d, _ = frdis.flow(pc)
        op = t.split(None, 1)[0]
        ops = [x.strip() for x in t.split(None, 1)[1].split(',')] if ' ' in t else []
        if k in ('call', 'callr'):
            if d:                                     # the delay slot runs before the call
                t2, _ = frdis.dis1(pc + L); o2 = [x.strip() for x in t2.split(None, 1)[1].split(',')] if ' ' in t2 else []
                if o2 and re.fullmatch(r'r\d+', o2[-1]): w.add(o2[-1])
            return w, True
        if k in ('ret', 'jmp', 'bra', 'bcc'): return w, False
        if op.startswith(('ldm', 'pop')): return w, False
        if ops and re.fullmatch(r'r\d+', ops[-1]) and not op.startswith(('st', 'cmp', 'btst')): w.add(ops[-1])
        pc += L
    return w, False

def main():
    apply = '--apply' in sys.argv
    n = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not m or '__frv_reg_unset' not in t: continue
        va = int(m.group(2), 16)
        sig = re.search(r'\n[^\n(]*\b%s\s*\(([^)]*)\)\s*\n\s*\{' % re.escape(m.group(1)), t)
        if not sig: continue
        params = [x.strip().split()[-1].lstrip('*') for x in sig.group(1).split(',') if x.strip() and x.strip() != 'void']
        body_at = sig.end()
        call = re.search(r'\b(\w+)\s*\(([^;]*?)\)\s*;', t[body_at:])
        if not call or '__frv_reg_unset' not in call.group(2): continue
        written, ok = stock_prefix_writes(va)
        if not ok: continue
        seg = call.group(0); new = seg
        for k in re.findall(r'__frv_reg_unset\((\d)\)', seg):
            k = int(k); reg = 'r%d' % k
            if k < 4 or k - 4 >= len(params) or reg in written: continue
            new = new.replace('__frv_reg_unset(%d)' % k, params[k - 4], 1)
        if new != seg:
            n += 1
            print('  %-44s %s  ->  %s' % (os.path.basename(p), seg.strip()[:60], new.strip()[:60]))
            if apply:
                s = body_at + call.start()
                t = t[:s] + new + t[s + len(seg):]
                open(p, 'w').write(t)
    print('%d first calls forward the function\'s own parameters%s' % (n, ' (fixed)' if apply else ''))

if __name__ == '__main__':
    main()
