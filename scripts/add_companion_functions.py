#!/usr/bin/env python3
"""add_companion_functions.py -- bring newly created Ghidra functions into the companion tree.

Stock's flash code-pointer tables point at handler stubs Ghidra had never made into functions, so the
recompiled companion called STOCK code through them (the qemu guard, once it actually ran, showed it).
FixBoundaries.java created a function at each target and decompiled it; this adds each one to the tree:

  - companion/src/998_table_handlers/<name>.c: the standard @k10d header and the decompiled body, converted
    exactly as regen_companion_from_ghidra.py converts (callee names, IOn() at stock widths, interrupt state);
  - its prototype appended to companion/include/funcs.h;
  - a row in scripts/data/companion_functions.tsv (body_end recomputed for every row: next start - 1).

  K10D_TREE=companion python3 scripts/add_companion_functions.py <decompile dir> <hex,hex,...> [--apply]
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import regen_companion_from_ghidra as R

TSV = os.path.join(HERE, 'data', 'companion_functions.tsv')
DST = os.path.join(ROOT, 'companion', 'src', os.environ.get('ADD_DST', '998_table_handlers'))
FH = os.path.join(ROOT, 'companion', 'include', 'funcs.h')

def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]; apply = '--apply' in sys.argv
    src, vas = a[0], [int(x, 16) for x in a[1].split(',') if x]
    head = []; rows = {}
    for l in open(TSV):
        if l.startswith('#'): head.append(l); continue
        f = l.rstrip('\n').split('\t'); rows[int(f[0], 16)] = f[3]
    fh = open(FH).read(); add_proto = []; made = 0
    for va in vas:
        if va in rows: continue
        p = os.path.join(src, '0x%x.c' % va)
        if not os.path.exists(p): print('  no decompile for 0x%x' % va); continue
        t = open(p, errors='replace').read()
        m = re.search(r'^([^\n(]*?)\b([\w:]+)\s*\(([^)]*)\)\s*\n\s*\{', t, re.M)
        if not m: print('  no signature in 0x%x' % va); continue
        # always FUN_<va>: Ghidra may call a table target by its switch-case label (switchD_x::caseD_5)
        ret, name, params = m.group(1).strip(), 'FUN_%08x' % va, m.group(3).strip() or 'void'
        body = R.convert(t[t.index('{', m.start()):], va).rstrip() + '\n'
        sig = '%s %s(%s)' % (ret, name, params)
        out = ('/* @k10d %s @ 0x%08x\n * name: ghidra (handler reached through a stock code-pointer table; function created '
               'd349, FixBoundaries.java)\n * @end */\n#include "frv_intrinsics.h"\n#include "globals.h"\n#include "funcs.h"\n'
               '#include "bits8.h"\n\n%s\n' % (name, va, sig)) + body
        rows[va] = name; made += 1
        if not re.search(r'\b%s\s*\(' % name, fh): add_proto.append(sig + ';')
        if apply:
            os.makedirs(DST, exist_ok=True); open(os.path.join(DST, name + '.c'), 'w').write(out)
    starts = sorted(rows)
    lines = head + ['%08x\t%08x\t%08x\t%s\n' % (s, s, (starts[i + 1] - 1) if i + 1 < len(starts) else 0xfffff, rows[s]) for i, s in enumerate(starts)]
    if apply:
        open(TSV, 'w').write(''.join(lines))
        if add_proto:
            fh = fh.rstrip()
            i = fh.rfind('#endif')
            fh = fh[:i] + '/* handlers reached through stock code-pointer tables (d349) */\n' + '\n'.join(add_proto) + '\n' + fh[i:] + '\n'
            open(FH, 'w').write(fh)
    print('%d functions added%s (%d prototypes)' % (made, '' if apply else ' (dry run)', len(add_proto)))

if __name__ == '__main__':
    main()
