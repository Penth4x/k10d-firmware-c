#!/usr/bin/env python3
"""fix_reg_in_params.py — Ghidra's `rN_in` placeholders become real parameters.

Ghidra names an incoming argument register it could not tie to a declared parameter `r4_in`..`r7_in` and the
C keeps it as an UNINITIALISED local: forward_four_args_to_helper(void) passed four stack-garbage values
to init_event_handler_context. 164 functions.

For each function: rN_in (N = 4..7) is the parameter at position N-4. Positions the signature already has:
the placeholder is renamed to that parameter. Missing positions are appended (named rN_in, typed from the
local's declaration; skipped positions in between get `uint32_t param_K`). funcs.h follows. C callers that
now pass too few arguments are padded with __frv_reg_unset(N) — resolve_regunset.py then fills them from
stock's dataflow; the rest stay visible placeholders.
  fix_reg_in_params.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.path.insert(0, '/home/memorai/k10d-re/harness2')
from emit_tree import split_args
import audit_regunset_subst as A

def main():
    apply = '--apply' in sys.argv
    fh = os.path.join(ROOT, 'cpu', 'include', 'funcs.h'); protos = open(fh).read()
    files = sorted(glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c')))
    texts = {p: open(p, encoding='utf-8', errors='replace').read() for p in files}
    newarity = {}; nfun = 0
    for p, t in texts.items():
        decls = {m.group(2): (m.group(1).strip(), m) for m in re.finditer(r'^[ \t]+([\w ]+?\s*\**)\s*(r[4-7]_in)\s*;[ \t]*\n', t, re.M) if m.group(1).strip() not in ('return', 'goto')}
        if not decls: continue
        hm = re.search(r'@k10d (\S+) @', t)
        if not hm: continue
        fn = hm.group(1)
        sig = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fn), t)
        if not sig: continue
        params = [] if sig.group(1).strip() in ('', 'void') else [x.strip() for x in split_args(sig.group(1))]
        names = [re.findall(r'(\w+)\s*$', x)[0] for x in params]
        top = max(int(n[1]) for n in decls) - 3
        new = list(params)
        for i in range(len(params), top):
            r = 'r%d_in' % (4 + i)
            if r in decls:
                ty = decls[r][0]
                new.append('%s%s%s' % (ty, '' if ty.endswith('*') else ' ', r))
            else:
                new.append('uint32_t param_%d' % (i + 1))
        body = t
        # placeholders whose position the signature already covered: rename to that parameter
        for r in decls:
            i = int(r[1]) - 4
            if i < len(params): body = re.sub(r'\b%s\b' % r, names[i], body)
        # drop the local declarations
        for r, (ty, m) in decls.items():
            body = re.sub(r'^[ \t]+[\w ]+?\s*\**\s*%s\s*;[ \t]*\n' % r, '', body, count=1, flags=re.M)
        sig2 = re.search(r'\b%s\s*\(([^)]*)\)\s*\{' % re.escape(fn), body)
        body = body[:sig2.start(1)] + ','.join(new) + body[sig2.end(1):]
        texts[p] = body; nfun += 1
        if len(new) != len(params):
            newarity[fn] = len(new)
            pm = re.search(r'^([^\n;]*\b%s\s*\()([^)]*)(\)\s*;)' % re.escape(fn), protos, re.M)
            if pm: protos = protos[:pm.start(2)] + ','.join(new) + protos[pm.end(2):]
    # pad C callers
    npad = 0
    for p, t in texts.items():
        body_from = t.find('@end */')
        changed = False
        for fn, ar in newarity.items():
            if fn + '(' not in t: continue
            for a, b, args in sorted(A.calls(t, fn), reverse=True):
                if a < body_from: continue
                if re.search(r'[\w*]\s+%s\s*\($' % re.escape(fn), t[max(0, a - 120):a]): continue   # the definition
                args = [x for x in args if x.strip()]
                if len(args) >= ar: continue
                args += ['__frv_reg_unset(%d)' % (4 + i) for i in range(len(args), ar)]
                t = t[:a] + ','.join(args) + t[b:]; changed = True; npad += 1
        if changed: texts[p] = t
    if apply:
        for p, t in texts.items():
            if t != open(p, encoding='utf-8', errors='replace').read(): open(p, 'w', encoding='utf-8').write(t)
        open(fh, 'w').write(protos)
    print('fix_reg_in_params: %d function(s), %d widened, %d caller(s) padded%s' % (nfun, len(newarity), npad, '' if apply else ' (dry run)'))

if __name__ == '__main__':
    main()
