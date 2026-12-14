#!/usr/bin/env python3
"""check_io_constants.py -- constant stores to direct-addressed I/O registers: width AND value vs stock.

Stock writes most I/O registers as `ldi #K,rX ; mov rX,r13 ; dmov{,h,b} r13,@A`. Ghidra types each register
by the first access it sees and truncates the constant to that type: stock's `dmovh 0x10b2,@0x62` became
`DAT_00000062 = 0xb2;`, 0x3000 became 0, 0x8223 became 0x23. Widening the declaration cannot recover the lost
bits, so this compares the VALUE and WIDTH of every such store in a function's stock code with the C
assignment to that address in the same function, and with --apply rewrites a mismatch as an explicit
IO8/IO16/IO32 (bits8.h) store of stock's constant.

  K10D_TREE=companion python3 scripts/check_io_constants.py [--apply]

A C assignment is matched by address only when the function assigns that register exactly as many times as
stock does, so the k-th C store pairs with the k-th stock store; anything else is listed for a look by hand.
"""
import collections, glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

W = {'dmov': 32, 'dmovh': 16, 'dmovb': 8}
BITOPS = set()
MAC = {8: 'IO8', 16: 'IO16', 32: 'IO32'}

def starts():
    s = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, 'data', FUNCS_TSV)) if not l.startswith('#')})
    return s

def stock_stores(va, end):
    """[(addr, width, const)] in order: constant stores through dmov*; also sets BITOPS to the addresses the
    function bit-operates on (borl/bandl/... @ri), which Ghidra folds into the store's constant"""
    out = []; R = {}; pc = va; BITOPS.clear()
    while pc < end:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        k, _, _, _ = frdis.flow(pc)
        op = t.split(None, 1)[0]; base = op.split(':')[0]
        ops = [x.strip() for x in t.split(None, 1)[1].split(',')] if ' ' in t else []
        if base == 'ldi' and len(ops) == 2:
            m = re.match(r'#(-?0x[0-9a-f]+|-?\d+)', ops[0]); R[ops[1]] = int(m.group(1), 0) & 0xffffffff if m else None
        elif base == 'mov' and len(ops) == 2:
            R[ops[1]] = R.get(ops[0])
        elif base in W and len(ops) == 2 and ops[1].startswith('@0x'):
            if R.get(ops[0]) is not None:
                out.append((int(ops[1][1:], 16), W[base], R[ops[0]] & ((1 << W[base]) - 1)))
        elif base in ('borl', 'borh', 'bandl', 'bandh', 'beorl', 'beorh') and len(ops) == 2 and ops[1].startswith('@r'):
            if R.get(ops[1][1:]) is not None: BITOPS.add(R[ops[1][1:]])
        elif base in ('call', 'jmp', 'ret', 'reti'):
            R = {}
        elif ops and re.fullmatch(r'r\d+', ops[-1]) and base not in ('stb', 'sth', 'st', 'cmp', 'btstl', 'btsth'):
            R.pop(ops[-1], None)
        if k in ('ret', 'jmp') and pc + L >= end: break
        pc += L
    return out

def main():
    apply = '--apply' in sys.argv
    S = starts(); nxt = {a: b for a, b in zip(S, S[1:])}
    fixed = bad = unmatched = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not m: continue
        va = int(m.group(2), 16)
        st = [s for s in stock_stores(va, nxt.get(va, va + 0x400)) if s[0] < 0x1000]
        if not st: continue
        by = collections.defaultdict(list)
        for a, w, k in st: by[a].append((w, k))
        new = t; changed = False
        for a, lst in by.items():
            if a in BITOPS or any(a <= x < a + 4 for x in BITOPS):
                if re.search(r'_?DAT_%08x\s*=' % a, new): unmatched += 1; print('  by hand: %s 0x%03x: stock also bit-operates on it' % (os.path.basename(p), a))
                continue
            pat = re.compile(r'^(\s*)(_?DAT_%08x)\s*=\s*([^;]+);' % a, re.M)
            cs = list(pat.finditer(new))
            if len(cs) != len(lst):
                if cs: unmatched += 1; print('  by hand: %s 0x%03x: %d C stores, %d stock' % (os.path.basename(p), a, len(cs), len(lst)))
                continue
            for mm, (w, k) in reversed(list(zip(cs, lst))):
                rhs = mm.group(3).strip()
                try: cv = int(re.sub(r'^\(\w+\)', '', rhs).rstrip('uUlL'), 0)
                except ValueError: continue          # not a constant in C: stock's constant came from elsewhere
                decl = re.search(r'extern\s+(?:volatile\s+)?(\w+)\s+%s\s*;' % mm.group(2), GLOB)
                dw = {'uint8_t': 8, 'byte': 8, 'char': 8, 'undefined1': 8, 'uint16_t': 16, 'short': 16, 'ushort': 16,
                      'uint32_t': 32, 'int': 32, 'uint': 32}.get(decl.group(1) if decl else '', 0)
                if cv == k and dw == w: continue
                bad += 1
                print('  %-46s 0x%03x  C %s=0x%x (%s-bit decl)  stock %d-bit 0x%x' % (os.path.basename(p), a, mm.group(2), cv, dw or '?', w, k))
                if apply:
                    new = new[:mm.start()] + '%s%s(0x%x) = 0x%x;' % (mm.group(1), MAC[w], a, k) + new[mm.end():]; changed = True
                    # stock's ONE wide store that Ghidra split into byte stores: drop the sibling byte stores
                    # whose byte matches stock's constant (and that stock does not store on their own)
                    for off in range(1, w // 8):
                        sb = a + off
                        if sb in by: continue
                        sib = re.compile(r'^\s*_?DAT_%08x\s*=\s*([^;]+);\n' % sb, re.M)
                        ms = list(sib.finditer(new))
                        byte = (k >> (8 * (w // 8 - 1 - off))) & 0xff
                        try: ok = len(ms) == 1 and int(ms[0].group(1).strip().rstrip('uU'), 0) == byte
                        except ValueError: ok = False
                        if ok:
                            new = new[:ms[0].start()] + new[ms[0].end():]
                            print('      dropped split byte store 0x%03x = 0x%x (part of stock 0x%x)' % (sb, byte, k))
        if changed:
            if 'bits8.h' not in new:
                new = new.replace('#include "funcs.h"\n', '#include "funcs.h"\n#include "bits8.h"\n', 1)
            open(p, 'w').write(new); fixed += 1
    print('%d constant I/O stores differ from stock (%d files rewritten); %d registers to match by hand' % (bad, fixed, unmatched))
    return 1 if bad else 0

GLOB = open(os.path.join(ROOT, TREE, 'include', 'globals.h'), errors='replace').read()
if __name__ == '__main__':
    sys.exit(main())
