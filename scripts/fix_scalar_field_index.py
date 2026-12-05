#!/usr/bin/env python3
"""fix_scalar_field_index.py — Ghidra's `(&p->field_0xN)[i]` becomes defined C.

Ghidra writes a strided walk over a struct as indexing off the address of ONE scalar field:
    (&param_1->field_0xc)[iVar2] = 0;
Indexing past a scalar object is undefined behaviour. fcc compiles it literally; gcc -O2 may assume
the index is 0 or the loop cannot run past the object and rewrites the loop. In
cls_105b9400_new the GNU build's loop ran for thousands of iterations and zeroed the interrupt
control registers (no irq63, no task ever dispatched).

Rewritten as byte arithmetic on the OBJECT pointer, which stays inside the object and keeps the
field's element type:
    ((uint8_t *)((uint8_t *)param_1 + 0xc))[iVar2] = 0;
The element type comes from the field's declaration in structs.h (the struct type of p is taken
from p's declaration in the function: parameter or local).
  fix_scalar_field_index.py [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def struct_fields():
    out = {}; cur = None
    for l in open(os.path.join(ROOT, 'cpu', 'include', 'structs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'typedef struct (\w+) \{', l)
        if m: cur = out.setdefault(m.group(1), {}); continue
        if l.startswith('}'): cur = None; continue
        if cur is not None:
            f = re.match(r'\s+([\w ]+?\s*\**)\s*(field_0x[0-9a-f]+)\s*;', l)
            if f: cur[f.group(2)] = f.group(1).strip()
    return out

IDX = re.compile(r'\(&([A-Za-z_]\w*)->(field_0x([0-9a-f]+))\)\[')

def main():
    apply = '--apply' in sys.argv
    S = struct_fields(); nfix = 0; skipped = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if not IDX.search(t): continue
        def rep(m):
            var, fld, off = m.group(1), m.group(2), m.group(3)
            d = re.search(r'\b(cls_\w+|\w+_t|struct \w+)\s*\*\s*%s\b' % re.escape(var), t)
            st = d.group(1).replace('struct ', '') if d else None
            ty = S.get(st, {}).get(fld)
            if not ty:
                skipped.append('%s: %s->%s (struct %s)' % (os.path.basename(p), var, fld, st)); return m.group(0)
            return '((%s *)((uint8_t *)%s + 0x%s))[' % (ty, var, off)
        t2, n = IDX.subn(rep, t)
        t2 = t2  # skipped sites are left unchanged by rep
        changed = sum(1 for _ in IDX.finditer(t)) - sum(1 for _ in IDX.finditer(t2))
        if changed:
            nfix += changed
            if apply: open(p, 'w', encoding='utf-8').write(t2)
    for s in skipped: print('  SKIP ' + s)
    print('fix_scalar_field_index: %d site(s) rewritten, %d skipped%s' % (nfix, len(skipped), '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
