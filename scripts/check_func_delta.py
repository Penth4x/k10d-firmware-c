#!/usr/bin/env python3
"""Per-function codegen delta between two built object trees.

usage: check_func_delta.py <base gnu-out/obj> <head gnu-out/obj> [--expect name,name,...]

Every global function in every .o under both trees is disassembled (objdump -dr) and normalised
(instruction text only: no addresses, no raw bytes, branch targets and .L labels reduced to
function-relative offsets).  Prints functions whose normalised code differs, appear only on one
side, and for each changed function the count of `and` instructions before/after.  With
--expect, exits 1 if any function outside the expected set changed or any expected one did not.

Use it for any unit that changes codegen on purpose (md5-first does not apply): build parent and head from
scratch, then require the changed set to equal the unit's declared function list.  Known answers when this
was written (d356): a build against itself = 0 changed of 16077; master dc8ef5334 vs e55d0f593 = exactly the
3 functions of the commits between them; the LSL mask fix b3e07536a vs 5152e8194 = 25 changed, all declared.
An empty or missing tree is an error, not a pass.
"""
import os, re, subprocess, sys

OBJDUMP = os.path.join(os.environ.get('FR30_TOOLCHAIN', '/home/memorai/fr30-toolchain'), 'bin', 'fr30-elf-objdump')


def funcs_of(path):
    out = subprocess.run([OBJDUMP, '-dr', path], capture_output=True, text=True).stdout
    res, cur, body = {}, None, []
    for line in out.splitlines():
        m = re.match(r'^[0-9a-f]+ <(_[A-Za-z_]\w*)>:$', line)
        if m:
            if cur: res[cur] = body
            cur, body = m.group(1)[1:], []
            continue
        if re.match(r'^[0-9a-f]+ <\.L\w+>:$', line) or not cur:
            continue
        m = re.match(r'^\s+[0-9a-f]+:\t(?:[0-9a-f]{2} )+\s*\t(.*)$', line)
        if m:
            ins = re.sub(r'\s+', ' ', m.group(1)).strip()
            ins = re.sub(r'\b[0-9a-f]+ <([^>+]+)(\+0x[0-9a-f]+)?>', r'<\1\2>', ins)
            ins = re.sub(r'<\.L\w+(\+0x[0-9a-f]+)?>', '<.L>', ins)
            body.append(ins)
            continue
        m = re.match(r'^\s+[0-9a-f]+: (R_\S+)\s+(\S+)$', line)
        if m:
            body.append('reloc %s %s' % (m.group(1), re.sub(r'\.L\w+', '.L', m.group(2))))
    if cur: res[cur] = body
    return res


def tree(root):
    allf = {}
    for d, _, fs in os.walk(root):
        for f in fs:
            if f.endswith('.o'):
                for n, b in funcs_of(os.path.join(d, f)).items():
                    allf[n] = (os.path.relpath(os.path.join(d, f), root), b)
    return allf


def main():
    a = sys.argv[1:]
    expect = None
    if '--expect' in a:
        i = a.index('--expect'); expect = set(x for x in a[i + 1].split(',') if x); del a[i:i + 2]
    B, H = tree(a[0]), tree(a[1])
    if not B or not H:
        print('ERROR: check_func_delta: no functions found in %s (wrong path, or tree not built?)'
              % (a[0] if not B else a[1]))
        return 2
    changed = sorted(n for n in B.keys() & H.keys() if B[n][1] != H[n][1])
    only_b, only_h = sorted(B.keys() - H.keys()), sorted(H.keys() - B.keys())
    print('check_func_delta: %d base fns, %d head fns, %d changed, %d base-only, %d head-only'
          % (len(B), len(H), len(changed), len(only_b), len(only_h)))
    for n in changed:
        ab = sum(1 for i in B[n][1] if i.startswith('and '))
        ah = sum(1 for i in H[n][1] if i.startswith('and '))
        print('  CHANGED %-48s %-40s and: %d -> %d' % (n, H[n][0], ab, ah))
    for n in only_b: print('  BASE-ONLY', n, B[n][0])
    for n in only_h: print('  HEAD-ONLY', n, H[n][0])
    if expect is None:
        return 0
    unexpected = [n for n in changed if n not in expect] + only_b + only_h
    missing = sorted(expect - set(changed))
    print('check_func_delta expect: %d unexpected change(s) %s, %d expected-but-unchanged %s'
          % (len(unexpected), unexpected[:10], len(missing), missing[:10]))
    return 1 if unexpected or missing else 0


if __name__ == '__main__':
    sys.exit(main())
