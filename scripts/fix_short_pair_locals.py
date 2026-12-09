#!/usr/bin/env python3
"""fix_short_pair_locals.py -- widen a 4-byte stack local that is used as a TWO-word pair.

The decompiler declares `uint8_t X [4]` for a stack slot whose callee/copy loop treats it as two
words (X+0, X+4). In stock's frame the second word is simply the next slot, so the code works there;
under fcc's (or GCC's) layout X+4 is some other local. GCC -Warray-bounds reports it as
"array subscript 1 is outside array bounds of 'uint8_t[4]'" / "at offset 4 into object 'X' of size 4".

Fix (only when it is safe): declare `uint32_t X[2]` and keep every byte-offset expression a byte
offset (`X + n` -> `(uint8_t *)X + n`). Safe means the variable that stock keeps in the NEXT slot
(Ghidra names encode the frame offset: local_5c -> next is *_58) is never READ on its own -- if it
is, the code relies on the overlap and needs a hand fix, so the function is reported and skipped.

Usage: fix_short_pair_locals.py <gcc-warnings-dir> [--apply] [--root REPO]
"""
import argparse, glob, os, re, sys

WARN = re.compile(r"(cpu/src/[^:]+\.c):\d+:\d+: warning: array subscript 1 is outside array bounds of "
                  r"'uint8_t\[4\]'")
NOTE = re.compile(r"note: at offset 4 into object '([A-Za-z_]\w*)' of size 4")
SLOT = re.compile(r"^(?:local|[a-z]*Stack)_([0-9a-f]+)$")


def candidates(wdir):
    out = {}
    for w in glob.glob(os.path.join(wdir, '*.w')):
        lines = open(w, errors='replace').read().splitlines()
        for i, l in enumerate(lines):
            m = WARN.search(l)
            if not m:
                continue
            for n in lines[i + 1:i + 4]:
                mm = NOTE.search(n)
                if mm:
                    out.setdefault(m.group(1), set()).add(mm.group(1))
                    break
    return out


def check_and_fix(src, name):
    """(new_text | None, reason)"""
    s = open(src).read()
    decl = re.compile(r'^(\s*)uint8_t\s+' + re.escape(name) + r'\s*\[\s*4\s*\]\s*;', re.M)
    if len(decl.findall(s)) != 1:
        return None, 'declaration not found once'
    # byte indexing X[i] would change meaning once X is uint32_t[]
    if re.search(r'\b' + re.escape(name) + r'\s*\[', decl.sub('', s)):
        return None, 'indexed as an array'
    m = SLOT.match(name)
    if not m:
        return None, 'name carries no frame offset'
    nxt = '%x' % (int(m.group(1), 16) - 4)
    # every variable stock keeps in the next slot: local_58, uStack_58, auStack_58, ...
    nxt_vars = set(re.findall(r'\b((?:local|[a-z]*Stack)_' + nxt + r')\b', s))
    for v in nxt_vars:
        uses = [u for u in re.finditer(r'\b' + v + r'\b', s)]
        for u in uses:
            before = s[max(0, u.start() - 40):u.start()]
            before = re.sub(r'&\s*\(?\s*\w+\s*\.\s*$', '&', before)   # &_cfg_58.uStack_58 -> address
            line = s[s.rfind('\n', 0, u.start()) + 1:s.find('\n', u.end())]
            if re.match(r'^\s*(uint|int|byte|char|undefined|short|ushort)', line.strip()) or '/*' in line[:line.find(v)]:
                continue                      # its declaration
            if before.endswith('&') or before.endswith('&('):
                continue                      # only its address is taken (a base for offsets)
            return None, 'next slot %s is used on its own: %s' % (v, line.strip()[:90])
    t = decl.sub(lambda mm: '%suint32_t %s[2];   /* a two-word pair: stock\'s next slot is its second word */'
                 % (mm.group(1), name), s, count=1)
    t = re.sub(r'(?<![\w.>])' + re.escape(name) + r'(\s*\+)', r'(uint8_t *)' + name + r'\1', t)
    return t, 'ok (next slot: %s)' % (', '.join(sorted(nxt_vars)) or 'none')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('wdir'); ap.add_argument('--apply', action='store_true')
    ap.add_argument('--root', default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    a = ap.parse_args()
    fixed = skipped = 0
    for src, names in sorted(candidates(a.wdir).items()):
        path = os.path.join(a.root, src)
        for name in sorted(names):
            new, why = check_and_fix(path, name)
            tag = 'FIX ' if new else 'SKIP'
            print('%s %-55s %-12s %s' % (tag, os.path.basename(src)[:-2], name, why))
            if new and a.apply:
                open(path, 'w').write(new)
            fixed += bool(new); skipped += not new
    print('%d fixable, %d need a hand fix%s' % (fixed, skipped, '' if a.apply else ' (dry run)'))


if __name__ == '__main__':
    main()
