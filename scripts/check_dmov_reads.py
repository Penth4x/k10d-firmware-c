#!/usr/bin/env python3
"""check_dmov_reads.py -- direct-addressed I/O READS that Ghidra resolved to the wrong address.

Ghidra's FR model treats `dmovb @A,R13` (and `dmovh @A,R13`) as a 32-bit load at A truncated to its low byte
(halfword). In the C that comes out two ways, both reading the wrong byte on this big-endian CPU:
  (a) the location named A+3 (A+2):  stock `dmovb @0x2,R13` -> C `DAT_00000005`
  (b) a 32-bit read at A, cast down: stock `dmovb @0xfe,R13` -> C `(byte)_DAT_000000fe` (fcc: the byte at 0x101)
For every such read in a function's stock code, this rewrites the matching C READS (never an assignment target)
to IO8(A) / IO16(A) -- only when stock itself does not access A+3 (A+2) in that function.

  K10D_TREE=companion python3 scripts/check_dmov_reads.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
from k10d_tree import TREE, FUNCS_TSV
import frdis

def stock_access(va, end):
    """(reads {A: width} via dmovb/dmovh @A,Rn;  every address the function touches, any form)"""
    reads, touched = {}, set(); R = {}; pc = va
    while pc < end:
        try: t, L = frdis.dis1(pc)
        except Exception: break
        k, _, _, _ = frdis.flow(pc)
        op = t.split(None, 1)[0].split(':')[0]
        ops = [x.strip() for x in t.split(None, 1)[1].split(',')] if ' ' in t else []
        if op in ('dmovb', 'dmovh', 'dmov') and len(ops) == 2:
            w = {'dmovb': 8, 'dmovh': 16, 'dmov': 32}[op]
            if ops[0].startswith('@0x'):
                a = int(ops[0][1:], 16); touched.add(a)
                if w < 32: reads[a] = w
            elif ops[1].startswith('@0x'):
                touched.add(int(ops[1][1:], 16))
        elif op == 'ldi' and len(ops) == 2:
            m = re.match(r'#(0x[0-9a-f]+|\d+)', ops[0])
            if m: R[ops[1]] = int(m.group(1), 0)
        else:
            # an immediate counts as an access only where stock uses it as an address (@rN / @(rN,..))
            for o in ops:
                mm = re.match(r'@\(?(r\d+)', o)
                if mm and mm.group(1) in R: touched.add(R[mm.group(1)])
        if k in ('ret', 'jmp') and pc + L >= end: break
        pc += L
    return reads, touched

def main():
    apply = '--apply' in sys.argv
    S = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, 'data', FUNCS_TSV)) if not l.startswith('#')})
    nxt = {a: b for a, b in zip(S, S[1:])}
    nfix = nfiles = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:600])
        if not m: continue
        va = int(m.group(2), 16)
        reads, touched = stock_access(va, nxt.get(va, va + 0x400))
        if not reads: continue
        i = t.find('{'); head, body = t[:i], t[i:]
        new = body; hits = []
        for a, w in sorted(reads.items()):
            off = 3 if w == 8 else 2
            mac = 'IO8' if w == 8 else 'IO16'
            casts = r'(?:byte|char|uchar|uint8_t|undefined1)' if w == 8 else r'(?:short|ushort|uint16_t|int16_t|undefined2)'
            # (b) a cast-down read of the 32-bit location at A
            pb = re.compile(r'\(\s*%s\s*\)\s*_?DAT_%08x\b' % (casts, a))
            if pb.search(new):
                hits.append('(%s)_DAT_%08x -> %s(0x%x)' % (casts.split('|')[0].strip('(?:'), a, mac, a))
                new = pb.sub('%s(0x%x)' % (mac, a), new)
            # (a) the A+off location, read (not assigned), when stock does not touch A+off here
            b = a + off
            if b in touched:
                if re.search(r'\b_?DAT_%08x\b' % b, new):
                    print('  by hand: %-38s stock reads 0x%x AND accesses 0x%x itself; the C\'s DAT_%08x mixes both' % (os.path.basename(p), a, b, b))
                continue
            pa = re.compile(r'\b_?DAT_%08x\b(?!\s*=[^=])' % b)
            if pa.search(new):
                hits.append('DAT_%08x -> %s(0x%x)' % (b, mac, a))
                new = pa.sub('%s(0x%x)' % (mac, a), new)
        if hits:
            nfix += len(hits); nfiles += 1
            print('  %-46s %s' % (os.path.basename(p), '; '.join(hits)))
            if apply:
                if 'bits8.h' not in head: head = head.replace('#include "funcs.h"\n', '#include "funcs.h"\n#include "bits8.h"\n', 1)
                open(p, 'w').write(head + new)
    print('%d wrong-address I/O reads in %d files%s' % (nfix, nfiles, ' (rewritten)' if apply else ''))

if __name__ == '__main__':
    main()
