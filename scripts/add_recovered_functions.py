#!/usr/bin/env python3
"""add_recovered_functions.py -- bring freshly decompiled, previously UNCATALOGUED stock functions into the
tree as C, so the candidate stops executing them from the original code region.

Input: a directory of Ghidra decompiles <dir>/0x<va>.c (harness2/decompile_clone.py --out-dir) and the
decompile log (its 'bytes' column gives each function's size). For each function:
  - clean it with emit_tree's per-function passes (as redecomp_merge.py does; never a whole-tree emit);
  - name it by shape when trivial (empty_stub_<va>, return_<k>_stub_<va>), else FUN_<va> for the
    naming grind;
  - write cpu/src/<unit>/<name>.c, the unit being that of the nearest C function at a lower address
    (address-natural), with a @k10d header;
  - add it to scripts/data/stock_functions.tsv (start, end) so traces name it;
  - list its vtable slots in scripts/confirmed_fnptrs.txt: aligned words equal to its address in the
    rodata span whose preceding word is a small this-adjustment (a Cfront {adj, fn} slot), so the
    candidate's tables point at the recompiled function instead of the original code.
Functions already in the tree are skipped. DRY RUN unless --apply.

  add_recovered_functions.py <decompile dir> <decompile log> [--apply]
"""
import bisect, glob, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, '/home/memorai/k10d-re/harness2'); sys.path.insert(0, HERE)
import clean as C, emit_tree as E
import sqlite3
from redecomp_merge import declared_names, normalise, DB

FW = '/home/memorai/k10d-re/FWDC162B.BIN'
RODATA = (0x10540000, 0x10800000)

def tree_functions():
    out = {}
    for f in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')):
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', open(f, errors='replace').read(2000))
        if m: out[int(m.group(2), 16)] = (m.group(1), os.path.basename(os.path.dirname(f)))
    return out

def _cfront_entry(img, o):
    """a Cfront vtable entry {short d; short i; fn} whose fn word is at image offset o: i == 0, small d,
    fn an even code address"""
    if o < 4 or o + 4 > len(img): return False
    d, i = struct.unpack_from('>hh', img, o - 4); f = struct.unpack_from('>I', img, o)[0]
    return i == 0 and -0x1000 < d < 0x1000 and 0x10008000 <= f < 0x10560000 and f % 2 == 0

def vtable_slots(img, va):
    """words equal to va that are a Cfront vtable entry WITH a neighbouring entry (8 bytes before or after):
    a lone code address after a small word is as likely a struct or switch table, and redirecting it would
    send the stock code that reads it into C"""
    out = []
    for o in range(RODATA[0] - 0x10000000, min(RODATA[1] - 0x10000000, len(img) - 4), 4):
        if struct.unpack_from('>I', img, o)[0] != va: continue
        if _cfront_entry(img, o) and (_cfront_entry(img, o - 8) or _cfront_entry(img, o + 8)):
            out.append(0x10000000 + o)
    return out

