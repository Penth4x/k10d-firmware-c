#!/usr/bin/env python3
"""fix_recovered_calls.py -- make calls into functions recovered by add_recovered_functions.py type-check.

A call through a cast address ((*(code *)0x<va>)(...)) took any arguments; once it calls the recovered
function by name, fcc checks it against the Ghidra prototype. For every call to a recovered function
(the prototypes in funcs.h's 'recovered from the original code region' block):
  - each argument is cast to the declared parameter type unless it already is one (FR is 32-bit: a
    pointer/integer cast changes no bits; a narrower parameter takes the low bits as the callee does);
  - a call with fewer arguments becomes an unprototyped call with the same arguments, so the registers it
    never set still carry the caller's values into the callee, as the address call (and stock) did;
  - a call with MORE arguments than the prototype widens the recovered function instead: unused
    uint32_t parameters are appended to its definition and prototype (the callee ignores those
    registers, so nothing changes at run time and no caller's argument is dropped).
Inside recovered functions, Ghidra's undeclared raw globals uRam<addr> become explicit loads.
DRY RUN unless --apply.
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
sys.path.insert(0, '/home/memorai/k10d-re/harness2')
from emit_tree import split_args

FUNCS_H = os.path.join(ROOT, 'cpu', 'include', 'funcs.h')
MARK = '/* recovered from the original code region (add_recovered_functions.py) */'

def protos():
    h = open(FUNCS_H).read(); i = h.find(MARK)
    out = {}
    for line in h[i:].splitlines()[1:]:
        m = re.match(r'\s*([\w\s\*]+?)\b(\w+)\s*\((.*)\)\s*;', line)
        if not m: continue
        params = [] if m.group(3).strip() in ('', 'void') else split_args(m.group(3))
        out[m.group(2)] = (m.group(1).strip(), params)
    return out

def ptype(p):
    """the type part of a parameter declaration 'T *name' -> 'T *'"""
    m = re.match(r'(.*?)(\w+)\s*$', p.strip())
    return re.sub(r'\s+', ' ', m.group(1)).strip() if m else p.strip()

def calls(text, name):
    """(start of args, end of args) for each call name(...) in text"""
    for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += (text[i] == '(') - (text[i] == ')'); i += 1
        if not depth: yield m.end(), i - 1

def main():
    apply = '--apply' in sys.argv
    P = protos()
    files = glob.glob(os.path.join(ROOT, 'cpu', 'src', '*', '*.c'))
    texts = {f: open(f, errors='replace').read() for f in files}
    widen = {}                                       # recovered fn -> number of args its callers pass
    for f, t in texts.items():
        body_at = t.find('\n{')
        for nm, (ret, params) in P.items():
            if nm + '(' not in t: continue
            for a, b in calls(t, nm):
                if a < body_at: continue             # the definition / a prototype
                n = len(split_args(t[a:b])) if t[a:b].strip() else 0
                if n > len(params): widen[nm] = max(widen.get(nm, 0), min(n, 4))
    # widen definitions + prototypes first
    for nm, n in widen.items():
        ret, params = P[nm]
        extra = ['uint32_t param_x%d' % k for k in range(len(params), n)]
        P[nm] = (ret, params + extra)
    edits = 0
    for f, t in texts.items():
        orig = t; body_at = t.find('\n{')
        for nm, (ret, params) in P.items():
            if nm + '(' not in t: continue
            out = []; pos = 0
            for a, b in calls(t, nm):
                if a < body_at:                      # the definition's own parameter list
                    if nm in widen and os.path.basename(f) == nm + '.c':
                        cur = t[a:b].strip()
                        old = [] if cur in ('', 'void') else split_args(cur)
                        out.append(t[pos:a] + ', '.join([x.strip() for x in old] + params[len(old):])); pos = b
                    continue
                args = split_args(t[a:b]) if t[a:b].strip() else []
                new = []
                for k, p in enumerate(params[:len(args)] if len(args) >= len(params) else params[:len(args)]):
                    T = ptype(p); x = args[k].strip()
                    new.append(x if x.startswith('(' + T + ')') or T in ('', 'void') else '(%s)(%s)' % (T, x))
                new += [x.strip() for x in args[len(params):]]
                if len(args) < len(params):
                    # the address call passed fewer arguments: the callee read whatever the caller left in those
                    # registers (as stock does). An unprototyped call keeps exactly that; padding with
                    # __frv_reg_unset would pass 0 (first try: first_boot broke, FUN_10493db4 got r4=0)
                    start = t.rfind(nm, 0, a)
                    out.append(t[pos:start] + '((%s (*)())%s)(' % (ret or 'void', nm) + ', '.join(new)); pos = b
                    continue
                out.append(t[pos:a] + ', '.join(new)); pos = b
            out.append(t[pos:]); t = ''.join(out)
        if os.path.basename(f)[:-2] in P:
            t = re.sub(r'\b([a-z]?)Ram([0-9a-f]{8})\b',
                       lambda m: '(*(volatile %s *)0x%s)' % ({'u': 'uint32_t', 'c': 'int8_t', 's': 'int16_t', 'b': 'uint8_t'}
                                                             .get(m.group(1), 'uint32_t'), m.group(2)), t)
        if t != orig:
            edits += 1
            if apply: open(f, 'w').write(t)
    if apply and widen:
        h = open(FUNCS_H).read()
        for nm in widen:
            ret, params = P[nm]
            h = re.sub(r'^([\w\s\*]+?\b%s\s*\()[^)]*(\)\s*;)' % re.escape(nm),
                       lambda m: m.group(1) + ', '.join(params) + m.group(2), h, flags=re.M)
        open(FUNCS_H, 'w').write(h)
    print('%d files %s; %d recovered functions widened: %s' % (edits, 'edited' if apply else 'to edit', len(widen),
                                                             ', '.join(sorted(widen))[:300]), file=sys.stderr)

if __name__ == '__main__':
    main()
