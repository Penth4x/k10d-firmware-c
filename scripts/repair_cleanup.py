#!/usr/bin/env python3
"""repair_cleanup.py — keep the GOOD parts of a cleanup-sweep rewrite, drop only the bad hunks.

For a (commit, file) the audit flagged:
  P  = the file before the cleanup (decompiler semantics)        C = the file as the cleanup left it
  1. RENAMES: identifier pairs the cleanup consistently mapped (Ghidra auto-names such as param_1,
     iVar1, uStack_14, local_28 -> readable names) are applied to P, giving R: P's code with C's names.
     R must compile to the same semantics as P (function_cleanup.semantic_equal), else the file is
     reported and left alone.
  2. HUNKS: the remaining line hunks between R and C are applied to R one at a time (two passes, so a
     hunk that only compiles after another one is retried); a hunk is KEPT only if the result still
     compiles and is semantic_equal to P.
  3. The repaired text replaces C as the cleanup's result in the CURRENT file via a three-way merge
     (base = C, ours = current, theirs = repaired), so every edit made after the cleanup survives.
  repair_cleanup.py <list: "<commit> <path> ..." per line> [--apply] [-j N]
"""
import concurrent.futures as cf, difflib, os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import function_cleanup as FC
AUTO = re.compile(r'^(param_\d+|[a-z]{1,3}Var\d+|local_\w+|[a-z]{1,3}Stack_\w+|in_\w+|extraout_\w+|unaff_\w+)$')
IDENT = re.compile(r'[A-Za-z_]\w*')

def show(rev, path):
    r = subprocess.run(['git', '-C', ROOT, 'show', '%s:%s' % (rev, path)], capture_output=True, text=True)
    return r.stdout if r.returncode == 0 else None

def sig(text):
    for _ in range(3):
        a = FC.asm_insns(FC.fcc_asm(text))
        if a: return FC.intent_sig(a)
    return None

def renames(P, C):
    a, b = IDENT.findall(P), IDENT.findall(C)
    pairs = {}
    for op, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
        if op == 'replace' and i2 - i1 == j2 - j1:
            for x, y in zip(a[i1:i2], b[j1:j2]):
                if AUTO.match(x): pairs.setdefault(x, set()).add(y)
    pset = set(a)
    return {x: next(iter(ys)) for x, ys in pairs.items() if len(ys) == 1 and next(iter(ys)) not in pset}

def apply_renames(P, m):
    if not m: return P
    rx = re.compile(r'\b(' + '|'.join(map(re.escape, sorted(m, key=len, reverse=True))) + r')\b')
    return rx.sub(lambda k: m[k.group(1)], P)

def build(R, C, ops, keep):
    out = []
    for k, (op, i1, i2, j1, j2) in enumerate(ops):
        out += C[j1:j2] if (op != 'equal' and k in keep) else R[i1:i2]
    return ''.join(out)

def repair(job):
    commit, path = job
    P, C = show(commit + '^', path), show(commit, path)
    if not P or not C: return (commit, path, 'GONE', None, '')
    sP = sig(P)
    if sP is None: return (commit, path, 'UNCHECKABLE', None, '')
    R = apply_renames(P, renames(P, C))
    sR = sig(R)
    if sR is None or not FC.semantic_equal(sP, sR):
        return (commit, path, 'RENAME-FAILED', None, '')
    Rl, Cl = R.splitlines(True), C.splitlines(True)
    ops = difflib.SequenceMatcher(None, Rl, Cl, autojunk=False).get_opcodes()
    cand = [k for k, o in enumerate(ops) if o[0] != 'equal']
    # the hunk carrying the function DEFINITION line is mandatory: the cleanup synced its prototype into
    # funcs.h, so the definition must keep the cleaned signature or it no longer matches (E4147B)
    name = os.path.splitext(os.path.basename(path))[0]
    defn = re.compile(r'^[\w \*]*\b%s\s*\(' % re.escape(name))
    keep = {k for k in cand if any(defn.match(l) for l in Cl[ops[k][3]:ops[k][4]])}
    if keep:
        s = sig(build(Rl, Cl, ops, keep))
        if s is None or not FC.semantic_equal(sP, s):
            return (commit, path, 'SIGNATURE-CHANGES-SEMANTICS', None, '')
    bad = []
    for _pass in range(2):
        for k in cand:
            if k in keep or k in bad: continue
            s = sig(build(Rl, Cl, ops, keep | {k}))
            if s is not None and FC.semantic_equal(sP, s): keep.add(k)
            elif _pass == 1: bad.append(k)
    final = build(Rl, Cl, ops, keep)
    return (commit, path, 'REPAIRED', final, '%d/%d hunks kept' % (len(keep), len(cand)))

def merge(cur, base, theirs):
    with tempfile.TemporaryDirectory() as d:
        fs = []
        for n, t in (('ours', cur), ('base', base), ('theirs', theirs)):
            p = os.path.join(d, n); open(p, 'w').write(t); fs.append(p)
        r = subprocess.run(['git', 'merge-file', '-p'] + fs, capture_output=True, text=True)
    return r.returncode, r.stdout

def main():
    apply = '--apply' in sys.argv
    j = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 6
    jobs = [tuple(l.split()[:2]) for l in open(sys.argv[1]) if l.strip()]
    jobs = [jb for jb in jobs if os.path.exists(os.path.join(ROOT, jb[1]))]
    tally = {}
    with cf.ThreadPoolExecutor(j) as ex:
        for commit, path, st, final, note in ex.map(repair, jobs):
            if st == 'REPAIRED':
                full = os.path.join(ROOT, path)
                rc, merged = merge(open(full, encoding='utf-8', errors='replace').read(), show(commit, path), final)
                if rc != 0: st = 'MERGE-CONFLICT'
                elif apply: open(full, 'w', encoding='utf-8').write(merged)
            tally[st] = tally.get(st, 0) + 1
            print('%-15s %s %s %s' % (st, commit, path, note), flush=True)
    print('repair_cleanup: %s%s' % (tally, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
