#!/usr/bin/env python3
"""redecomp_merge.py — bring a fresh Ghidra decompile into the tree WITHOUT losing hand fixes.

For each function: three-way merge (git merge-file) of
    base   = emit-cleaned OLD raw decompile (catalog decomp_path)
    ours   = the current tree .c body (with every hand fix since)
    theirs = emit-cleaned NEW raw decompile (decompile_clone.py --out-dir)
Cleaning is emit_tree's own per-function path: post_clean(clean.apply_all(raw, named_map)).
Before cleaning, register names from the volatile IO/MMIO blocks (UNK_<addr>, bare Ram<addr>) are
normalised to the name the tree already declares for that address, so names don't conflict.
Clean merges are written; conflicts are listed and the file left untouched.

  redecomp_merge.py <new_dir> <va list file> [--apply]
"""
import os, re, sqlite3, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, '/home/memorai/k10d-re/harness2')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import clean as C, emit_tree as E, k10d_headers as K

DB = '/home/memorai/k10d-re/harness2/catalog.sqlite'
GLOBALS = os.path.join(ROOT, 'cpu', 'include', 'globals.h')

def declared_names():
    """address -> preferred declared global name (DAT_ first, then typed-RAM names)."""
    by = {}
    for m in re.finditer(r'^extern\b[^;]*?\b((?:_?DAT_|[a-z]+Ram)([0-9a-f]{8}))\b', open(GLOBALS).read(), re.M):
        a = int(m.group(2), 16); n = m.group(1)
        if a not in by or (n.startswith('DAT_') and not by[a].startswith('DAT_')): by[a] = n
    return by

def normalise(raw, names):
    def rep(m):
        a = int(m.group(2), 16)
        return names.get(a, 'DAT_%08x' % a)
    return re.sub(r'\b(UNK_|(?<![A-Za-z_])Ram)([0-9a-f]{8})\b', rep, raw)

def body(text):
    """the part of a tree file after its @k10d header comment and includes."""
    i = text.find('@end */')
    t = text[i + len('@end */'):] if i >= 0 else text
    return re.sub(r'^\s*(#include[^\n]*\n\s*)*', '', t, count=1)

def main():
    new_dir, lst = sys.argv[1], sys.argv[2]; apply = '--apply' in sys.argv
    conn = sqlite3.connect(DB); named = C.load_named_map(conn)
    dp = dict(conn.execute('SELECT va, decomp_path FROM functions WHERE decomp_path IS NOT NULL'))
    names = declared_names()
    src = {va: p for n, va, p in K.all_entries(asm=False) if K.entries(p)[0][1] == va}
    vas = [int(l.split()[0], 16) for l in open(lst) if l.strip()]
    clean_n = conflict = skipped = 0; conflicts = []
    sigs = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*([\w\s\*]+?)\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if m: sigs[m.group(2)] = (m.group(1).strip(), m.group(3).strip())
    def clean(raw):
        # emit_tree's per-function passes, in emit_tree's order (switch-case fix, pad, cast)
        t = E.post_clean(C.apply_all(normalise(raw, names), named))
        if re.search(r'case\s*\([^)]*\*\s*\)', t):
            t = re.sub(r'\bswitch\s*\(', 'switch ((uintptr_t)', t)
            t = re.sub(r'case\s*\([^)]*\*\s*\)\s*', 'case ', t)
        t, _ = E.pad_short_calls(t, sigs)
        t, _ = E.cast_pointer_args(t, sigs)
        return t
    for va in vas:
        newp = os.path.join(new_dir, '0x%08x.c' % va)
        if va not in src or va not in dp or not os.path.exists(newp):
            skipped += 1; continue
        tree = open(src[va], encoding='utf-8', errors='replace').read()
        head = tree[:len(tree) - len(body(tree))]
        base, ours, theirs = clean(open(dp[va], errors='replace').read()), body(tree), clean(open(newp, errors='replace').read())
        with tempfile.TemporaryDirectory() as d:
            fb, fo, ft = (os.path.join(d, x) for x in ('base', 'ours', 'theirs'))
            for f, t in ((fb, base), (fo, ours), (ft, theirs)): open(f, 'w').write(t)
            r = subprocess.run(['git', 'merge-file', '-p', fo, fb, ft], capture_output=True, text=True)
        if r.returncode == 0:
            clean_n += 1
            if apply and r.stdout != ours: open(src[va], 'w', encoding='utf-8').write(head + r.stdout)
        else:
            conflict += 1; conflicts.append((va, os.path.relpath(src[va], ROOT), r.returncode))
    print('redecomp_merge: %d clean merges%s, %d conflicts (left untouched), %d skipped'
          % (clean_n, ' written' if apply else ' (dry run)', conflict, skipped))
    for va, p, n in conflicts[:30]: print('  CONFLICT %08x %s (%d hunks)' % (va, p, n))

if __name__ == '__main__':
    main()
