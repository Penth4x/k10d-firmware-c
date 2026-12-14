#!/usr/bin/env python3
"""fix_indexed_globals.py -- (&NAME)[i] on a global declared wider than stock's element width.

Ghidra writes `(&DAT_x)[i]` for an indexed access whose element is DAT_x's type in Ghidra. Our globals.h gives
a global the width of its direct accesses in stock, and when there is none (an indexed table: the address is
computed) it defaulted to the widest the alignment allows -- so a byte table at an aligned address became
uint32_t and `(&DAT_000fb40c)[1]` read 0xfb410, not 0xfb40d (the companion's link reply length was a byte of
the wrong table entry; the main CPU's CPUCOM then failed).

Only globals with a defaulted declaration (uint32_t/uint16_t) are considered. For every such site the element width is taken from stock: in the function's stock code, the first load/store
that addresses through the register `ldi #ADDR` loaded (following mov copies and add of an index into it, and
r13-relative @(r13,rX) forms; when Ghidra folded a constant index offset into the name, the nearest such base
within 8 bytes). The site becomes `((uintN_t *)&NAME)[i]`. Sites whose stock width equals the
declared width are left alone; sites with no stock evidence are listed, not changed.

  K10D_TREE=companion python3 scripts/fix_indexed_globals.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE
import frdis

WIDTH = {'uint8_t': 1, 'int8_t': 1, 'char': 1, 'byte': 1, 'undefined1': 1, 'uint16_t': 2, 'int16_t': 2, 'short': 2,
         'ushort': 2, 'undefined2': 2, 'uint32_t': 4, 'int32_t': 4, 'int': 4, 'uint': 4, 'undefined4': 4}
DEFAULTED = ('uint32_t', 'uint16_t')     # widths declare_new_globals.py gave when stock could not decide
CTYPE = {1: 'uint8_t', 2: 'uint16_t', 4: 'uint32_t'}
MEMW = {'ldub': 1, 'stb': 1, 'lduh': 2, 'sth': 2, 'ld': 4, 'st': 4}

def function_insns(va, limit=0x1000):
    """the function's instructions, linear from the entry until a return with nothing after it reached"""
    out = []; pc = va; targets = set(); end = va
    while pc < va + limit:
        t, L = frdis.dis1(pc); k, tg, d, _ = frdis.flow(pc)
        out.append((pc, t))
        if tg: targets.add(tg)
        if k in ('ret', 'jmp'):
            nxt = pc + L + (frdis.dis1(pc + L)[1] if d else 0)
            if d: out.append((pc + L, frdis.dis1(pc + L)[0]))
            if not any(x >= nxt for x in targets): break
            pc = nxt; continue
        pc += L
    return out

def element_widths(va):
    """{table address: access width} for addresses loaded with ldi and then used as a memory base"""
    res = {}
    ins = function_insns(va)
    for i, (pc, t) in enumerate(ins):
        m = re.match(r'ldi:(?:20|32) #0x([0-9a-f]+),(r\d+)$', t)
        if not m: continue
        a = int(m.group(1), 16); alias = {m.group(2)}
        for pc2, t2 in ins[i + 1:i + 24]:
            op = t2.split(None, 1)[0]; args = t2.split(None, 1)[1] if ' ' in t2 else ''
            base = op.split(':')[0]
            am = re.search(r'@(\([^)]*\)|r\d+)', args) if base in MEMW else None
            if am and set(re.findall(r'r\d+', am.group(1))) & alias:
                res.setdefault(a, MEMW[base]); break
            mm = re.match(r'mov (r\d+),(r\d+)$', t2)
            if mm and mm.group(1) in alias: alias.add(mm.group(2)); continue
            if mm and mm.group(2) in alias: alias.discard(mm.group(2))
            mw = re.match(r'(?:ldi:\S+|ld\S*) .*,(r\d+)$', t2)
            if mw and mw.group(1) in alias and not t2.startswith('ld @'): alias.discard(mw.group(1))
            if not alias: break
    return res

def main():
    apply = '--apply' in sys.argv
    decl = {}
    for l in open(os.path.join(ROOT, TREE, 'include', 'globals.h')):
        m = re.match(r'extern\s+(?:volatile\s+)?(\w+)\s+(\w+)\s*(\[[^\]]*\])?;', l)
        if m: decl[m.group(2)] = (m.group(1), m.group(3))
    fixed = unknown = same = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        h = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not h or '(&' not in t: continue
        widths = None; new = t; changes = []
        for m in reversed(list(re.finditer(r'\(\s*&(_?DAT_([0-9a-f]+))\s*\)\s*\[', t))):
            name = m.group(1); typ, arr = decl.get(name, (None, None))
            if arr or typ not in DEFAULTED: continue      # Ghidra's own element types are right by construction
            if widths is None: widths = element_widths(int(h.group(2), 16))
            a = int(m.group(2), 16)
            w = widths.get(a)
            if w is None:                                # Ghidra folds a constant index offset into the base
                near = sorted((abs(b - a), b) for b in widths if abs(b - a) <= 8)
                if near: w = widths[near[0][1]]
            if w is None:
                unknown += 1; print('  ?  %-40s %s: no stock access through its address' % (os.path.basename(p), name)); continue
            if w == WIDTH[typ]: same += 1; continue
            new = new[:m.start()] + '((%s *)&%s)[' % (CTYPE[w], name) + new[m.end():]
            changes.append('%s %s->%d' % (name, typ, w))
        if changes:
            fixed += len(changes)
            print('  %-40s %s' % (os.path.basename(p), ', '.join(reversed(changes))))
            if apply: open(p, 'w').write(new)
    print('%d sites re-typed to stock element width%s, %d already right, %d without stock evidence'
          % (fixed, ' (fixed)' if apply else '', same, unknown))

if __name__ == '__main__':
    main()
