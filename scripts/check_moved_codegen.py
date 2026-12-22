#!/usr/bin/env python3
"""check_moved_codegen.py - compare the GCC code of functions MOVED between files.

check_typing_codegen.py pairs functions within modified files only.  A consolidation that deletes
single-function files and adds a module (Phase-A units, Sable's flat modules) moves every body into a
new translation unit, where GCC may now inline a same-file callee or keep a value in a register across
a call it can see.  None of that shows in a modified-files comparison.  This pairs each function in a
deleted file with the function carrying the same @k10d stock VA in an added file, compiles both sides
with the build's flags, and reports per function: identical / register-allocation only / CHANGED, plus
any change in the set of called functions (a call that disappeared = inlined, or worse).

Fails (exit 1) on a call-list change; CHANGED bodies are listed for review.
Usage: check_moved_codegen.py [--base BASE] [--head HEAD]        (default HEAD~1..HEAD)
       check_moved_codegen.py --self-test
"""
import argparse, os, re, shutil, subprocess, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import check_typing_codegen as ct


def run(args, **kw):
    return subprocess.run(args, capture_output=True, text=True, **kw)


def compile_side(repo, rev, files, flags, cc, od, tmp, name):
    d = os.path.join(tmp, name); os.makedirs(d)
    ct.export(repo, rev, ['cpu/include', 'gnu-compat'] + files, d)
    per = {}
    for f in files:
        r = ct.run([cc] + flags + ['-c', '-o', f[:-2] + '.o', f], cwd=d)
        if r.returncode != 0:
            print('  compile failed (%s) %s: %s' % (name, f, (r.stderr.strip().splitlines() or [''])[-1]))
            continue
        a = ct.anchors(os.path.join(d, f)); fn = ct.functions(od, os.path.join(d, f[:-2] + '.o'))
        for n in fn:
            if n in a: per[a[n]] = (n, fn[n])
    return per


def compare(repo, base, head, verbose=True):
    ns = run(['git', '-C', repo, 'diff', '--name-status', base, head, '--', 'cpu/src/*.c']).stdout.splitlines()
    dels = [l.split('\t')[1] for l in ns if l.startswith('D\t')]
    adds = [l.split('\t')[1] for l in ns if l.startswith('A\t')]
    # a function can also move INTO an existing module (deleted file -> modified file); its new home is then an
    # M file, which check_typing_codegen cannot pair either (the function is absent from that file's base side)
    mods = [l.split('\t')[1] for l in ns if l.startswith('M\t')]
    if not dels or not (adds or mods):
        if verbose: print('check_moved_codegen: no functions moved from deleted to added or modified cpu/src files')
        return {'paired': 0, 'callchg': [], 'base_only': [], 'changed': []}
    flags = ct.cflags(repo); cc, od = ct.toolchain(repo); tmp = tempfile.mkdtemp(prefix='moved_codegen_')
    try:
        B = compile_side(repo, base, dels, flags, cc, od, tmp, 'base')
        H = compile_side(repo, head, adds + mods, flags, cc, od, tmp, 'head')
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    common = sorted(set(B) & set(H))
    ren = {B[v][0]: H[v][0] for v in common}
    norm = lambda code: [re.sub(r'(reloc \S+ )(\S+)$', lambda m: m.group(1) + ren.get(m.group(2), m.group(2)), x) for x in code]
    # Call targets are function symbols.  Section-relative names (.rodata.CSWTCH.N switch tables, .L labels)
    # are data, and GCC renumbers them when files merge into one translation unit.
    calls = lambda code: sorted(m.group(1) for x in code for m in [re.search(r'reloc R_FR30_48 (\S+)$', x)]
                                if m and not m.group(1).startswith('.'))
    n = {'identical': 0, 'regalloc': 0, 'changed': [], 'callchg': [], 'paired': len(common),
         'base_only': sorted(set(B) - set(H)), 'head_only': sorted(set(H) - set(B))}
    for v in common:
        bc, hc = norm(B[v][1]), H[v][1]
        if bc == hc: n['identical'] += 1
        elif ct.signature(bc) == ct.signature(hc): n['regalloc'] += 1
        else: n['changed'].append((v, H[v][0]))
        cb, ch = calls(bc), calls(hc)
        if cb != ch:
            lost = sorted(set(cb) - set(ch)); gained = sorted(set(ch) - set(cb))
            n['callchg'].append((v, H[v][0], lost, gained))
    if verbose:
        for v, name in n['changed']: print('  CHANGED %s %s' % (v, name))
        for v, name, lost, gained in n['callchg']:
            print('  CALLS CHANGED %s %s: lost %s gained %s' % (v, name, lost, gained))
        for v in n['base_only']: print('  UNPAIRED (deleted, no head anchor) %s %s' % (v, B[v][0]))
        print('check_moved_codegen: %d moved functions paired: %d identical, %d register-allocation only, '
              '%d CHANGED (review), %d call-list changes, %d unpaired'
              % (n['paired'], n['identical'], n['regalloc'], len(n['changed']), len(n['callchg']), len(n['base_only'])))
    return n


def self_test(repo):
    """Sable RuntimeLibOps: c06113b3e moved abs_int next to its caller and GCC inlined it (stock calls it
    out of line at 0x10546da4); f0ffc0a78 marked it noinline."""
    for rev in ('c06113b3e', 'f0ffc0a78'):
        if run(['git', '-C', repo, 'cat-file', '-e', rev + '^{commit}']).returncode != 0:
            print('self-test: %s not in this repo, skipped' % rev); return True
    base = run(['git', '-C', repo, 'merge-base', 'c06113b3e', 'f0ffc0a78']).stdout.strip()
    bad = compare(repo, base, 'c06113b3e', verbose=False)
    good = compare(repo, base, 'f0ffc0a78', verbose=False)
    bad_hit = any(v == '0x10546d6a' and any(x.endswith('abs_int') for x in lost) for v, _n, lost, _g in bad['callchg'])
    # bac7cfc52 moved three functions from deleted files INTO existing modules (rtos_kernel_ops.c, keypad):
    # the D->M case, which must pair all three
    dm = compare(repo, 'bac7cfc52^', 'bac7cfc52', verbose=False) if run(['git', '-C', repo, 'cat-file', '-e',
                 'bac7cfc52^{commit}']).returncode == 0 else {'paired': 3}
    ok = bad_hit and not good['callchg'] and not good['base_only'] and dm['paired'] == 3
    print('self-test: c06113b3e normalize_fixed_point_value lost abs_int %s (expect yes); '
          'f0ffc0a78 call-list changes %d, unpaired %d (expect 0, 0) -> %s'
          % ('yes' if bad_hit else 'NO', len(good['callchg']), len(good['base_only']), 'PASS' if ok else 'FAIL'))
    print('self-test: bac7cfc52 (deleted -> modified files) paired %d (expect 3)' % dm['paired'])
    return ok


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
    ap.add_argument('--base', default='HEAD~1'); ap.add_argument('--head', default='HEAD')
    ap.add_argument('--self-test', action='store_true')
    a = ap.parse_args()
    if a.self_test:
        return 0 if self_test(a.repo) else 1
    n = compare(a.repo, a.base, a.head)
    return 1 if n['callchg'] or n['base_only'] else 0


if __name__ == '__main__':
    sys.exit(main())
