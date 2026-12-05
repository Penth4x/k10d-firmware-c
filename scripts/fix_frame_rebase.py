#!/usr/bin/env python3
"""fix_frame_rebase.py — pointers into stk_frame used with NEGATIVE offsets to reach other locals.

Ghidra names locals by their distance below the entry stack pointer (abStack_20 = entry-0x20) and gave an
untyped slot stack0xfffffff8 (entry-8) the buffer stk_frame. screen_mgr_render: `puVar5 = stk_frame; ...
puVar5[-0x18]` is entry-0x20 = abStack_20[i] — in C it indexes backwards from an unrelated local and reads
arbitrary stack (t23 #73: 0x80 instead of 0xff).

For P = ((uint8_t *)stk_frame + K) [+ X] whose negative accesses (P[-N], P + -N) all land on the START of one
local L (entry offset lo + K + N == L's offset, lo from the stk_frame comment): P is rebased onto L,
`P = (uint8_t *)L + K + N [+ X]` (and the same for every assignment of P from stk_frame), so P[-N] reads
L[X] exactly as stock. Pointers whose negative accesses target several locals or none are reported.
  fix_frame_rebase.py [--apply]
"""
import glob, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DECL = re.compile(r'^[ \t]+[\w ]+?\s*\**\s*(a?[a-z]{1,3}Stack_([0-9a-f]+))\s*(\[[^\]]*\])?\s*;', re.M)

def fix(t):
    m = re.search(r'stk_frame\[\d+\];\s*/\* frame slots Ghidra left untyped \(stack0x([0-9a-f]{8})', t)
    if not m: return t, 0, []
    lo = (1 << 32) - int(m.group(1), 16)                     # entry-lo
    locs = {int(d.group(2), 16): d.group(1) for d in DECL.finditer(t)}
    assigns = list(re.finditer(r'\b(\w+)\s*=\s*\(\(uint8_t \*\)stk_frame \+ (0x[0-9a-f]+|\d+)\)((?:\s*\+\s*[^;]+)?)\s*;', t))
    out, report = t, []
    n = 0
    for P in sorted({a.group(1) for a in assigns}):
        negs = [int(x, 0) for x in re.findall(r'\b%s\s*\[\s*-\s*(0x[0-9a-f]+|\d+)\s*\]' % P, t)]
        negs += [int(x, 0) for x in re.findall(r'\b%s\s*\+\s*-\s*(0x[0-9a-f]+|\d+)' % P, t)]
        if not negs: continue
        ks = {int(a.group(2), 0) for a in assigns if a.group(1) == P}
        targets = {(k, nn, locs.get(lo + k + nn)) for k in ks for nn in negs}
        names = {tg[2] for tg in targets}
        if len(ks) != 1 or None in names or len(names) != 1 or len(set(negs)) != 1:
            report.append('%s: %s negative offsets %s -> %s' % (P, P, sorted(set(negs)), sorted(map(str, names))))
            continue
        L = names.pop(); k = ks.pop(); nn = negs[0]
        out = re.sub(r'\b%s(\s*=\s*)\(\(uint8_t \*\)stk_frame \+ (0x[0-9a-f]+|\d+)\)' % P,
                     lambda mm: '%s%s((uint8_t *)%s + 0x%x)' % (P, mm.group(1), L, k + nn), out)
        n += 1
    return out, n, report

if __name__ == '__main__':
    tot = 0; reps = []
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if 'stk_frame' not in t: continue
        new, k, rep = fix(t)
        reps += ['%s  %s' % (os.path.basename(p), r) for r in rep]
        if k:
            tot += k
            if '--apply' in sys.argv: open(p, 'w', encoding='utf-8').write(new)
    for r in reps: print('  SKIP ' + r)
    print('fix_frame_rebase: %d pointer(s) rebased%s, %d skipped' % (tot, '' if '--apply' in sys.argv else ' (dry run)', len(reps)))
