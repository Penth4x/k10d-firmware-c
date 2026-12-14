#!/usr/bin/env python3
"""fix_char_signedness.py -- Ghidra's `char` is signed; fcc's plain char is unsigned.

Measured: for `char c = IO8(3); if (c < '\\0')` fcc emits LDUB (zero-extend), CMP #0, BGE -- the branch can
never be taken. update_status_flags_and_call_helpers never saw port 3 bit 7, so the companion reported 0x73
where stock reports 0x77 to the main CPU. Ghidra writes `char` only for signed 8-bit values, and writes
character literals in their signed sense ('\\xff' == -1).

  - the type `char` (not already signed/unsigned) becomes `signed char`, in src and include;
  - a character literal '\\xNN' with NN >= 0x80 becomes its signed value (-1 .. -128): under fcc '\\xff' is
    255 and would no longer equal a signed char holding -1. Literals inside string constants are untouched.

  K10D_TREE=companion python3 scripts/fix_char_signedness.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
TREE = os.environ.get('K10D_TREE', 'companion')
TYPE = re.compile(r'(?<!signed )(?<!unsigned )(?<![\w"\'])\bchar\b(?![\w"\'])')
LIT = re.compile(r"'\\x([89a-fA-F][0-9a-fA-F])'")

def code_spans(t):
    """split text into (is_code, chunk): comments and string literals are not code"""
    out = []; i = 0
    for m in re.finditer(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"', t, re.S):
        out.append((True, t[i:m.start()])); out.append((False, m.group(0))); i = m.end()
    out.append((True, t[i:]))
    return out

def fix(t):
    nt = nl = 0; parts = []
    for code, s in code_spans(t):
        if code:
            s, a = TYPE.subn('signed char', s); s, b = LIT.subn(lambda m: '(%d)' % (int(m.group(1), 16) - 0x100), s)
            nt += a; nl += b
        parts.append(s)
    return ''.join(parts), nt, nl

def main():
    apply = '--apply' in sys.argv; T = L = F = 0
    files = glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c')) + glob.glob(os.path.join(ROOT, TREE, 'include', '*.h'))
    for p in sorted(files):
        t = open(p, errors='replace').read(); new, nt, nl = fix(t)
        if new != t:
            F += 1; T += nt; L += nl
            if apply: open(p, 'w').write(new)
    print('%d files: %d `char` -> `signed char`, %d high char literals -> signed values%s' % (F, T, L, ' (applied)' if apply else ''))

if __name__ == '__main__':
    main()
