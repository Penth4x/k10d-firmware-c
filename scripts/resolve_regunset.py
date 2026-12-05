#!/usr/bin/env python3
"""resolve_regunset.py — replace remaining `__frv_reg_unset(N)` call ARGUMENTS with what stock passes.

A placeholder compiles to a real call of a stub (the candidate jumps into ___frv_reg_unset and passes
whatever it returns). For a placeholder at argument position i of `callee(...)`, the register is r(4+i).
The k-th call to callee in the C file is matched with the k-th stock call to callee's address — only when
both make the SAME number of calls to it — and stock's value is found by audit_regunset_subst.classify:
    LITERAL K     -> K
    PARAM rP      -> the caller's parameter for rP (when the C signature declares it)
    FORWARD       -> the caller's own incoming r(4+i) parameter (no write since entry)
    RETVAL / OTHER-> reported for hand work
  resolve_regunset.py [--apply] [--list]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import audit_regunset_subst as A
from emit_tree import split_args

def RF_nm(caller_va, call_pc):
    import fix_retval_forward as RF
    t = RF.prev_call_target(caller_va, call_pc)
    return A.frdis.nm(t) if t else None

def returns_value(name):
    global PROTOS
    if PROTOS is None: PROTOS = open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h')).read()
    m = re.search(r'^(.*?)\b%s\s*\(' % re.escape(name), PROTOS, re.M)
    return bool(m) and m.group(1).strip() != 'void'

PROTOS = None
def callee_param_type(name, i):
    global PROTOS
    if PROTOS is None: PROTOS = open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h')).read()
    m = re.search(r'\b%s\s*\(([^)]*)\)\s*;' % re.escape(name), PROTOS)
    if not m: return None
    ps = split_args(m.group(1))
    if i >= len(ps): return None
    t = re.sub(r'\s*\b\w+\s*$', '', ps[i].strip()).strip()
    return t or None

def main():
    apply = '--apply' in sys.argv
    name2va = {n: va for n, va, p in A.K.all_entries(asm=True) if A.K.entries(p)[0][1] == va}
    tally = {}; report = []; nfix = 0
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        text = open(p, encoding='utf-8', errors='replace').read()
        if '__frv_reg_unset(' not in text: continue
        hm = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', text)
        if not hm: continue
        fname, caller_va = hm.group(1), int(hm.group(2), 16)
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fname), text)
        params = [re.findall(r'(\w+)\s*$', x.strip())[0] if re.findall(r'(\w+)\s*$', x.strip()) else None
                  for x in split_args(sig.group(1))] if sig and sig.group(1).strip() not in ('', 'void') else []
        insns = None; edits = []; drops = []
        body_from = text.find('@end */')
        for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(', text[body_from:]):
            cm = m.group(1)
            if cm not in name2va: continue
            tc = A.calls(text, cm)
            for k, (a, b, args) in enumerate(tc):
                if a != body_from + m.end(): continue
                hit = [ai for ai, x in enumerate(args) if re.fullmatch(r'\s*__frv_reg_unset\(\d\)\s*', x)]
                if not hit: continue
                if insns is None: insns = A.stock_insns(caller_va)
                sc = A.stock_calls(insns, name2va[cm])
                if len(sc) != len(tc):
                    for ai in hit:
                        tally['UNMATCHED'] = tally.get('UNMATCHED', 0) + 1
                        report.append('UNMATCHED %s %s() C calls %d, stock %d' % (os.path.basename(p), cm, len(tc), len(sc)))
                    continue
                new = list(args); changed = False
                for ai in hit:
                    kind, val = A.classify(insns, sc[k], 'r%d' % (4 + ai))
                    rep = None
                    if kind == 'LITERAL': rep = '0x%x' % val if val >= 0 else str(val)
                    elif kind == 'PARAM':
                        i = int(val[1:]) - 4
                        if i < len(params) and params[i]: rep = params[i]
                    elif kind == 'FORWARD':
                        if ai < len(params) and params[ai]: rep = params[ai]
                    elif kind == 'FIELD':
                        i = int(val[0][1:]) - 4
                        if i < len(params) and params[i]: rep = '*(uint32_t *)((uint8_t *)%s + 0x%x)' % (params[i], val[1])
                    elif kind == 'RETVAL' and ai == 0:
                        # stock passes the previous call's r4: nest the producer when C has it as the bare
                        # statement right before this call (call_two_unnamed_helpers_104b3dda, t31 #6819)
                        prod = RF_nm(caller_va, insns[sc[k]][0])
                        line0 = text.rfind('\n', 0, a)
                        pm = re.search(r'\n([ \t]*)%s\s*\(([^;]*)\);[ \t]*$' % re.escape(prod), text[:line0]) if prod else None
                        if pm and returns_value(prod):
                            rep = '%s(%s)' % (prod, pm.group(2).strip()); drops.append((pm.start(), pm.end()))
                    tally[kind if rep else kind + '-unresolved'] = tally.get(kind if rep else kind + '-unresolved', 0) + 1
                    if rep and kind in ('PARAM', 'FORWARD'):
                        ty = callee_param_type(cm, ai)
                        if ty: rep = '(%s)%s' % (ty, rep)      # the parameter's own type may differ
                    if rep: new[ai] = rep; changed = True
                    else: report.append('%-8s %s %s() call#%d arg%d  stock: %s' % (kind, os.path.basename(p), cm, k, ai + 1, val))
                if changed: edits.append((a, b, ','.join(new)))
        if edits:
            for a, b, s in sorted(edits + [(x, y, None) for x, y in drops], reverse=True):
                text = text[:a] + (s if s is not None else '') + text[b:]
            nfix += len(edits)
            if apply: open(p, 'w', encoding='utf-8').write(text)
    for r in report[:None if '--list' in sys.argv else 30]: print('  ' + r)
    print('resolve_regunset: %s; %d call(s) rewritten%s' % (tally, nfix, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
