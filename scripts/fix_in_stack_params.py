#!/usr/bin/env python3
"""fix_in_stack_params.py — Ghidra's `in_stack_N` become real stack parameters; callers pass what they
wrote into their outgoing-argument area.

Ghidra names a function's own incoming stack argument at byte offset N from the entry SP `in_stack_N` and
the C keeps it as an UNINITIALISED local (chain_two_helper_calls_10495c06/_10495c2e forwarded garbage
width/height: 640x480 became 2x2, t2 #836 / t42 #695). Stack slot N/4 is parameter 5 + N/4; N%4 = 2 / 3 is
the low halfword / byte of that slot (big-endian).

Callee: each in_stack_N (N < 0x10) becomes the parameter at position 4 + N/4 (named param_<5+N/4>, typed
from the local), missing earlier positions filled with `uint32_t param_K`; funcs.h follows.
Caller: a call that now passes too few arguments gets, for each missing stack slot, the value the caller
stored into its outgoing area just before the call — `*(T *)((int)P + K) = V;` with K/4 == slot, scanning
back to the previous call — else a visible __frv_reg_unset(0) placeholder. Register positions that were
missing get __frv_reg_unset(N).
  fix_in_stack_params.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
from emit_tree import split_args
import audit_regunset_subst as A

KW = ('return', 'goto', 'case', 'sizeof', 'if', 'while', 'for', 'switch')

def main():
    apply = '--apply' in sys.argv
    fh = os.path.join(ROOT, 'cpu', 'include', 'funcs.h'); protos = open(fh).read()
    files = sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')))
    texts = {p: open(p, encoding='utf-8', errors='replace').read() for p in files}
    newar = {}; nf = 0; skipped = []
    for p, t in texts.items():
        decls = [(m.group(1).strip(), m.group(2), int(m.group(3), 16), m) for m in
                 re.finditer(r'^[ \t]+([\w ]+?\s*\**)\s*(in_stack_([0-9a-f]{8}))\s*;[ \t]*\n', t, re.M)
                 if m.group(1).strip() not in KW]
        if not decls: continue
        if any(n >= 0x10 for _, _, n, _ in decls):
            skipped.append(os.path.basename(p)); continue
        hm = re.search(r'@k10d (\S+) @', t)
        if not hm: continue
        fn = hm.group(1)
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fn), t)
        if not sig: continue
        params = [] if sig.group(1).strip() in ('', 'void') else [x.strip() for x in split_args(sig.group(1))]
        slots = {}
        for ty, name, n, m in decls: slots[n // 4] = (ty, name)
        top = 4 + max(slots) + 1
        new = list(params)
        for i in range(len(params), top):
            if i < 4: new.append('uint32_t param_%d' % (i + 1)); continue
            s = i - 4
            if s in slots:
                ty = slots[s][0]
                new.append('%s%sparam_%d' % (ty, '' if ty.endswith('*') else ' ', i + 1))
            else:
                new.append('uint32_t param_%d' % (i + 1))
        if len(params) > 4 and any((4 + s) < len(params) for s in slots):
            skipped.append(os.path.basename(p) + ' (signature already has stack params)'); continue
        body = t
        for ty, name, n, m in decls:
            body = re.sub(r'^[ \t]+[\w ]+?\s*\**\s*%s\s*;[ \t]*\n' % name, '', body, count=1, flags=re.M)
            body = re.sub(r'\b%s\b' % name, 'param_%d' % (5 + n // 4), body)
        sig2 = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fn), body)
        body = body[:sig2.start(1)] + ','.join(new) + body[sig2.end(1):]
        texts[p] = body; nf += 1; newar[fn] = len(new)
        pm = re.search(r'^([^\n;]*\b%s\s*\()([^)]*)(\)\s*;)' % re.escape(fn), protos, re.M)
        if pm: protos = protos[:pm.start(2)] + ','.join(new) + protos[pm.end(2):]
    # callers
    npad = nfound = 0
    for p, t in texts.items():
        body_from = t.find('@end */'); changed = False
        for fn, ar in newar.items():
            if fn + '(' not in t: continue
            for a, b, args in sorted(A.calls(t, fn), reverse=True):
                if a < body_from: continue
                if re.search(r'[\w*]\s+%s\s*\($' % re.escape(fn), t[max(0, a - 120):a]): continue
                args = [x for x in args if x.strip()]
                if len(args) >= ar: continue
                # the stretch since the previous call statement (outgoing-area stores live there)
                line0 = t.rfind(';', body_from, t.rfind('\n', 0, a))
                back = t[body_from:a]
                stmts = back.split(';')
                outgoing = {}
                for st in reversed(stmts[-12:]):
                    mm = re.search(r'\*\((\w+(?: \w+)?)\s*\*\)\(\(int\)(\w+) \+ (\d+)\)\s*=\s*(.+)$', st.strip(), re.S)
                    if mm:
                        k = int(mm.group(3)); outgoing.setdefault(k // 4, '(%s)(%s)' % (mm.group(1), mm.group(4).strip()))
                        continue
                    if re.search(r'\b[A-Za-z_]\w*\s*\([^)]*\)\s*$', st.strip()) and not st.strip().startswith(KW):
                        break                                     # a previous call: stop
                for i in range(len(args), ar):
                    if i < 4: args.append('__frv_reg_unset(%d)' % (4 + i)); continue
                    if (i - 4) in outgoing: args.append(outgoing[i - 4]); nfound += 1
                    else: args.append('__frv_reg_unset(0)')
                t = t[:a] + ','.join(x.strip() for x in args) + t[b:]; changed = True; npad += 1
        if changed: texts[p] = t
    if apply:
        for p, t in texts.items():
            if t != open(p, encoding='utf-8', errors='replace').read(): open(p, 'w', encoding='utf-8').write(t)
        open(fh, 'w').write(protos)
    for s in skipped: print('  SKIP ' + s)
    print('fix_in_stack_params: %d function(s) widened, %d caller(s) padded, %d stack arg(s) taken from the outgoing area%s'
          % (nf, npad, nfound, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
