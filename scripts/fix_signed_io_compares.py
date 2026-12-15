#!/usr/bin/env python3
"""fix_signed_io_compares.py -- IOn(addr) compared with a negative constant.

IO8/IO16/IO32 read unsigned. Ghidra's globals were often `char`/`short`, so its comparisons use negative
constants: `IO8(0x3c219) == -0x10` after conversion can never be true (it was `DAT_0003c219 == -0x10` on a
char). poll_status_and_transfer_bytes and process_command_stream never took a link command because of it.

  ==, !=  : the constant becomes the unsigned value with the same bits (-0x10 on IO8 -> 0xf0).
  <, <=, >, >= : the access is read signed ((signed char)IO8(...), (short)IO16(...)), the meaning Ghidra had.
'\\xNN' character literals (negative where char is signed) are treated the same way.

  K10D_TREE=companion python3 scripts/fix_signed_io_compares.py [--apply]
"""
import glob, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
TREE = os.environ.get('K10D_TREE', 'companion')
BITS = {'8': 8, '16': 16, '32': 32}
SIGNED = {'8': 'signed char', '16': 'short', '32': 'int'}
PAT = re.compile(r"(\((?:signed char|char|short|int|long)\)\s*)?(IO(8|16|32)\(0x[0-9a-f]+\))(\s*)(==|!=|<=|>=|<|>)(\s*)(-\s*(?:0x[0-9a-fA-F]+|\d+)|'\\x([89a-fA-F][0-9a-fA-F])')")

def fix(m):
    cast, acc, w, s1, op, s2, k, ch = m.groups()
    if cast and op not in ('==', '!='):
        return m.group(0)                      # already read signed (idempotent)
    v = (int(ch, 16) - 0x100) if ch else int(k.replace(' ', ''), 0)
    if op in ('==', '!='):
        return '%s%s%s%s%s0x%x' % (cast or '', acc, s1, op, s2, v & ((1 << BITS[w]) - 1))
    return '(%s)%s%s%s%s%d' % (SIGNED[w], acc, s1, op, s2, v)

def main():
    apply = '--apply' in sys.argv; n = 0
    for p in sorted(glob.glob(os.path.join(ROOT, TREE, 'src', '*', '*.c'))):
        t = open(p, errors='replace').read()
        new = PAT.sub(fix, t)
        if new != t:
            for b in PAT.finditer(t):
                if fix(b) == b.group(0): continue
                n += 1; print('  %-48s %s  ->  %s' % (os.path.basename(p), b.group(0), fix(b)))
            if apply: open(p, 'w').write(new)
    print('%d comparisons of an unsigned I/O access with a negative constant%s' % (n, ' (fixed)' if apply else ''))

if __name__ == '__main__':
    main()
