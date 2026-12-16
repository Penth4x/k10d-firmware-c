#!/usr/bin/env python3
"""check_dead_stack_args.py -- find stack arguments the decompiler turned into writes to a dead local array.

Ghidra sometimes renders a call's stack-passed arguments (5th and later on FR) not as arguments but as stores into
a local array that is never read:

    uint8_t auStack_18[8];  puVar5 = auStack_18;
    *(uint16_t *)(puVar5 + 2) = 8;          <- really argument 5
    *(uint16_t *)(puVar5 + 6) = 0x10;       <- really argument 6
    (*pcVar2)(a, b, c, d);                   <- the call passes only 4

fcc happened to place such an array on the outgoing argument slots, so the stock behaviour survived by accident;
gcc's dead-store elimination deletes the stores and the callee reads garbage (d349: first_boot screen 14, a
695 MB fill). Every such site is a bug, whatever the compiler does today.

A function is flagged when a local array (any C array declared in the body) is WRITTEN -- directly, or through
an alias pointer assigned from it -- and its contents are never READ: no load through it, and its address never
escapes (passed to a call, stored, returned). Each finding lists the function's calls with their argument
counts; a call passing 4 or fewer arguments next to the dead writes is the dropped call.

  check_dead_stack_args.py [--tree cpu|companion] [files...]     exit 1 when anything is flagged
"""
import argparse, glob, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
DECL = re.compile(r'^\s*(?:unsigned\s+|signed\s+)?\w+\s+(\w+)\s*\[\s*(\w+)\s*\]\s*;', re.M)

def strip_comments(t):
    return re.sub(r'/\*.*?\*/|//[^\n]*', ' ', t, flags=re.S)

def calls(body):
    """(text, argument count) for every call expression in the body (best effort, nesting-aware)"""
    out = []
    for m in re.finditer(r'(\(\*\s*\w+\s*\)|\(\s*\([^()]*\(\s*\*\s*\)\s*\([^()]*\)\s*\)\s*\w+\s*\)|\b[A-Za-z_]\w*)\s*\(', body):
        name = m.group(1)
        if name in ('if', 'while', 'for', 'switch', 'return', 'sizeof'): continue
        i = m.end(); depth = 1; j = i
        while j < len(body) and depth:
            depth += {'(': 1, ')': -1}.get(body[j], 0); j += 1
        inner = body[i:j - 1].strip()
        n = 0 if not inner else 1 + sum(1 for k, ch in enumerate(inner) if ch == ',' and inner[:k].count('(') == inner[:k].count(')'))
        out.append((re.sub(r'\s+', ' ', body[m.start():j])[:90], n))
    return out

def check(path):
    t = strip_comments(open(path, encoding='latin-1').read())
    found = []
    for fm in re.finditer(r'^[A-Za-z_][\w \*]*?\b(\w+)\s*\(([^;{]*)\)\s*\{', t, re.M):
        start = fm.end(); depth = 1; k = start
        while k < len(t) and depth:
            depth += {'{': 1, '}': -1}.get(t[k], 0); k += 1
        body = t[start:k - 1]
        for dm in DECL.finditer(body):
            arr = dm.group(1)
            rest = body[:dm.start()] + body[dm.end():]
            # a member of a frame struct (_frm.auStack_28): live only if the STRUCT's address escapes (&_frm passed
            # to a callee or stored), which is how a callee legitimately reads past it. A frame struct whose address
            # never escapes is the same dead-stack-arg pattern in disguise (d349: 15 such sites hid behind this).
            owners = set(re.findall(r'\b(\w+)\s*\.\s*%s\b' % re.escape(arr), rest))
            if owners and any(re.search(r'&\s*\(?\s*%s\b' % re.escape(o), body) for o in owners):
                continue
            # alias pointers: p = arr;  p = (T *)arr;  p = &arr[0];
            aliases = set(re.findall(r'\b(\w+)\s*=\s*(?:\([^()]*\)\s*)?&?\s*(?:\w+\s*\.\s*)?%s\b(?:\s*\[\s*0\s*\])?\s*;' % re.escape(arr), rest))
            names = {arr} | aliases
            writes = reads = 0
            for nm in names:
                for u in re.finditer(r'\b%s\b' % re.escape(nm), rest):
                    line_s = rest.rfind('\n', 0, u.start()) + 1; line_e = rest.find('\n', u.end())
                    line = rest[line_s:line_e if line_e >= 0 else len(rest)]
                    before = rest[line_s:u.start()]
                    if re.match(r'^\s*(?:const\s+|volatile\s+|unsigned\s+|signed\s+)*\w+[\s\*]+%s\s*(?:\[[^\]]*\])?\s*;\s*$' % re.escape(nm), line):
                        continue                                        # its declaration
                    after = rest[u.end():line_e if line_e >= 0 else len(rest)]
                    if (re.match(r'\s*\w+\s*=\s*(?:\([^()]*\)\s*)?&?\s*(?:\w+\s*\.\s*)?$', before) and nm == arr
                            and re.match(r'\s*(?:\[\s*0\s*\])?\s*;', after)):
                        continue                                        # the alias assignment itself (p = arr;)
                    if re.match(r'^\s*\w+\s*=', line) and re.match(r'^\s*%s\s*=' % re.escape(nm), line):
                        continue                                        # re-pointing the alias
                    lhs = line.split('=', 1)[0] if re.search(r'[^=!<>]=[^=]', line) else ''
                    if lhs and re.search(r'\b%s\b' % re.escape(nm), lhs) and '==' not in lhs:
                        writes += 1                                     # *(T *)(p + off) = v;   arr[i] = v;
                    else:
                        reads += 1                                      # loaded, compared, passed, stored...
            if writes and not reads:
                cs = calls(body)
                found.append((fm.group(1), arr, sorted(aliases), writes, [c for c in cs if c[1] <= 4]))
    return found

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tree', default='cpu'); ap.add_argument('files', nargs='*')
    a = ap.parse_args()
    files = a.files or sorted(glob.glob(os.path.join(ROOT, a.tree, 'src', '*', '*.c')))
    n = 0
    for p in files:
        for fn, arr, al, w, cs in check(p):
            n += 1
            print('%s: %s: %s%s written %d time(s), never read' % (os.path.relpath(p, ROOT), fn, arr,
                  (' (via %s)' % ', '.join(al)) if al else '', w))
            for c, k in cs[:6]: print('      call with %d arg(s): %s' % (k, c))
    print('%d dead stack array(s) in %d file(s) checked' % (n, len(files)), file=sys.stderr)
    sys.exit(1 if n else 0)

if __name__ == '__main__':
    main()