def main():
    ddir, logf = sys.argv[1], sys.argv[2]; apply = '--apply' in sys.argv
    sizes = {int(m.group(1), 16): int(m.group(2)) for m in
             re.finditer(r'^0x([0-9a-f]+)\s+\S+\s+(\d+) bytes', open(logf).read(), re.M)}
    have = tree_functions(); hv = sorted(have)
    named = C.load_named_map(sqlite3.connect(DB)); names = declared_names()
    sigs = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), errors='replace'):
        m = re.match(r'\s*([\w\s\*]+?)\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if m: sigs[m.group(2)] = (m.group(1).strip(), m.group(3).strip())
    img = open(FW, 'rb').read()
    tsv = os.path.join(HERE, 'data', 'stock_functions.tsv'); fp = os.path.join(HERE, 'confirmed_fnptrs.txt')
    known = {int(l.split()[1], 16) for l in open(tsv) if not l.startswith('#')}
    have_fp = {int(l, 16) for l in open(fp) if l.strip()}
    added = skipped = 0; rows = []; slots_all = []
    pending = []                                 # (va, name, cleaned text, header, out path)
    for p in sorted(glob.glob(os.path.join(ddir, '0x*.c'))):
        va = int(os.path.basename(p)[2:-2], 16)
        if va in have: skipped += 1; continue
        raw = open(p, errors='replace').read()
        t = E.post_clean(C.apply_all(normalise(raw, names), named))
        t, _ = E.pad_short_calls(t, sigs); t, _ = E.cast_pointer_args(t, sigs)
        body = re.sub(r'\s+', ' ', t[t.find('{'):]) if '{' in t else ''
        m = re.fullmatch(r'\{ return (-?(?:0x)?[0-9a-fA-F]+); \} ?', body.strip())
        if re.fullmatch(r'\{ return; \} ?', body.strip()): nm = 'empty_stub_%08x' % va
        elif m: nm = 'return_%s_stub_%08x' % (m.group(1).replace('-', 'minus_'), va)
        else: nm = 'FUN_%08x' % va
        # cleaning may already have named it from the catalog: that name wins
        md = re.search(r'^[\w \t\*]*?\b(\w+)\s*\(', t[:t.find('{')] if '{' in t else t, re.M)
        if md and md.group(1) != 'FUN_%08x' % va and not md.group(1).startswith('FUN_'):
            nm = md.group(1)
        t = re.sub(r'\bFUN_%08x\b' % va, nm, t)
        k = bisect.bisect_right(hv, va) - 1
        prev = have[hv[k]] if k >= 0 else ('?', '000_rtos_kernel')
        unit = prev[1]
        size = sizes.get(va, 2)
        slots = [s for s in vtable_slots(img, va) if s not in have_fp]
        hdr = ('/* @k10d %s @ 0x%08x\n'
               ' * name: %s (Ghidra decompile of a previously uncatalogued stock function; %d bytes)\n'
               ' * unit: %s (address-natural: after %s 0x%08x)\n'
               ' * purpose:\n'
               ' *   Reached from the candidate only through %s; recovered to C so the original code region\n'
               ' *   is no longer executed.\n'
               ' * @end */\n'
               '#include "frv_intrinsics.h"\n#include "globals.h"\n#include "funcs.h"\n'
               % (nm, va, 'by shape' if not nm.startswith('FUN_') else 'Ghidra default (naming grind)', size,
                  unit, prev[0], hv[k] if k >= 0 else 0,
                  ('%d vtable slot%s' % (len(slots), '' if len(slots) == 1 else 's')) if slots else 'indirect calls'))
        out = os.path.join(ROOT, 'cpu', 'src', unit, nm + '.c')
        rows.append((va, nm, unit, size, len(slots)))
        slots_all += slots
        pending.append((va, nm, t, hdr, out, size))
        added += 1
    newname = {va: nm for va, nm, *_ in pending}
    def rename_refs(s):
        s = re.sub(r'\bFUN_([0-9a-f]{8})\b', lambda m: newname.get(int(m.group(1), 16), m.group(0)), s)
        # a call through a cast address of a recovered function becomes a call by name
        return re.sub(r'\(\s*\*\s*\(\s*code\s*\*\s*\)\s*0x([0-9a-fA-F]{8})\s*(?:/\*ROM\*/)?\s*\)',
                      lambda m: newname.get(int(m.group(1), 16), m.group(0)), s)
    protos = []
    for va, nm, txt, hdr, out, size in pending:
        txt = rename_refs(txt)
        m = re.search(r'^([\w\s\*]+?\b%s\s*\([^)]*\))\s*\{' % re.escape(nm), txt, re.M | re.S)
        if m and nm not in sigs: protos.append(re.sub(r'\s+', ' ', m.group(1)).strip() + ';')
        if apply:
            open(out, 'w').write(hdr + txt.lstrip('\n'))
            if va not in known:
                open(tsv, 'a').write('%08x\t%08x\t%08x\t%s\n' % (va, va, va + size - 1, nm))
    # existing C that calls a recovered function through its address
    sites = 0; files = []
    for f in glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')):
        s = open(f, errors='replace').read(); s2 = rename_refs(s)
        if s2 != s:
            sites += sum(1 for _ in re.finditer(r'\(\s*\*\s*\(\s*code\s*\*\s*\)\s*0x', s)) - \
                     sum(1 for _ in re.finditer(r'\(\s*\*\s*\(\s*code\s*\*\s*\)\s*0x', s2))
            files.append(f)
            if apply: open(f, 'w').write(s2)
    if apply and protos:
        fh = os.path.join(ROOT, 'cpu', 'include', 'funcs.h'); h = open(fh).read()
        i = h.rfind('#endif')
        h = h[:i] + '/* recovered from the original code region (add_recovered_functions.py) */\n' + '\n'.join(protos) + '\n' + h[i:]
        open(fh, 'w').write(h)
    print('%d call-by-address sites in %d existing files %s; %d prototypes %s'
          % (sites, len(files), 'rewritten' if apply else 'to rewrite', len(protos), 'added' if apply else 'to add'),
          file=sys.stderr)
    if apply and slots_all:
        open(fp, 'a').write(''.join('0x%08x\n' % s for s in sorted(set(slots_all))))
    for r in rows: print('0x%08x  %-34s %-34s %4d B  %d slots' % r)
    print('%s %d functions (%d already in the tree), %d vtable slots%s'
          % ('added' if apply else 'would add', added, skipped, len(set(slots_all)), '' if apply else '  -- DRY RUN'),
          file=sys.stderr)

if __name__ == '__main__':
    main()
