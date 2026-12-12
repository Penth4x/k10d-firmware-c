#!/usr/bin/env python3
"""bare_ret_stubs.py -- a stock function whose whole body is `ret` hands r4 (its first argument) back unchanged,
and stock callers read it (empty_stub_104d8b20's caller passes add_offset_to_pointer_104d6882's result through
it). Ghidra declares these void, so a caller using the value fails to compile or, cast, reads garbage.

For every function in the tree whose stock code at its entry is a lone `ret` and whose C is declared void:
  - keep its parameter list (none -> one uint32_t param_1) and return the first parameter;
  - rewrite its prototype in cpu/include/funcs.h to match;
  - give statement calls that pass nothing an argument of 0 (the stub ignores it, the result is discarded).
A call that USES the result while passing nothing is listed, not changed: in stock r4 there is whatever the
code before the call left (usually the previous call's result) -- read the stock code and pass that.
Each stub stays its own function (no merging before stock parity). DRY RUN unless --apply.
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis

MARK = 'a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it'

def main():
    apply = '--apply' in sys.argv
    funcs_h = os.path.join(ROOT, 'cpu', 'include', 'funcs.h'); h = open(funcs_h).read()
    files = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))
    stubs = {}
    for p in files:
        t = open(p, errors='replace').read()
        m = re.search(r'@k10d (\w+) @ 0x([0-9a-f]+)', t[:2000])
        if not m or MARK in t: continue
        name, va = m.group(1), int(m.group(2), 16)
        sm = re.search(r'^void\s+%s\s*\(([^)]*)\)\s*\{' % name, t, re.M)
        if not sm: continue
        try: ins, _ = frdis.dis1(va)
        except Exception: continue
        if ins.strip() != 'ret': continue
        params = sm.group(1).strip()
        if params in ('', 'void'): params, first = 'uint32_t param_1', 'param_1'
        else: first = re.findall(r'(\w+)\s*(?:\[[^\]]*\])?$', params.split(',')[0].strip())[0]
        stubs[name] = (p, params, first, sm.start(), t.index('}', sm.end()) + 1)
    print('%d bare-ret functions declared void' % len(stubs))
    if not stubs: return
    if apply:
        for name, (p, params, first, i, j) in stubs.items():
            t = open(p, errors='replace').read()
            t = t[:i] + 'uint32_t %s(%s)\n{\n  /* %s */\n  return (uint32_t)%s;\n}' % (name, params, MARK, first) + t[j:]
            open(p, 'w').write(t)
            h, k = re.subn(r'\bvoid\s+%s\s*\([^)]*\);' % name, 'uint32_t %s(%s);' % (name, params), h)
            if k != 1: print('  prototype not found once in funcs.h: %s (%d)' % (name, k))
        open(funcs_h, 'w').write(h)
    alt = '|'.join(map(re.escape, stubs))
    stmt = re.compile(r'(?<![=\w])(\s*)\b(%s)\s*\(\s*\)\s*;' % alt)
    used = re.compile(r'=\s*(?:\([^()]*\)\s*)?\b(%s)\s*\(\s*\)' % alt)
    nstmt = 0; uses = []
    for p in files:
        t = open(p, errors='replace').read()
        for m in used.finditer(t): uses.append((os.path.basename(p), m.group(0)))
        t2, k = stmt.subn(r'\1\2(0);', t)
        if k:
            nstmt += k
            if apply: open(p, 'w').write(t2)
    print('statement calls with no argument (given 0): %d' % nstmt)
    print('calls that USE the result but pass nothing (fix by hand from stock): %d' % len(uses))
    for u in uses: print('   %s: %s' % u)

if __name__ == '__main__':
    main()
