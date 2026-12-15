#!/usr/bin/env python3
"""stock_extents.py -- the bytes each stock function really covers, by following its control flow.

The catalog's ranges (data/stock_functions.tsv) are Ghidra's function bodies, and some are cut short:
populate_sequential_config_tables is catalogued as 1138 bytes but its code runs on for ~8.6 KB, which
the catalog leaves as a gap. chunk_layout.py treats gaps as data islands, so a short body both hides
code and understates a chunk's room.

From each entry, follow the code: fall through, both ways of a conditional branch, the target of a
direct branch, the delay slot of a delayed one; stop at RET/RETI and at JMP @Ri / indirect branches
(switch tables: their targets are not followed). CALLs continue after the call.

  K10D_TREE=cpu python3 scripts/stock_extents.py report        coverage vs the catalog
  K10D_TREE=cpu python3 scripts/stock_extents.py write         data/<tree>_code_extents.tsv: merged code ranges
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
TREE = os.environ.get('K10D_TREE', 'cpu')
if TREE == 'companion': os.environ.setdefault('K10D_BASE', '-0x740000')
import frdis, chunk_layout as cl

def follow(entry, lo, hi, limit=0x20000):
    seen = {}; slots = {}; todo = [entry]; bound = None   # a switch's bound check sits before the branch to it
    while todo:
        pc = todo.pop(); regs = {}; tables = {}
        while lo <= pc <= hi and pc not in seen and len(seen) < limit:
            try:
                t, L = frdis.dis1(pc)
            except Exception:
                break
            seen[pc] = L
            op = t.split()[0]
            m = re.search(r'0x([0-9a-f]+)$', t)
            delayed = op.endswith(':d')
            def slot():
                if delayed:
                    try: slots[pc + L] = frdis.dis1(pc + L)[1]   # executed, but not a visited start point
                    except Exception: pass
            if op.startswith(('ret', 'reti')):
                slot(); break
            lm = re.match(r'ldi:(?:8|20|32) #(0x[0-9a-f]+|-?\d+)(?: <[^>]*>)?,(r\d+)$', t)
            if lm:
                regs[lm.group(2)] = int(lm.group(1), 0) & 0xffffffff
            elif re.search(r',(r\d+)$', t):
                regs.pop(re.search(r',(r\d+)$', t).group(1), None)
            cm = re.match(r'cmp #(\d+|0x[0-9a-f]+),(r\d+)$', t) or re.match(r'cmp (r\d+),(r\d+)$', t)
            if cm:
                v = cm.group(1)
                bound = int(v, 0) if not v.startswith('r') else regs.get(v)
            tm = re.match(r'ld @\((r\d+),(r\d+)\),(r\d+)$', t)
            if tm and tm.group(1) in regs:
                tables[tm.group(3)] = regs[tm.group(1)]
            jm = re.match(r'jmp(?::d)? @(r\d+)$', t)
            if jm and jm.group(1) in tables:      # switch: LDI #table,Rt; LD @(Rt,Ri),Rj; JMP @Rj
                tb = tables[jm.group(1)]
                if bound is not None and 0 < bound <= 1024:
                    for i in range(bound + 1):
                        try: e = frdis.r32(tb + 4 * i)
                        except Exception: break
                        if lo <= e <= hi and e % 2 == 0: todo.append(e)
                else:                             # no bound found: entries while they look like targets near here
                    for i in range(512):
                        try: e = frdis.r32(tb + 4 * i)
                        except Exception: break
                        if not (lo <= e <= hi and e % 2 == 0 and abs(e - entry) < 0x10000): break
                        todo.append(e)
                slot(); break
            if jm and jm.group(1) in regs:        # LDI #const,Ri; JMP @Ri: the compiler's long branch
                todo.append(regs[jm.group(1)]); slot(); break
            if op.startswith('jmp') or (op.startswith('b') and '@' in t and not op.startswith(('band', 'bor', 'beor', 'btst'))):
                slot(); break
            if op.startswith(('bra',)) and m:
                todo.append(int(m.group(1), 16))
                slot(); break
            if op.startswith('b') and m and not op.startswith(('band', 'bor', 'beor', 'btst')):
                todo.append(int(m.group(1), 16))
            pc += L
    for a, L in slots.items(): seen.setdefault(a, L)
    return seen

def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'report'
    fns = cl.stock_functions(TREE)
    covered = set()
    for name, lo, hi, pre in cl.CHUNKS[TREE]:
        for a, b, n in fns:
            if lo <= a <= hi:
                for pc, L in follow(a, lo, hi).items():
                    covered.update(range(pc, pc + L))
    cat = set()
    for a, b, n in fns: cat.update(range(a, b + 1))
    for name, lo, hi, pre in cl.CHUNKS[TREE]:
        w = set(range(lo, hi + 1))
        c = covered & w; k = cat & w
        print('%-6s window %8d  catalog code %8d  flow-reached %8d  reached but not catalogued %7d  catalogued not reached %7d'
              % (name, len(w), len(k), len(c), len(c - k), len(k - c)))
    if cmd == 'write':
        allc = sorted(covered | cat)
        out = os.path.join(HERE, 'data', '%s_code_extents.tsv' % TREE)
        with open(out, 'w') as f:
            f.write('# code byte ranges: catalog bodies + bytes reached by control flow from catalog entries (stock_extents.py)\n')
            s = p = None
            for x in allc:
                if s is None: s = p = x
                elif x == p + 1: p = x
                else: f.write('%08x\t%08x\n' % (s, p)); s = p = x
            if s is not None: f.write('%08x\t%08x\n' % (s, p))
        print('wrote', out)

if __name__ == '__main__':
    main()
