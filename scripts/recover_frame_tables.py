#!/usr/bin/env python3
"""recover_frame_tables.py -- restore lookup tables the decompiler dropped from a function's frame.

Pattern (get_setting_option_value & co.): each branch stores a few constants into frame slots
(`ldi:32 #C,rX ; st rX,@(r14,-N)`), sets cVar4 = the branch's base offset and iVar = an index, and the
shared exit reads `*(FP + cVar4 + idx*4)`. Ghidra dropped the stores as dead, so the C reads
`((uint8_t *)stk_frame + 0x0) + (int)cVar4 + iVar*4` -- off a 2-word local standing in for FP -- and
returns whatever is on the stack.

Every slot holds one constant for the whole function (checked: a slot stored with two different
values makes the function a hand fix), so a single `static const` table indexed by frame offset is
equivalent for every in-range index. An out-of-range index (the "not found" value 0xff) reads the
caller's frame in stock -- an unpredictable value; here it yields 0.

Usage: recover_frame_tables.py <function> [...] [--apply] [--root REPO]
"""
import argparse, glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import frdis

READ = re.compile(r'\*\(uint32_t \*\)\(\(\(uint8_t \*\)stk_frame \+ 0x0\) \+ \(int\)(\w+) \+ (\w+) \* 4\)')


def stock_table(addr, limit=0x1000):
    """{fp_offset: constant} from the stock function's frame stores, or raises on a conflict"""
    pc, end, regs, tbl = addr, addr + limit, {}, {}
    while pc < end:
        t, sz = frdis.dis1(pc)
        m = re.match(r'ldi:(?:8|20|32) #(0x[0-9a-f]+)(?: <[^>]*>)?,r(\d+)$', t)
        if m:
            regs[int(m.group(2))] = int(m.group(1), 16)
        else:
            m = re.match(r'st r(\d+),@\(r14,(-\d+)\)$', t)
            if m and int(m.group(1)) in regs:
                off, v = int(m.group(2)), regs[int(m.group(1))]
                if off in tbl and tbl[off] != v:
                    raise ValueError('slot FP%d stored with 0x%x and 0x%x' % (off, tbl[off], v))
                tbl[off] = v
            d = re.match(r'(?:mov|ld\w*|addn?2?|sub\w*|lsl\w*|lsr\w*|asr\w*|and|or|eor|ext\w*) .*,r(\d+)$', t)
            if d:
                regs.pop(int(d.group(1)), None)
            if t == 'ret':
                break
        pc += sz
    return tbl


def patch(src, tbl):
    s = open(src).read()
    m = READ.search(s)
    if not m:
        return None, 'lookup pattern not found'
    lo, hi = min(tbl), max(tbl)
    if any((o - lo) % 4 for o in tbl):
        return None, 'unaligned slot'
    n = (hi - lo) // 4 + 1
    vals = ['0x%08x' % tbl.get(lo + 4 * i, 0) for i in range(n)]
    rows = ',\n'.join('    ' + ', '.join(vals[i:i + 4]) for i in range(0, n, 4))
    table = ('  /* the per-branch constants stock stores into its frame (FP%d .. FP%d) before the shared\n'
             '     lookup *(FP + %s + idx*4); one slot, one value, so a single table is equivalent */\n'
             '  static const uint32_t frame_tbl[%d] = {\n%s\n  };\n' % (lo, hi, m.group(1), n, rows))
    lookup = ('((((int)%s + %s * 4) >= %d && ((int)%s + %s * 4) <= %d) ? '
              'frame_tbl[((int)%s + %s * 4 - (%d)) / 4] : 0)'
              % (m.group(1), m.group(2), lo, m.group(1), m.group(2), hi, m.group(1), m.group(2), lo))
    s = s[:m.start()] + lookup + s[m.end():]          # before the declaration edit shifts offsets
    s = re.sub(r'^\s*uint32_t stk_frame\[2\];[^\n]*\n', lambda _: table, s, count=1, flags=re.M)
    if 'stk_frame' in s:
        return None, 'stk_frame used elsewhere'
    return s, '%d slots FP%d..FP%d' % (len(tbl), lo, hi)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('funcs', nargs='+'); ap.add_argument('--apply', action='store_true')
    ap.add_argument('--root', default=os.path.dirname(HERE))
    a = ap.parse_args()
    for f in a.funcs:
        src = glob.glob(os.path.join(a.root, 'cpu', 'src', '*', f + '.c'))[0]
        addr = int(re.search(r'@ (0x[0-9a-f]+)', open(src).readline()).group(1), 16)
        try:
            tbl = stock_table(addr)
        except ValueError as e:
            print('SKIP %-34s %s' % (f, e)); continue
        new, why = patch(src, tbl)
        print('%s %-34s 0x%08x  %s' % ('FIX ' if new else 'SKIP', f, addr, why))
        if new and a.apply:
            open(src, 'w').write(new)


if __name__ == '__main__':
    main()
