#!/usr/bin/env python3
"""check_vcall_forward.py — virtual calls that drop arguments their function forwards unchanged.

invoke_virtual_slot_two_1049467c(param_1, param_x1) calls slot 2 with only `this`; stock leaves r5 (=
param_x1) untouched, so the slot-2 method receives it (0x190003f, a setting id). Ghidra emits vtable calls
with the arguments it could see; forwarded registers are invisible to it (t2 #779).

For each C function: walk stock from entry; at each call through a vtable (`ld @(r13,r12),r12` then
`call @r12`), the argument registers r5..r7 not written since entry are forwarded. The k-th vtable call
in stock is matched with the k-th `.fn)(` call in the C (only when both counts agree); reported when C
passes fewer arguments than (1 + highest forwarded register - r4). --apply appends the forwarded
parameters (the C parameter for that register) when the C signature declares them.
  check_vcall_forward.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
import audit_regunset_subst as A
from emit_tree import split_args

def stock_vcalls(va):
    ins = A.stock_insns(va, 0x3000); written = set(); out = []
    for k, (pc, t, L) in enumerate(ins):
        if t.startswith('call'):
            vt = k >= 1 and re.match(r'ld @\(r13,r12\),r12', ins[k - 1][1] if k >= 1 else '') or \
                 any(re.match(r'ld @\(r13,r12\),r12', ins[j][1]) for j in range(max(0, k - 4), k))
            ds = ins[k + 1][1] if t.startswith('call:d') and k + 1 < len(ins) else ''
            w = set(written)
            mds = re.search(r',(r[4-7])$', ds)
            if mds and not ds.startswith(('st', 'cmp')): w.add(mds.group(1))
            if vt and '@r12' in t:
                out.append([r for r in ('r5', 'r6', 'r7') if r not in w])
            written |= {'r4', 'r5', 'r6', 'r7'}          # a call clobbers them
            continue
        m = re.search(r',(r[4-7])$', t)
        if m and not t.startswith(('st', 'cmp', 'btst')): written.add(m.group(1))
    return out

def main():
    apply = '--apply' in sys.argv; rows = []; nfix = 0
    for p in sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))):
        t = open(p, encoding='utf-8', errors='replace').read()
        if '].fn)' not in t: continue
        hm = re.search(r'@k10d (\S+) @ 0x([0-9a-f]+)', t)
        if not hm: continue
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(hm.group(1)), t)
        params = []
        if sig and sig.group(1).strip() not in ('', 'void'):
            for x in split_args(sig.group(1)):
                w = re.findall(r'(\w+)\s*$', x.strip()); params.append(w[0] if w else None)
        sv = stock_vcalls(int(hm.group(2), 16))
        cv = []
        for m in re.finditer(r'\]\.fn\)\s*\(', t):
            a = m.end(); j, d = a, 1
            while j < len(t) and d:
                d += (t[j] == '(') - (t[j] == ')'); j += 1
            cv.append((a, j - 1, [x for x in split_args(t[a:j - 1]) if x.strip()]))
        if len(sv) != len(cv): continue
        edits = []
        for (a, b, args), fwd in zip(cv, sv):
            if not fwd: continue
            need = max(int(r[1]) for r in fwd) - 3
            if len(args) >= need: continue
            # append forwarded parameters in order while the C signature declares them
            add = []
            for i in range(len(args), need):
                reg = 'r%d' % (4 + i)
                pn = params[i] if i < len(params) else None
                if reg not in fwd or not pn: break
                add.append(pn)
            rows.append('%s  vcall passes %d, stock forwards %s  -> add %s' % (os.path.basename(p), len(args), fwd, add or None))
            if add: edits.append((a, b, args + add))
        if edits:
            for a, b, args in sorted(edits, reverse=True): t = t[:a] + ','.join(x.strip() for x in args) + t[b:]
            nfix += len(edits)
            if apply: open(p, 'w', encoding='utf-8').write(t)
    for r in [r for r in rows if not r.endswith("None")][:None if "--list" in sys.argv else 40]: print('  ' + r)
    print('check_vcall_forward: %d short vcall(s), %d widened%s' % (len(rows), nfix, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
