#!/usr/bin/env python3
"""fix_type_limits.py -- rewrite the comparisons type_limits.sh reports into the test stock actually makes.

fcc911s's plain `char` is unsigned (LDUB, no EXTSB); Ghidra's `char` is signed. So Ghidra's
`cVar3 == -0x2c` can never be true when compiled here, while stock tests the byte against 0xd4
(LDUB; ldi:8 #0xd4; cmp -- decode_rle_image_rows). Rewrites, at the exact operator gcc reports:
  <byte> ==/!= -N          ->  <byte> ==/!= 0x(100-N)      (the byte's unsigned value)
  <ident> ==/!= 0xffff     ->  (ushort)<ident> ==/!= 0xffff (a halfword sentinel, whatever short's signedness)
Anything else is reported and left alone. Usage: fix_type_limits.py [--dry]
"""
import os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
dry = '--dry' in sys.argv
out = subprocess.run([os.path.join(ROOT, 'scripts', 'type_limits.sh')], capture_output=True, text=True, cwd=ROOT).stdout
sites = {}
for l in out.splitlines():
    m = re.match(r'([^:]+):(\d+):(\d+): warning', l)
    if m: sites.setdefault(m.group(1), set()).add((int(m.group(2)), int(m.group(3))))
done, left = [], []
for f, locs in sorted(sites.items()):
    lines = open(os.path.join(ROOT, f), encoding='latin-1').read().split('\n')
    for ln, col in sorted(locs, key=lambda x: (x[0], -x[1])):        # right to left within a line: columns stay valid
        s = lines[ln - 1]; i = col - 1
        op = s[i:i + 2]
        if op not in ('==', '!='):
            left.append('%s:%d:%d: operator %r -- not rewritten: %s' % (f, ln, col, op, s.strip())); continue
        rhs = re.match(r'(\s*)-(0x[0-9a-fA-F]+|\d+)\b', s[i + 2:])
        if rhs:
            n = int(rhs.group(2), 0)
            if not 0 < n <= 0x80:
                left.append('%s:%d:%d: constant -%s out of byte range -- not rewritten: %s' % (f, ln, col, rhs.group(2), s.strip())); continue
            new = s[:i + 2] + rhs.group(1) + '0x%x' % (0x100 - n) + s[i + 2 + rhs.end():]
        elif re.match(r'\s*0xffff\b', s[i + 2:]):
            lid = re.search(r'([A-Za-z_]\w*)(\s*)$', s[:i])
            if not lid:
                left.append('%s:%d:%d: 0xffff with a non-identifier operand -- not rewritten: %s' % (f, ln, col, s.strip())); continue
            new = s[:lid.start()] + '(ushort)' + s[lid.start():]
        else:
            left.append('%s:%d:%d: unrecognised -- not rewritten: %s' % (f, ln, col, s.strip())); continue
        done.append('%s:%d:\n   - %s\n   + %s' % (f, ln, s.strip(), new.strip()))
        lines[ln - 1] = new
    if not dry:
        open(os.path.join(ROOT, f), 'w', encoding='latin-1').write('\n'.join(lines))
print('\n'.join(done))
print('%d rewritten%s' % (len(done), ' (dry run)' if dry else ''))
if left: print('NOT rewritten:\n' + '\n'.join(left))
