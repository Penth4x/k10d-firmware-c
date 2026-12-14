#!/usr/bin/env python3
"""check_asm_forward_arity.py — harvested asm (cpu/gen) that FORWARDS incoming argument registers.

A cpu/gen function that calls (or tail-jumps to) another function without writing rN (N = 4..7) since
entry passes its OWN incoming rN through: its C prototype must declare that parameter, or C callers
pass garbage (call_helper_on_field_at_offset_0x40 forwards r5 to build_three_buffer_struct; funcs.h
declared 1 parameter, t31 #6369). FRN_ARITY sees this only when the path runs; this is static.

For every cpu/gen function: walk the stock code from entry until the first call/jmp (the call:d delay
slot counts as before the call). needed = highest rN the target's prototype takes that was not written
(or any rN the function itself read first). Reported when needed > the function's declared arity.
  check_asm_forward_arity.py [--fix]   (--fix: append uint32_t parameters to funcs.h; C callers then
                                        fail to compile until given the stock value — by design)
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV
FUNCS = os.path.join(ROOT, TREE, 'include', 'funcs.h')

def arity(protos, n):
    m = re.search(r'^[^\n;]*\b%s\s*\(([^)]*)\)\s*;' % re.escape(n), protos, re.M)
    if not m: return None
    a = m.group(1).strip()
    return 0 if a in ('', 'void') else a.count(',') + 1

def scan(va):
    """(registers read before written, registers written, first transfer target or None)"""
    pc, r12, written, reads = va, None, set(), set()
    for _ in range(120):
        ins, L = frdis.dis1(pc); pc += L
        parts = ins.split(None, 1); ops = parts[1] if len(parts) > 1 else ''
        dst = re.search(r',r([4-7])$', ops)
        is_store = parts[0].startswith(('st', 'cmp', 'btst'))
        src_ops = ops if is_store or not dst else ops.rsplit(',', 1)[0]
        for s in re.findall(r'\br([4-7])\b', src_ops):
            if int(s) not in written: reads.add(int(s))
        if dst and not is_store: written.add(int(dst.group(1)))
        m = re.match(r'ldi:32 #0x([0-9a-f]{8})(?: <[^>]*>)?,r12', ins)
        if m: r12 = int(m.group(1), 16)
        if parts[0].startswith(('call', 'jmp')):
            tgt = r12 if '@r12' in ins else (int(re.search(r'0x([0-9a-f]{8})', ins).group(1), 16) if re.search(r'0x([0-9a-f]{8})', ins) else None)
            if ':d' in parts[0]:                        # the delay slot runs first
                d, L2 = frdis.dis1(pc)
                dd = re.search(r',r([4-7])$', d)
                for s in re.findall(r'\br([4-7])\b', d.rsplit(',', 1)[0] if dd else d):
                    if int(s) not in written: reads.add(int(s))
                if dd and not d.startswith(('st', 'cmp', 'btst')): written.add(int(dd.group(1)))
            return reads, written, tgt
        if parts[0].startswith(('ret', 'reti')): return reads, written, None
    return reads, written, None

def main():
    protos = open(FUNCS).read()
    rows = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'gen', '*.asm'))):
        m = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', open(p, errors='replace').read())
        if not m: continue
        name, va = m.group(1), int(m.group(2), 16)
        na = arity(protos, name)
        if na is None: continue
        reads, written, tgt = scan(va)
        need = max(reads) - 3 if reads else 0
        tn = frdis.nm(tgt) if tgt else None
        ta = arity(protos, tn) if tn else None
        if ta:
            fwd = [4 + i for i in range(ta) if (4 + i) not in written]
            if fwd: need = max(need, max(fwd) - 3)
        if need > na: rows.append((name, na, need, tn or '-', ta))
    for r in rows: print('  %-48s declared %d, forwards/reads %d  (first call -> %s/%s)' % r)
    print('check_asm_forward_arity: %d under-declared harvested function(s)' % len(rows))
    if '--fix' in sys.argv and rows:
        for name, na, need, _, _ in rows:
            m = re.search(r'^([^\n;]*\b%s\s*\()([^)]*)(\)\s*;)' % re.escape(name), protos, re.M)
            args = m.group(2).strip()
            cur = [] if args in ('', 'void') else [a.strip() for a in args.split(',')]
            cur += ['uint32_t param_%d' % (i + 1) for i in range(len(cur), need)]
            protos = protos[:m.start()] + m.group(1) + ','.join(cur) + m.group(3) + protos[m.end():]
        open(FUNCS, 'w').write(protos)
        print('funcs.h: %d prototype(s) widened' % len(rows))
    sys.exit(1 if rows else 0)

if __name__ == '__main__':
    main()
