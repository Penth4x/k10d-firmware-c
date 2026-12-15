#!/usr/bin/env python3
"""fix_bit_ops.py -- single-bit flag updates and tests back to the bit instructions stock uses.

Stock code sets, clears and tests single bits of flag bytes with one FR bit instruction
(BORL/BORH, BANDL/BANDH, BTSTL/BTSTH on @Ri): 8829 of them in the companion. Its source used
bitfields -- fcc911s emits those instructions only for bitfield accesses -- and Ghidra flattened them
into masks. A mask expression compiles to address load + LDUB + mask + OR/AND + STB: about three
more instructions per site, and an interrupt can land between the load and the store (the bit
instruction is one uninterruptible read-modify-write).

A site is rewritten to BITS8(a).bN (bits8.h) only when stock's code for the same function performs
that operation (set / clear / test) on that bit of that address -- the evidence gate. Forms:

  IO8(A) |= M;   IO8(A) = IO8(A) | M;                      -> BITS8(A).bN = 1;
  IO8(A) &= ~M;  IO8(A) = IO8(A) & 0xMM;  (one bit clear)  -> BITS8(A).bN = 0;
  V = IO8(A);  IO8(A) = V | M;   (V not read before its next assignment)   -> BITS8(A).bN = 1;
  (IO8(A) & M) != 0  /  (IO8(A) & M) == 0                  -> BITS8(A).bN != 0  /  == 0

  K10D_TREE=companion K10D_BASE=-0x740000 python3 scripts/fix_bit_ops.py [--apply] [files...]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis

TREE = os.environ.get('K10D_TREE', 'companion')
FUNCS = os.path.join(HERE, 'data', 'companion_functions.tsv' if TREE == 'companion' else 'stock_functions.tsv')
ONE = lambda v: v != 0 and v & (v - 1) == 0
BIT = lambda v: v.bit_length() - 1
NUM = r'(0x[0-9a-fA-F]+|\d+)'
ACC = r'IO8\((0x[0-9a-f]+)\)'

def stock_bitops(lo, hi):
    """{(addr, bit, 'set'|'clr'|'tst')} for the bit instructions in [lo, hi], addresses from LDI."""
    ops, regs, pc = set(), {}, lo
    while pc <= hi:
        try:
            t, L = frdis.dis1(pc)
        except Exception:
            pc += 2; regs = {}; continue
        m = re.match(r'ldi:(?:8|20|32) #0x([0-9a-f]+),(r\d+)$', t)
        if m:
            regs[m.group(2)] = int(m.group(1), 16)
        else:
            m = re.match(r'(bandl|bandh|borl|borh|btstl|btsth) #(0x[0-9a-f]+|\d+),@(r\d+)$', t)
            if m and m.group(3) in regs:
                op, k, a = m.group(1), int(m.group(2), 0), regs[m.group(3)]
                hi4 = op.endswith('h')
                if op.startswith('bor'):
                    bits = [(1 << i) << (4 if hi4 else 0) for i in range(4) if k >> i & 1]; kind = 'set'
                elif op.startswith('band'):
                    bits = [(1 << i) << (4 if hi4 else 0) for i in range(4) if not k >> i & 1]; kind = 'clr'
                else:
                    bits = [(1 << i) << (4 if hi4 else 0) for i in range(4) if k >> i & 1]; kind = 'tst'
                for b in bits:
                    ops.add((a, b, kind))
            elif t.startswith(('call', 'ret', 'jmp')):
                regs = {}
            else:
                d = re.search(r',(r\d+)$', t)          # an instruction writing a register forgets its value
                if d and not t.startswith(('st', 'cmp', 'btst', 'band', 'bor', 'beor')):
                    regs.pop(d.group(1), None)
        pc += L
    return ops

def functions():
    out = {}
    for l in open(FUNCS):
        if l.startswith('#'): continue
        f = l.rstrip('\n').split('\t')
        out[f[3]] = (int(f[1], 16), int(f[2], 16))
    return out

def var_dead_after(text, v):
    """True when variable v is not read before its next assignment in text (which starts right after a
    statement). Conservative: a use after leaving the current block counts as a read."""
    depth = 0
    for m in re.finditer(r'[{}]|\b%s\b' % re.escape(v), text):
        s = m.group(0)
        if s == '{': depth += 1; continue
        if s == '}':
            depth -= 1
            if depth < 0: return False        # leaving the block: a later read could follow a jump back
            continue
        return re.match(r'%s\s*=[^=]' % re.escape(v), text[m.start():]) is not None
    return True

def rewrite(t, ops):
    n = 0
    def ok(a, b, kind): return (int(a, 16), b, kind) in ops
    def to_set(a, v):
        nonlocal n
        if ONE(v) and v < 0x100 and ok(a, v, 'set'): n += 1; return 'BITS8(%s).b%d = 1;' % (a, BIT(v))
    def to_clr(a, keep):                      # keep: the AND mask; exactly one bit cleared
        nonlocal n
        c = 0xff ^ (keep & 0xff)
        if ONE(c) and ok(a, c, 'clr'): n += 1; return 'BITS8(%s).b%d = 0;' % (a, BIT(c))
    rules = [
        (ACC + r'\s*=\s*IO8\(\1\)\s*\|\s*' + NUM + r'\s*;', lambda m: to_set(m.group(1), int(m.group(2), 0))),
        (ACC + r'\s*\|=\s*' + NUM + r'\s*;',                     lambda m: to_set(m.group(1), int(m.group(2), 0))),
        (ACC + r'\s*=\s*IO8\(\1\)\s*&\s*' + NUM + r'\s*;',   lambda m: to_clr(m.group(1), int(m.group(2), 0))),
        (ACC + r'\s*&=\s*' + NUM + r'\s*;',                       lambda m: to_clr(m.group(1), int(m.group(2), 0))),
        (ACC + r'\s*&=\s*~\s*\(?\s*' + NUM + r'\s*\)?\s*;',  lambda m: to_clr(m.group(1), 0xff ^ (int(m.group(2), 0) & 0xff))),
    ]
    for pat, f in rules:
        t = re.sub(pat, lambda m: f(m) or m.group(0), t)
    # V = IO8(A);  IO8(A) = V | M;  (or & M)  where V is dead afterwards
    pat = re.compile(r'(\w+) = ' + ACC + r';\n\s*IO8\(\2\) = \1 ([|&]) ' + NUM + r';')
    pos = 0
    while True:
        m = pat.search(t, pos)
        if not m: break
        v, a, op, k = m.group(1), m.group(2), m.group(3), int(m.group(4), 0)
        new = None
        if var_dead_after(t[m.end():], v):
            new = to_set(a, k) if op == '|' else to_clr(a, k)
        if new:
            t = t[:m.start()] + new + t[m.end():]; pos = m.start() + len(new)
        else:
            pos = m.end()
    def tst(m):
        nonlocal n
        a, v, rel = m.group(1), int(m.group(2), 0), m.group(3)
        if ONE(v) and v < 0x100 and ok(a, v, 'tst'): n += 1; return '(BITS8(%s).b%d %s 0)' % (a, BIT(v), rel)
        return m.group(0)
    t = re.sub(r'\(' + ACC + r'\s*&\s*' + NUM + r'\)\s*(!=|==)\s*0\b', tst, t)
    return t, n

def main():
    apply = '--apply' in sys.argv
    files = [a for a in sys.argv[1:] if a.endswith('.c')] or sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')))
    fn = functions(); total = files_changed = 0
    for p in files:
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @', t)
        if not m or m.group(1) not in fn or 'IO8(' not in t: continue
        lo, hi = fn[m.group(1)]
        ops = stock_bitops(lo, hi)
        if not ops: continue
        new, n = rewrite(t, ops)
        if n:
            total += n; files_changed += 1
            if '#include "bits8.h"' not in new:
                new = new.replace('#include "funcs.h"', '#include "funcs.h"\n#include "bits8.h"', 1)
            if apply: open(p, 'w').write(new)
    print('%d single-bit sites in %d files rewritten to bit instructions%s' % (total, files_changed, ' (applied)' if apply else ''))

if __name__ == '__main__':
    main()
