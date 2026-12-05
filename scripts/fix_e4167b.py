#!/usr/bin/env python3
"""fix_e4167b.py — resolve fcc E4167B ("argument of type A is incompatible with parameter of type P")
by casting the offending argument to P, using the compiler's error line as the oracle.

On FR, int / uint32_t / any pointer are all one 32-bit word passed in the same register, so the cast
changes no generated value; it only reconciles a call site with a prototype that was corrected later
(these sites were masked for weeks: build.sh had no header dependency tracking, so callers compiled
against an older funcs.h were never rebuilt).

For each error at file:line, every call on that line to a prototyped function is examined; an argument
whose declared parameter type equals P (after normalising whitespace) and is not already cast to P is
wrapped as (P)(arg). Ambiguous sites (no unique candidate) are reported, not edited.

  fix_e4167b.py [cpu/out/warnings.txt] [--apply]
"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, '/home/memorai/k10d-re/harness2')
from emit_tree import split_args          # the tree's own argument splitter (nesting-aware)

ERR = re.compile(r'\*\*\* Z:(?P<f>[^()]+)\((?P<l>\d+)\) E4167B: argument of type "(?P<a>[^"]+)" is '
                 r'incompatible with parameter of type "(?P<p>[^"]+)"')

def protos():
    sig = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*[\w\s\*]+?\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if m: sig[m.group(1)] = [p.strip() for p in split_args(m.group(2))] if m.group(2).strip() not in ('', 'void') else []
    return sig

def ptype(p):                 # 'cls_X *param_1' -> 'cls_X *' ; 'int x' -> 'int'
    t = re.sub(r'\b[A-Za-z_]\w*\s*$', '', p).strip()
    return re.sub(r'\s+', ' ', t.replace(' *', '*').replace('*', ' *')).strip()

def norm(t): return re.sub(r'\s+', ' ', t.replace(' *', '*').replace('*', ' *')).strip()

def main():
    wpath = next((a for a in sys.argv[1:] if not a.startswith('--')), os.path.join(ROOT, 'cpu', 'out', 'warnings.txt'))
    apply = '--apply' in sys.argv
    sig = protos()
    errs = {}
    for line in open(wpath, encoding='utf-8', errors='replace'):
        m = ERR.search(line)
        if m:
            f = m.group('f').replace('\\', '/')
            errs.setdefault((f, int(m.group('l'))), set()).add((norm(m.group('p')), norm(m.group('a'))))
    done = amb = 0
    files = {}
    for (f, ln), pairs in sorted(errs.items()):
        ptypes = {p for p, a in pairs}; atypes = {a for p, a in pairs}
        L = files.setdefault(f, open(f, encoding='utf-8', errors='replace').read().split('\n'))
        text = L[ln - 1]; edits = []
        for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', text):
            callee = m.group(1)
            if callee not in sig: continue
            i, depth = m.end(), 1
            while i < len(text) and depth:
                depth += (text[i] == '(') - (text[i] == ')'); i += 1
            if depth: continue
            args = split_args(text[m.end():i - 1])
            for k, (a, p) in enumerate(zip(args, sig[callee])):
                pt = ptype(p)
                # an integer literal cannot be the argument the compiler typed as a pointer
                if any('*' in at for at in atypes) and re.fullmatch(r'-?(0x[0-9a-fA-F]+|\d+)[uUlL]*', a.strip()):
                    continue
                if pt in ptypes and not a.strip().startswith('(%s)' % pt):
                    edits.append((m.end(), i - 1, k, pt, args))
        # a `volatile T *` argument is the address of a volatile register global: when the call is
        # ambiguous (several same-typed params) or spans lines (param list not parseable), it is the
        # single &<address-named global> on the line
        if len({(e[0], e[2]) for e in edits}) != 1 and len(edits) != 1 and any('volatile' in a for a in atypes):
            refs = list(re.finditer(r'(?<!\))&\s*((?:_?DAT_|[a-z]*Ram)[0-9a-f]{8})\b', text))
            if len(refs) == 1 and len(ptypes) == 1:
                m0 = refs[0]; pt = next(iter(ptypes))
                L[ln - 1] = text[:m0.start()] + '(%s)&%s' % (pt, m0.group(1)) + text[m0.end():]
                done += 1; print('cast %s:%d  &%s -> (%s)' % (os.path.basename(f), ln, m0.group(1), pt)); continue
        if len({(e[0], e[2]) for e in edits}) != 1 and len(edits) != 1:
            amb += 1; print('AMBIGUOUS %s:%d (%d candidates): %s' % (os.path.basename(f), ln, len(edits), text.strip())); continue
        s, e, k, pt, args = edits[0]
        new = list(args); new[k] = '(%s)(%s)' % (pt, args[k].strip())
        L[ln - 1] = text[:s] + ','.join(new) + text[e:]
        done += 1; print('cast %s:%d  arg%d -> (%s)' % (os.path.basename(f), ln, k + 1, pt))
    if apply:
        for f, L in files.items(): open(f, 'w', encoding='utf-8').write('\n'.join(L))
    print('%d site(s) cast, %d ambiguous%s' % (done, amb, '' if apply else ' (dry run)'))

E4513 = re.compile(r'\*\*\* Z:(?P<f>[^()]+)\((?P<l>\d+)\) E4513B: a value of type "(?P<a>[^"]+)" cannot be '
                   r'assigned to an entity of type "(?P<p>[^"]+)"')

def fix_e4513b(wpath, apply):
    """`volatile T *` (the address of a now-volatile register global) assigned to a plain pointer:
    cast the single `&<address-named global>` on the line to the target type. Same value; the
    register accesses themselves go through the volatile global, not this alias."""
    errs = {}
    for line in open(wpath, encoding='utf-8', errors='replace'):
        m = E4513.search(line)
        if m and 'volatile' in m.group('a'):
            errs.setdefault((m.group('f').replace('\\', '/'), int(m.group('l'))), norm(m.group('p')))
    files, done, amb = {}, 0, 0
    for (f, ln), pt in sorted(errs.items()):
        if not os.path.exists(f): continue
        L = files.setdefault(f, open(f, encoding='utf-8', errors='replace').read().split('\n'))
        refs = list(re.finditer(r'(?<!\))&\s*((?:_?DAT_|[a-z]*Ram)[0-9a-f]{8})\b', L[ln - 1]))
        if len(refs) != 1:
            amb += 1; print('E4513B SKIP %s:%d (%d candidates)' % (os.path.basename(f), ln, len(refs))); continue
        m = refs[0]
        L[ln - 1] = L[ln - 1][:m.start()] + '(%s)&%s' % (pt, m.group(1)) + L[ln - 1][m.end():]
        done += 1
    if apply:
        for f, L in files.items(): open(f, 'w', encoding='utf-8').write('\n'.join(L))
    print('E4513B: %d site(s) cast, %d skipped%s' % (done, amb, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    if '--e4513b' in sys.argv:
        fix_e4513b(next((a for a in sys.argv[1:] if not a.startswith('--')), os.path.join(ROOT, 'cpu', 'out', 'warnings.txt')),
                   '--apply' in sys.argv)
    else:
        main()
