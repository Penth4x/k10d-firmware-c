#!/usr/bin/env python3
"""cast_call_args.py -- cast each argument of a call to the callee's declared parameter type, in the given files.

Recovered functions come from Ghidra with its own idea of each callee's parameter types; the tree's prototypes
(cpu/include/funcs.h) often disagree on int vs pointer, and fcc refuses (E4167B). On FR every int, pointer and
narrower scalar argument travels in the same 32-bit register, so a cast changes nothing at run time -- it only
states the type the callee was declared with. Only scalar and pointer parameters are cast; a callee with a
float / double / struct / variadic parameter is left alone (there a cast could change the value or the ABI).
Every call to a prototyped function gets each argument written (TYPE)(arg); arguments already carrying a cast to
exactly that type are left. DRY RUN unless --apply.
  cast_call_args.py FILE.c ... [--apply]
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
SCALAR = re.compile(r'^(const\s+)?(unsigned\s+|signed\s+)?(u?int(8|16|32)_t|int|uint|ushort|short|char|uchar|byte|'
                    r'long|ulong|bool|size_t|uintptr_t|intptr_t|code|cls_\w+|void|undefined\d?)(\s*\*+\s*\w*|\s+\w+)?\s*$')

def prototypes():
    out = {}
    for line in open(os.path.join(ROOT, 'cpu', 'include', 'funcs.h'), errors='replace'):
        m = re.match(r'\s*[\w\s\*]+?\b(\w+)\s*\((.*)\)\s*;', line.split('/*')[0])
        if not m: continue
        ps = [p.strip() for p in m.group(2).split(',')] if m.group(2).strip() not in ('', 'void') else []
        if any(p == '...' or re.search(r'\b(float|double)\b', p) for p in ps): continue
        types = []
        for p in ps:
            pm = re.match(r'^(.*?[\*\s])(\w+)$', p)            # drop the parameter name (`char *p`, `int p`)
            t = pm.group(1) if pm and pm.group(1).strip() else p
            t = re.sub(r'\s+', ' ', t).strip()
            if not t or not SCALAR.match(t + ' x'): types = None; break
            types.append(t)
        if types is not None: out[m.group(1)] = types
    return out

def split_args(s):
    """top-level comma split of an argument list"""
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([': depth += 1
        elif ch in ')]': depth -= 1
        if ch == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += ch
    if cur.strip() or out: out.append(cur)
    return out

def rewrite(t, protos):
    n = 0; i = 0; res = []
    rx = re.compile(r'\b(%s)\s*\(' % '|'.join(sorted(map(re.escape, protos), key=len, reverse=True)))
    while True:
        m = rx.search(t, i)
        if not m: res.append(t[i:]); break
        # skip a declaration/definition: the name preceded by a type at line start
        line_start = t.rfind('\n', 0, m.start()) + 1
        if re.match(r'\s*[\w\s\*]+$', t[line_start:m.start()]) and not re.match(r'\s*(return|else)\b', t[line_start:m.start()]) \
           and t[line_start:m.start()].strip() not in ('', '='):
            pre = t[line_start:m.start()].strip()
            if re.match(r'^[A-Za-z_][\w\s\*]*$', pre) and not pre.endswith(('=', '(', ',', 'return')):
                res.append(t[i:m.end()]); i = m.end(); continue
        j = m.end(); depth = 1
        while j < len(t) and depth:
            if t[j] == '(': depth += 1
            elif t[j] == ')': depth -= 1
            j += 1
        args = split_args(t[m.end():j - 1])
        types = protos[m.group(1)]
        if len(args) != len(types):
            res.append(t[i:j]); i = j; continue
        new = []
        for a, ty in zip(args, types):
            s = a.strip()
            if s.startswith('(%s)' % ty) or not s: new.append(a); continue
            new.append('(%s)(%s)' % (ty, s)); n += 1
        res.append(t[i:m.end()] + ','.join(new) + ')'); i = j
    return ''.join(res), n

def main():
    files = [a for a in sys.argv[1:] if not a.startswith('--')]; apply = '--apply' in sys.argv
    protos = prototypes(); tot = 0
    for f in files:
        t = open(f).read(); t2, n = rewrite(t, protos)
        if n:
            tot += n; print('%-60s %d argument(s) cast' % (os.path.basename(f), n))
            if apply: open(f, 'w').write(t2)
    print('%d casts%s' % (tot, '' if apply else ' -- DRY RUN'))

if __name__ == '__main__':
    main()
