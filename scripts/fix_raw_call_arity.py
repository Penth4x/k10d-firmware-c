#!/usr/bin/env python3
"""fix_raw_call_arity.py — calls through a raw code address that pass fewer register arguments than
the stock callee reads.

`(*(code *)0xADDR)(...)` has no prototype, so nothing ever checked its argument count against the
callee (initialize_object_subsystem_104eb5da called 0x104e0d42 with 2 arguments; it stores r6 as
field +0x40 -> a stack address there -> t31 jumped to 0x30003000).

needed = the highest of r4..r7 the stock callee reads before writing, or forwards unchanged to its
first call (check_asm_forward_arity.scan). For each raw call with fewer arguments, the missing ones
are taken from the stock CALLER's dataflow at the matching call (k-th call to that address in the C
file <-> k-th in stock, only when both counts agree): LITERAL, PARAM, FORWARD, FIELD (as in
audit_regunset_subst.classify). An argument it cannot decide becomes a visible __frv_reg_unset(N).
  fix_raw_call_arity.py [--apply] [--list]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import check_asm_forward_arity as C, audit_regunset_subst as A, fix_retval_forward as RF, frdis
from emit_tree import split_args
RAW = re.compile(r'\(\*\(code \*\)0x([0-9a-f]{8})(?:/\*ROM\*/)?\)\(')

def needed(va, protos):
    reads, written, tgt = C.scan(va)
    need = max(reads) - 3 if reads else 0
    tn = frdis.nm(tgt) if tgt else None
    ta = C.arity(protos, tn) if tn else None
    if ta:
        fwd = [4 + i for i in range(min(ta, 4)) if (4 + i) not in written]    # r4..r7 only
        if fwd: need = max(need, max(fwd) - 3)
    return min(need, 4)

def raw_calls(text, va_hex):
    out = []
    for m in RAW.finditer(text):
        if m.group(1) != va_hex: continue
        a = m.end(); j, d = a, 1
        while j < len(text) and d:
            d += (text[j] == '(') - (text[j] == ')'); j += 1
        if not d: out.append((a, j - 1, [x for x in split_args(text[a:j - 1]) if x.strip()]))
    return out

def main():
    apply = '--apply' in sys.argv
    protos = open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h')).read()
    tally = {}; rows = []; ncalls = 0; need_cache = {}
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        text = open(p, encoding='utf-8', errors='replace').read()
        if '(*(code *)0x' not in text: continue
        hm = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', text)
        if not hm: continue
        caller_va = int(hm.group(2), 16)
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(hm.group(1)), text)
        params = []
        if sig and sig.group(1).strip() not in ('', 'void'):
            for x in split_args(sig.group(1)):
                w = re.findall(r'(\w+)\s*$', x.strip()); params.append(w[0] if w else None)
        insns = None; edits = []; drops = []
        for vh in sorted(set(m.group(1) for m in RAW.finditer(text))):
            va = int(vh, 16)
            if va not in need_cache: need_cache[va] = needed(va, protos)
            nd = need_cache[va]
            tc = raw_calls(text, vh)
            if not any(len(args) < nd for _, _, args in tc): continue
            if insns is None: insns = A.stock_insns(caller_va)
            sc = A.stock_calls(insns, va)
            for k, (a, b, args) in enumerate(tc):
                if len(args) >= nd: continue
                new = list(args)
                for ai in range(len(args), nd):
                    rep = None; kind = 'UNMATCHED'
                    if len(sc) == len(tc):
                        kind, val = A.classify(insns, sc[k], 'r%d' % (4 + ai))
                        if kind == 'LITERAL': rep = '0x%x' % val if val >= 0 else str(val)
                        elif kind == 'PARAM':
                            i = int(val[1:]) - 4
                            if i < len(params) and params[i]: rep = params[i]
                        elif kind == 'FORWARD':
                            if ai < len(params) and params[ai]: rep = params[ai]
                        elif kind == 'FIELD':
                            i = int(val[0][1:]) - 4
                            if i < len(params) and params[i]:
                                rep = '*(uint32_t *)((uint8_t *)%s + 0x%x)' % (params[i], val[1])
                        elif kind == 'RETVAL' and ai == 0:
                            # stock passes the previous call's r4: nest it when C has that producer as a
                            # bare statement right before this call (as fix_retval_forward)
                            prod = frdis.nm(RF.prev_call_target(caller_va, insns[sc[k]][0]) or 0)
                            line0 = text.rfind('\n', 0, a)
                            pm = re.search(r'\n([ \t]*)%s\s*\(([^;]*)\);[ \t]*$' % re.escape(prod), text[:line0]) if prod else None
                            if pm and C.arity(protos, prod) is not None and not re.search(r'^\s*void\b[^\n]*\b%s\s*\(' % re.escape(prod), protos, re.M):
                                rep = '%s(%s)' % (prod, pm.group(2).strip())
                                drops.append((pm.start(), pm.end()))
                    tally[kind if rep else kind + '-placeholder'] = tally.get(kind if rep else kind + '-placeholder', 0) + 1
                    if not rep:
                        rep = '__frv_reg_unset(%d)' % (4 + ai)
                        rows.append('  %-10s %s  0x%s call#%d arg%d' % (kind, os.path.basename(p), vh, k, ai + 1))
                    new.append(rep)
                edits.append((a, b, ','.join(x.strip() for x in new)))
        if edits:
            # the nested producers' own statements go (their spans precede the call they feed)
            for a, b, s in sorted([(a, b, s) for a, b, s in edits] + [(x, y, None) for x, y in drops], reverse=True):
                text = text[:a] + (s if s is not None else '') + text[b:]
            ncalls += len(edits)
            if apply: open(p, 'w', encoding='utf-8').write(text)
    for r in rows[:None if '--list' in sys.argv else 25]: print(r)
    print('fix_raw_call_arity: %d raw call(s) widened; args: %s%s' % (ncalls, tally, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
