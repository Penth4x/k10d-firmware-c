#!/usr/bin/env python3
"""undo_cleanup.py — revert ONE cleanup-sweep rewrite per (commit, file), keeping every later edit.

Three-way merge (git merge-file):  ours = the current file, base = the file as the cleanup commit
left it, theirs = the file before that commit. The result is the pre-cleanup semantics with all
later fixes (width casts, element-size casts, array merges, ...) still applied. Conflicting files are
reported and left untouched.
  undo_cleanup.py <list: "<commit> <path> ..." per line> [--apply]
"""
import os, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def show(rev, path):
    r = subprocess.run(['git', '-C', ROOT, 'show', '%s:%s' % (rev, path)], capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else None

def main():
    apply = '--apply' in sys.argv
    clean = conflict = gone = 0
    for line in open(sys.argv[1]):
        if not line.strip(): continue
        commit, path = line.split()[:2]
        full = os.path.join(ROOT, path)
        if not os.path.exists(full):
            gone += 1; print('GONE      %s %s' % (commit, path)); continue
        ours, base, theirs = open(full, encoding='utf-8', errors='replace').read(), show(commit, path), show(commit + '^', path)
        if base is None or theirs is None:
            gone += 1; continue
        with tempfile.TemporaryDirectory() as d:
            fs = []
            for n, t in (('ours', ours), ('base', base), ('theirs', theirs)):
                p = os.path.join(d, n); open(p, 'w').write(t); fs.append(p)
            r = subprocess.run(['git', 'merge-file', '-p', fs[0], fs[1], fs[2]], capture_output=True, text=True)
        if r.returncode != 0:
            conflict += 1; print('CONFLICT  %s %s (%d hunks)' % (commit, path, r.returncode)); continue
        clean += 1
        if apply: open(full, 'w', encoding='utf-8').write(r.stdout)
    print('undo_cleanup: %d reverted%s, %d conflicts (untouched), %d gone' % (clean, '' if apply else ' (dry run)', conflict, gone))

if __name__ == '__main__':
    main()
