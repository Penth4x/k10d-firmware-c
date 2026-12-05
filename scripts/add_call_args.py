#!/usr/bin/env python3
"""add_call_args.py — fill in the arguments a call site dropped, from Ghidra's re-decompile.

After a callee's prototype grows to its observed arity (arity_check.py / set_arity.py), fcc reports
E4165B "too few arguments" at every call site that still passes the old count. For each such site the
CALLER's fresh decompile (decompile_clone --out-dir, made after set_arity) contains the same call
with the full argument list; the k-th call to that callee in the tree file is matched to the k-th call
to FUN_<callee> in the decompile, and the missing trailing arguments are appended (Ghidra's undefinedN
types and FUN_ names translated to the tree's). Unmatched sites are reported, never guessed.
  add_call_args.py <warnings.txt> <decompile dir>[,dir...] [--apply] [--need <file>]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import k10d_headers as K
from emit_tree import split_args
ERR = re.compile(r'\*\*\* Z:(?P<f>[^()]+)\((?P<l>\d+)\) E4165B')
TYMAP = [(r'\bundefined4\b', 'uint32_t'), (r'\bundefined2\b', 'uint16_t'), (r'\bundefined1\b', 'uint8_t'),
         (r'\bundefined\b', 'uint8_t')]

def protos():
    out = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), encoding='utf-8', errors='replace'):
        m = re.match(r'\s*[\w\s\*]+?\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if m: out[m.group(1)] = [] if m.group(2).strip() in ('', 'void') else split_args(m.group(2))
    return out

def calls(text, name):
    """(start of args, end of args, [args]) for every call `name(` in text, in order."""
    out = []
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        i, d = m.end(), 1
        while i < len(text) and d:
            d += (text[i] == '(') - (text[i] == ')'); i += 1
        if not d: out.append((m.end(), i - 1, split_args(text[m.end():i - 1])))
    return out

def main():
    wpath = sys.argv[1]; dirs = sys.argv[2].split(','); apply = '--apply' in sys.argv
    P = protos()
    ents = {va: (n, p) for n, va, p in K.all_entries(asm=False) if K.entries(p)[0][1] == va}
    by_path = {os.path.abspath(p): (n, va) for va, (n, p) in ents.items()}
    tree_name = {va: n for va, (n, p) in ents.items()}
    sites = {}
    for line in open(wpath, encoding='utf-8', errors='replace'):
        m = ERR.search(line)
        if m: sites.setdefault(os.path.abspath(m.group('f').replace('\\', '/')), set()).add(int(m.group('l')))
    fixed = 0; report = []; need = set()
    for path, lines in sorted(sites.items()):
        if path not in by_path: report.append('not a tree function: ' + path); continue
        cname, cva = by_path[path]
        dec = next((os.path.join(d, '0x%08x.c' % cva) for d in dirs if os.path.exists(os.path.join(d, '0x%08x.c' % cva))), None)
        if not dec: need.add(cva); report.append('no re-decompile for caller %s (%08x)' % (cname, cva)); continue
        dtext = open(dec, errors='replace').read()
        t = open(path, encoding='utf-8', errors='replace').read()
        edits = []
        for callee, params in P.items():
            if callee not in t: continue
            tc = calls(t, callee)
            short = [c for c in tc if len(c[2]) < len(params) and t.count('\n', 0, c[0]) + 1 in lines]
            if not short: continue
            cva_callee = next((va for va, n in tree_name.items() if n == callee), None)
            dc = calls(dtext, 'FUN_%08x' % cva_callee) if cva_callee else []
            if not dc: dc = calls(dtext, callee)
            for c in short:
                k = tc.index(c)
                if k >= len(dc) or len(dc[k][2]) < len(params):
                    report.append('%s: call #%d to %s has no full counterpart in the decompile' % (cname, k, callee)); continue
                extra = [a.strip() for a in dc[k][2][len(c[2]):len(params)]]
                for rx, rep in TYMAP: extra = [re.sub(rx, rep, a) for a in extra]
                extra = [re.sub(r'\bFUN_([0-9a-f]{8})\b', lambda m: tree_name.get(int(m.group(1), 16), m.group(0)), a) for a in extra]
                edits.append((c[1], ',' + ','.join(extra), callee, extra))
        for pos, ins, callee, extra in sorted(edits, reverse=True):
            t = t[:pos] + ins + t[pos:]
            fixed += 1; print('  %s: %s(... , %s)' % (cname, callee, ', '.join(extra)))
        if apply and edits: open(path, 'w', encoding='utf-8').write(t)
    print('add_call_args: %d call site(s) completed%s' % (fixed, '' if apply else ' (dry run)'))
    for r in report: print('  SKIP ' + r)
    if '--need' in sys.argv and need:
        open(sys.argv[sys.argv.index('--need') + 1], 'w').write(''.join('%08x\n' % v for v in sorted(need)))

if __name__ == '__main__':
    main()
