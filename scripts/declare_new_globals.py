#!/usr/bin/env python3
"""declare_new_globals.py -- declare the absolute globals (DAT_<addr>, _DAT_<addr>) that recovered functions use
and the tree has never declared, so they compile: an extern in cpu/include/globals.h and an .EQU in
cpu/gen/syms.asm (the existing format; the linker resolves them to their address).

The declared type matters for hardware registers (a 16-bit register must be accessed 16 bits wide), so it is
taken from STOCK: in the using function's stock code, the first load/store through the register that was
loaded with the address (ld/st = 32, lduh/sth = 16, ldub/stb = 8). Addresses >= 0x40000000 (MMIO) are
declared volatile. Undecidable widths default to the widest the alignment allows (32 / 16 / 8) and are listed.
Input: cpu/out/permfail.txt from a failed build (E4020B 'identifier "X" is undefined').
DRY RUN unless --apply.
"""
import bisect, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

GLOBALS = os.path.join(ROOT, TREE, 'include', 'globals.h')
# the main tree assigns global addresses in cpu/gen/syms.asm; the companion tree has none -- its
# globals are named for their address (DAT_0003c5a0), and syms_text() derives the same .EQU lines
SYMS = os.path.join(ROOT, TREE, 'gen', 'syms.asm')
STARTS = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, 'data', FUNCS_TSV))
                 if not l.startswith('#')})
TYPES = {8: 'uint8_t', 16: 'uint16_t', 32: 'uint32_t'}

def widths_in_stock(fn_va):
    """{effective address: access width} for every load/store in the function's stock code whose address
    is a constant: registers are tracked through ldi / mov / addn / add / add2 (straight-line; branch
    targets forget nothing, calls forget the scratch registers)"""
    k = bisect.bisect_right(STARTS, fn_va)
    hi = STARTS[k] if k < len(STARTS) else fn_va + 0x1000
    pc = fn_va; R = {}; out = {}
    pending = 0          # a :d transfer's delay slot runs before it ('ret:d ; sth r0,@r1' -- the leaf setter shape)
    W = {'ld': 32, 'st': 32, 'lduh': 16, 'sth': 16, 'ldub': 8, 'stb': 8}
    def val(x):
        x = x.strip()
        if x in R: return R[x]
        m = re.fullmatch(r'#(-?0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?', x)
        return int(m.group(1), 0) if m else None
    while pc < hi:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        op = t.split(None, 1)[0]; ops = [x.strip() for x in re.split(r',(?![^()]*\))', t.split(None, 1)[1])] if ' ' in t else []
        base = op.split(':')[0]
        if base in W and ops:
            mem = ops[1] if base.startswith('st') else ops[0]
            m1 = re.fullmatch(r'@(r\d+)\+?', mem); m2 = re.fullmatch(r'@\((r\d+),(r\d+)\)', mem)
            ea = None
            if m1 and m1.group(1) in R: ea = R[m1.group(1)]
            elif m2 and m2.group(1) in R and m2.group(2) in R: ea = (R[m2.group(1)] + R[m2.group(2)]) & 0xffffffff
            if ea is not None: out.setdefault(ea, W[base])
            if base.startswith('ld') and len(ops) > 1: R.pop(ops[-1], None)
        elif base == 'ldi' and len(ops) == 2:
            v = val(ops[0]); R[ops[1]] = (v & 0xffffffff) if v is not None else None
            if R[ops[1]] is None: R.pop(ops[1])
        elif base == 'mov' and len(ops) == 2:
            if ops[0] in R: R[ops[1]] = R[ops[0]]
            else: R.pop(ops[1], None)
        elif base in ('addn', 'add', 'add2', 'addn2') and len(ops) == 2:
            a_ = val(ops[0])
            if a_ is not None and ops[1] in R: R[ops[1]] = (R[ops[1]] + a_) & 0xffffffff
            else: R.pop(ops[1], None)
        elif base in ('call', 'jmp', 'ret', 'reti', 'int'):
            if op.endswith(':d'): pending = 2
            else:
                for r in ['r%d' % i for i in range(8)] + ['r12', 'r13']: R.pop(r, None)
        elif ops and re.fullmatch(r'r\d+', ops[-1]) and not base.startswith(('st', 'cmp', 'btst', 'b')):
            R.pop(ops[-1], None)
        pc += L
        if pending:
            pending -= 1
            if pending == 0:
                for r in ['r%d' % i for i in range(8)] + ['r12', 'r13']: R.pop(r, None)
    return out

_WCACHE = {}
def width_in_stock(fn_va, addr):
    if fn_va not in _WCACHE: _WCACHE[fn_va] = widths_in_stock(fn_va)
    return _WCACHE[fn_va].get(addr)

def main():
    apply = '--apply' in sys.argv
    pf = os.path.join(ROOT, 'cpu', 'out', 'permfail.txt')
    need = {}                                      # name -> (addr, function file)
    for line in open(pf):
        fn, msg = line.rstrip('\n').split('\t')[:2]
        m = re.search(r'identifier "(_?DAT_([0-9a-f]{8}))" is undefined', msg)
        if m: need.setdefault(m.group(1), (int(m.group(2), 16), fn))
    # a failed compile stops at the first undefined name: collect every one in those files
    for fn in {v[1] for v in need.values()}:
        p = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', fn + '.c'))
        if not p: continue
        for m in re.finditer(r'\b(_?DAT_([0-9a-f]{8}))\b', open(p[0]).read()):
            need.setdefault(m.group(1), (int(m.group(2), 16), fn))
    g = open(GLOBALS).read(); s = open(SYMS).read()
    decl, syms, unknown = [], [], []
    for name, (addr, fn) in sorted(need.items()):
        if re.search(r'\b%s\s*;' % re.escape(name), g): continue
        p = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', fn + '.c'))
        fva = int(re.search(r'@k10d \w+ @ 0x([0-9a-f]+)', open(p[0]).read(2000)).group(1), 16) if p else None
        w = width_in_stock(fva, addr) if fva else None
        if w is None:
            unknown.append(name); w = 32 if addr % 4 == 0 else (16 if addr % 2 == 0 else 8)
        vol = 'volatile ' if addr >= 0x40000000 else ''
        decl.append('extern %s%s %s;' % (vol, TYPES[w], name))
        if ('\n%s\t.EQU' % ('_' + name)) not in s:
            syms.append('\t.GLOBAL\t_%s\n_%s\t.EQU\t0x%08x\n' % (name, name, addr))
    print('%d globals to declare (%d with width from stock, %d defaulted to 32: %s)'
          % (len(decl), len(decl) - len(unknown), len(unknown), ', '.join(unknown)[:200]))
    if apply and decl:
        i = g.rfind('#endif')
        g = g[:i] + '/* absolute globals of recovered functions (declare_new_globals.py; width from stock) */\n' + \
            '\n'.join(decl) + '\n' + g[i:]
        open(GLOBALS, 'w').write(g)
        s = open(SYMS).read()           # insert before the assembler's .END (anything after it is ignored)
        k = s.rfind('\t.END')
        s = (s[:k] + ''.join(syms) + s[k:]) if k >= 0 else s + ''.join(syms)
        open(SYMS, 'w').write(s)

if __name__ == '__main__':
    main()
