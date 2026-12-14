#!/usr/bin/env python3
"""check_return_width.py — prototypes whose return type is narrower than what stock actually returns.

dispatch_class_constructor_by_id_104a9a14 returns construct_object_with_vtable's object pointer, but its
prototype said uint16_t: the pointer 0x806a31c4 came back as 0x31c4 (t31 #10775). Decompiler return types
are guesses; the stock trace is evidence. A function stock returns > 0xffff from cannot return 16 bits,
> 0xff cannot return 8 bits.

For every RET in the stock trace: the callee's max returned r4. Reported: functions whose funcs.h return
type is 8/16-bit (uint8_t, char, byte, bool, uint16_t, ushort, short, ...) but stock returned more.
--apply widens them to uint32_t in funcs.h and in their definition (casts in callers surface at compile).
  check_return_width.py stock.etr [--apply]
"""
import glob, os, re, sys
from collections import defaultdict
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import etr
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
NARROW = {'uint8_t': 0xff, 'int8_t': 0xff, 'char': 0xff, 'byte': 0xff, 'bool': 0xff, 'undefined1': 0xff,
          'uint16_t': 0xffff, 'int16_t': 0xffff, 'ushort': 0xffff, 'short': 0xffff, 'undefined2': 0xffff}

def main():
    M = etr.Maps(); st = defaultdict(list); mx = defaultdict(int)
    for r in etr.decode(sys.argv[1]):
        if r[2] == 0x20:
            v, _ = M.fn(r[3], False); st[r[1]].append(M.name.get(v))
        elif r[2] == 0x21 and st[r[1]]:
            f = st[r[1]].pop()
            if f: mx[f] = max(mx[f], r[4])
    fh = os.path.join(ROOT, TREE, 'include', 'funcs.h'); protos = open(fh).read()
    bad = []
    for m in re.finditer(r'^(\w+)\s+(\w+)\s*\(', protos, re.M):
        ty, fn = m.group(1), m.group(2)
        if ty in NARROW and mx.get(fn, 0) > NARROW[ty]:
            # a signed narrow type returning a sign-extended negative is fine
            v = mx[fn]
            if ty in ('short', 'int16_t') and v >= 0xffff8000: continue
            if ty in ('char', 'int8_t') and v >= 0xffffff80: continue
            bad.append((fn, ty, v))
    for fn, ty, v in bad: print('  %-50s %-9s stock returned up to 0x%x' % (fn, ty, v))
    print('check_return_width: %d prototype(s) narrower than stock returns' % len(bad))
    if '--apply' in sys.argv and bad:
        for fn, ty, v in bad:
            protos = re.sub(r'^%s(\s+)%s(\s*\()' % (re.escape(ty), re.escape(fn)), r'uint32_t\1%s\2' % fn, protos, flags=re.M)
            for p in glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')):
                t = open(p, encoding='utf-8', errors='replace').read()
                if '@k10d %s ' % fn not in t: continue
                t2 = re.sub(r'^%s(\s*\n?\s*)%s(\s*\()' % (re.escape(ty), re.escape(fn)), r'uint32_t\1%s\2' % fn, t, count=1, flags=re.M)
                if t2 != t: open(p, 'w', encoding='utf-8').write(t2)
        open(fh, 'w').write(protos)
        print('widened %d to uint32_t' % len(bad))

if __name__ == '__main__':
    main()
