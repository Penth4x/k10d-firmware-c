#!/usr/bin/env python3
"""fix_retval_forward.py — pass the producer's RESULT where stock does (audit_regunset_subst RETVAL rows).

Shape fixed (the only one): C has a bare statement `producer(args);` immediately followed by a statement
calling `callee(..., param_K, ...)`, while stock calls producer, keeps its r4 result, and calls callee
with it (no write of the argument register in between). The bare call and the parameter become
`callee(..., producer(args), ...)` — the casts around the parameter are kept. Only when the producer's
prototype returns a value (a `void` producer means the prototype or the site needs a human).
  fix_retval_forward.py rows.json [--apply]       (rows.json from audit_regunset_subst.py --json)
"""
import json, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import frdis, k10d_headers as K
from emit_tree import split_args

def prev_call_target(caller_va, call_pc):
    pc, prev, r12 = caller_va, None, None
    while pc < call_pc:
        t, L = frdis.dis1(pc)
        m = re.match(r'ldi:32 #0x([0-9a-f]{8}).*,r12$', t)
        if m: r12 = int(m.group(1), 16)
        if t.startswith('call'):
            m = re.search(r'0x([0-9a-f]{8})', t)
            prev = int(m.group(1), 16) if m else (r12 if '@r12' in t else None)
        pc += L
    return prev

def main():
    rows = [r for r in json.load(open(sys.argv[1])) if r['kind'] == 'RETVAL']
    apply = '--apply' in sys.argv
    va2name = {va: n for n, va, p in K.all_entries(asm=True)}
    protos = open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h')).read()
    def returns_value(n):
        m = re.search(r'^(.*?)\b%s\s*\(' % re.escape(n), protos, re.M)
        return bool(m) and m.group(1).strip() != 'void'
    texts = {}; nfix = skipped = 0
    for r in rows:
        prod = va2name.get(prev_call_target(r['caller_va'], r['call_pc']))
        if not prod or not returns_value(prod): skipped += 1; continue
        p = r['path'] if os.path.isabs(r['path']) else os.path.join(ROOT, r['path'])
        t = texts.get(p) or open(p, encoding='utf-8', errors='replace').read()
        m = re.search(r'\n([ \t]*)%s\s*\(([^;]*)\);[ \t]*\n([^\n]*?\b%s\s*\()' % (re.escape(prod), re.escape(r['callee'])), t)
        if not m: skipped += 1; continue
        a = m.end(3); i, d = a, 1
        while i < len(t) and d:
            d += (t[i] == '(') - (t[i] == ')'); i += 1
        args = split_args(t[a:i - 1])
        ai = r['arg']
        if ai >= len(args) or not re.fullmatch(r'[\s()\w*]*\bparam_\d\b[\s)]*', args[ai]):
            skipped += 1; continue
        # C leaves argument evaluation order unspecified: never nest beside another argument that calls
        if any(re.search(r'\b[A-Za-z_]\w*\s*\(', x) for j, x in enumerate(args) if j != ai):
            skipped += 1; continue
        args[ai] = re.sub(r'\bparam_\d\b', '%s(%s)' % (prod, m.group(2).strip()), args[ai], count=1)
        t = t[:m.start()] + '\n' + m.group(3) + ','.join(args) + t[i - 1:]
        texts[p] = t; nfix += 1
    if apply:
        for p, t in texts.items(): open(p, 'w', encoding='utf-8').write(t)
    print('fix_retval_forward: %d site(s) nested%s, %d skipped' % (nfix, '' if apply else ' (dry run)', skipped))

if __name__ == '__main__':
    main()
