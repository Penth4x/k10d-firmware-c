#!/usr/bin/env python3
"""audit_cleanup.py — re-check every function_cleanup.py rewrite with a gate that sees OFFSETS.

function_cleanup.py's de-soup gate (intent_sig) compared only the COUNT of data loads/stores per width
plus call/branch counts. It cannot see a changed displacement or a dropped add: cls_105ab92c_new lost
`+ iVar1` from four stores in a loop (stock writes +0x4..0x10 then +0x14..0x20; the cleaned C writes
+0x4..0x10 twice), kept 4 x `st` per iteration and passed as "provably codegen-identical".

For every `cleanup sweep` commit and every .c it changed, compile the parent and the commit version
with fcc (against the CURRENT headers, same for both) and compare a signature that survives register
reallocation but not semantic drift:
    intent  : data memory ops by width, calls, conditional/unconditional branches (as the old gate)
    consts  : multiset of every immediate operand (#n) outside frame setup / stack-relative addressing
    disps   : multiset of (op, displacement) for non-stack @(Rx,n) / @(R13,Rx) data accesses
Files whose parent version no longer compiles are reported as UNCHECKABLE.
  audit_cleanup.py [-j N] [--limit N]  -> report to stdout, one line per suspect
"""
import collections, concurrent.futures as cf, os, re, subprocess, sys, tempfile
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SOFTUNE = os.environ.get('SOFTUNE', '/home/memorai/k10d-re/softune')
W = lambda p: 'Z:' + p.replace('/', '\\')

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import function_cleanup as FC          # ONE gate: the cleanup tool's own fcc wrapper + intent_sig

def compile_insns(src_text, tries=3):
    """fcc asm instructions, retried: a wine fcc run fails transiently under parallel load, and a
    transient failure must not be reported as 'does not compile'."""
    for _ in range(tries):
        a = FC.asm_insns(FC.fcc_asm(src_text))
        if a: return a
    return None

def check(job):
    commit, path = job
    try:
        before = subprocess.run(['git', '-C', ROOT, 'show', '%s^:%s' % (commit, path)], capture_output=True, text=True).stdout
        after = subprocess.run(['git', '-C', ROOT, 'show', '%s:%s' % (commit, path)], capture_output=True, text=True).stdout
    except Exception as e:
        return (commit, path, 'ERROR', str(e))
    if not before or not after: return (commit, path, 'SKIP', 'added/removed')
    a, b = compile_insns(before), compile_insns(after)
    if a is None: return (commit, path, 'UNCHECKABLE', 'parent does not compile now')
    if b is None: return (commit, path, 'SUSPECT', 'cleaned version does not compile now')
    x, y = FC.intent_sig(a), FC.intent_sig(b)
    if FC.semantic_equal(x, y): return (commit, path, 'OK', '')
    ks = sorted(set(x) | set(y))
    return (commit, path, 'SUSPECT', ', '.join('%s:%d->%d' % (k, x.get(k, 0), y.get(k, 0)) for k in ks if x.get(k, 0) != y.get(k, 0))[:400])

def main():
    j = int(sys.argv[sys.argv.index('-j') + 1]) if '-j' in sys.argv else 8
    limit = int(sys.argv[sys.argv.index('--limit') + 1]) if '--limit' in sys.argv else None
    only = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else None
    commits = subprocess.run(['git', '-C', ROOT, 'log', '--format=%h', '--grep=cleanup sweep'],
                             capture_output=True, text=True).stdout.split()
    jobs = []
    for c in commits:
        for f in subprocess.run(['git', '-C', ROOT, 'show', '--name-only', '--format=', c],
                                capture_output=True, text=True).stdout.split():
            if f.endswith('.c') and (not only or only in f): jobs.append((c, f))
    if limit: jobs = jobs[:limit]
    print('auditing %d (commit, file) pairs' % len(jobs), file=sys.stderr)
    tally = collections.Counter()
    with cf.ThreadPoolExecutor(j) as ex:
        for r in ex.map(check, jobs):
            tally[r[2]] += 1
            if r[2] != 'OK': print('%s %s %s %s' % r, flush=True)
    print('audit: %s' % dict(tally), file=sys.stderr)

if __name__ == '__main__':
    main()
