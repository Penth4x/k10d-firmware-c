#!/usr/bin/env python3
"""check_asm_reg_preserve.py — harvested asm that relies on a C callee leaving argument registers alone.

Harvested (byte-identical) asm sometimes loads r4 once and uses it across a call:
    ldi:32 #0x6a0036c8,r4 ; call zero_two_word_struct ; ... ; call init_kernel_timer_struct
Stock zero_two_word_struct never writes r4, so r4 survives. Our zero_two_word_struct is C: fcc
happened to leave r4 alone, gcc did not (r4 came back +4, the GNU build's kernel timer table was
built at the wrong address and boot died). A C function cannot promise to keep r5..r7, but it CAN
return its first argument in r4.

For each call from a harvested asm function (stock code) to a function implemented in C: is any
of r4..r7 read after the call before being written (reads_reg on the code after the call)?
  r4 read and the stock callee never writes r4  -> FIXABLE: the C callee must `return param_1`
  r4 read otherwise / r5..r7 read                -> REPORT (needs the callee kept in asm, or the
                                                    caller reloading the register)
  check_asm_reg_preserve.py [--apply]     (--apply makes FIXABLE void callees return param_1)
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import audit_regunset_subst as A
import check_vcall_forward as V
import frdis, k10d_headers as K
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

def writes_reg_anywhere(va, reg):
    return any(A.writes(t, reg) for _, t, _ in A.stock_insns(va, 0x400))

def main():
    apply = '--apply' in sys.argv
    asm = {va: n for n, va, p in K.all_entries(asm=True) if p.endswith('.asm')}
    cfun = {va: (n, p) for n, va, p in K.all_entries(asm=False) if p.endswith('.c') and K.entries(p)[0][1] == va}
    fix, rep = {}, []
    for ava, an in sorted(asm.items()):
        ins = A.stock_insns(ava, 0x800)
        for i, tg in A.all_stock_calls(ins):
            if tg not in cfun: continue
            pc, t, L = ins[i]
            after = pc + L + (2 if t.startswith('call:d') else 0)
            for reg in ('r4', 'r5', 'r6', 'r7'):
                if not V.reads_reg(after, reg): continue
                cn, cp = cfun[tg]
                if reg == 'r4' and writes_reg_anywhere(tg, 'r4'):
                    continue                     # the callee returns a value: reading r4 is its result
                if reg == 'r4':
                    fix.setdefault(cp, set()).add('%s @%x' % (an, pc))
                else:
                    rep.append('%s @%x -> %s: reads %s after the call' % (an, pc, cn, reg))
    nfix = 0
    for cp, sites in sorted(fix.items()):
        t = open(cp, encoding='utf-8', errors='replace').read()
        hm = re.search(r'@k10d (\S+) @', t); fn = hm.group(1)
        sig = re.search(r'^void\s+%s\s*\(\s*([^,)]*?\b(\w+))\s*[,)]' % re.escape(fn), t, re.M)
        if not sig:
            rep.append('%s: needs `return param_1` but is not a void function with a first parameter (%s)' % (fn, ', '.join(sorted(sites))))
            continue
        ptype = re.sub(r'\s*\b%s\s*$' % sig.group(2), '', sig.group(1)).strip()
        print('  FIX %-40s returns %s (r4 kept by stock; harvested callers %s)' % (fn, sig.group(2), ', '.join(sorted(sites))))
        if apply:
            t2 = t[:sig.start()] + '%s %s(' % (ptype if ptype.endswith('*') else ptype + ' ', fn) + t[sig.start() + len('void') + len(re.match(r'void\s+%s\s*\(' % re.escape(fn), t[sig.start():]).group(0)) - len('void'):]
            t2 = re.sub(r'(%s %s\()' % (re.escape(ptype if ptype.endswith('*') else ptype + ' '), re.escape(fn)), r'\1', t2)
            body = t2[t2.find('{', t2.find(fn + '(')):]
            body2 = re.sub(r'\breturn\s*;', 'return %s;   /* stock leaves r4 = %s: harvested asm reuses it */' % (sig.group(2), sig.group(2)), body)
            if body2 == body:
                body2 = re.sub(r'\n\}\s*$', '\n  return %s;   /* stock leaves r4 = %s: harvested asm reuses it */\n}\n' % (sig.group(2), sig.group(2)), body)
            t2 = t2[:len(t2) - len(body)] + body2
            open(cp, 'w', encoding='utf-8').write(t2)
            fh = os.path.join(ROOT, TREE, 'include', 'funcs.h'); h = open(fh).read()
            h = re.sub(r'^void(\s+%s\s*\()' % re.escape(fn), (ptype if ptype.endswith('*') else ptype + ' ').rstrip() + r'\1', h, flags=re.M)
            open(fh, 'w').write(h)
        nfix += 1
    for r in rep: print('  REPORT ' + r)
    print('check_asm_reg_preserve: %d C callee(s) must return their first argument%s, %d site(s) reported'
          % (nfix, '' if apply else ' (dry run)', len(rep)))

if __name__ == '__main__':
    main()
