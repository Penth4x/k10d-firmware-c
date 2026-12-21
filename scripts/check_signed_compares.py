#!/usr/bin/env python3
"""check_signed_compares.py -- variables declared unsigned but compared as signed.

Ghidra prints `-1 < v`, `v > -1`, `v >= 0` and `v < 0` only when the machine code branches on a
SIGNED comparison (bge/blt/bgt/ble). When it also types `v` unsigned (uint32_t, uint, ...), fcc
compiles the C as written: `-1 < v` becomes the unsigned 0xFFFFFFFF < v (never true) and
`v >= 0` is always true. The typical victim is a counted loop `do { ... } while (-1 < counter)`,
which then runs once instead of N times (invoke_virtual_slot2_on_four_objects_105294d2: four
objects initialised instead of sixteen, so the capture pipeline never reached JPEG).

Fix: declare the variable as int (the comparison is signed in stock).

Exit status 1 if any site is found.
"""
import glob, os, re, sys
import sys as _sys, os as _os; _sys.path.insert(0, _os.path.dirname(_os.path.abspath(__file__)))
from k10d_tree import TREE, FUNCS_TSV

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
UNSIGNED = r'(?:uint32_t|uint16_t|uint8_t|uint|ushort|uchar|ulong|unsigned(?:\s+(?:int|short|char|long))?|uintptr_t|size_t)'
COMPARES = [r'\(\s*-1\s*<\s*(\w+)\s*\)', r'\(\s*(\w+)\s*>\s*-1\s*\)', r'\b(\w+)\s*>=\s*0\s*[)&|;]',
            r'\b(\w+)\s*<\s*0\s*[)&|;]']


def _scan_one(src, rel):
    unsigned = set(re.findall(r'\b' + UNSIGNED + r'\s+\**\s*(\w+)\s*[;,)=\[]', src))
    if not unsigned or '{' not in src:
        return []
    body = src[src.find('{'):]
    hits = []
    for pat in COMPARES:
        for m in re.finditer(pat, body):
            if m.group(1) in unsigned:
                prefix = body[max(0, m.start(1) - 24):m.start(1)]
                if re.search(r'\(\s*(?:int|short|signed(?:\s+(?:char|short|int|long))?|schar|int8_t|int16_t|int32_t|int64_t)\s*\)\s*$', prefix):
                    continue
                hits.append((rel, m.group(1), m.group(0).strip()))
    return hits


def scan(root=ROOT, src_root=None):
    import k10d_headers
    if src_root is None:
        src_root = os.path.join(root, TREE, 'src')
    hits = []
    for fn in k10d_headers.all_c_functions(src_root):
        rel = os.path.relpath(fn.path, root)
        hits.extend(_scan_one(fn.text, rel))
    return sorted(set(hits))


def run_self_test():
    """Known-answer self-test: catches real unsigned<0 in fn #2 and isolates cross-fn uint/int param_2."""
    import tempfile
    # 1. BAD: fn #2 in 2-level nested multi-func .c has real unsigned < 0
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, 'sub', 'deep')
        os.makedirs(nested, exist_ok=True)
        open(os.path.join(nested, 'bad.c'), 'w').write(
            '/* @k10d fn_a @ 0x10400000 @end */\n'
            'int fn_a(int x) { return x < 0; }\n\n'
            '/* @k10d fn_b @ 0x10400020 @end */\n'
            'int fn_b(uint32_t u) { return u < 0; }\n'
        )
        hits = scan(root=td, src_root=td)
        assert len(hits) == 1 and hits[0][1] == 'u', f'Missed real unsigned < 0 in fn #2: {hits}'

    # 2. GOOD: cross-function isolation (fn #1 uint32_t param_2 MUST NOT contaminate fn #2 int param_2 < 0)
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, 'sub', 'deep')
        os.makedirs(nested, exist_ok=True)
        open(os.path.join(nested, 'iso.c'), 'w').write(
            '/* @k10d fn_uint @ 0x10400000 @end */\n'
            'void fn_uint(uint32_t param_2) { (void)param_2; }\n\n'
            '/* @k10d fn_int @ 0x10400020 @end */\n'
            'int fn_int(int param_2) { return param_2 < 0; }\n'
        )
        hits = scan(root=td, src_root=td)
        assert not hits, f'Cross-function unsigned contamination on param_2: {hits}'

    print('PASS: check_signed_compares --self-test: 2/2 known-answer tests passed (real unsigned<0 caught, cross-fn uint/int isolated)')
    return 0


def main():
    if '--self-test' in sys.argv:
        return run_self_test()
    hits = scan()
    for f, v, expr in hits:
        print('%-80s %-12s %s' % (f, v, expr))
    print('%d unsigned variable(s) compared as signed' % len(hits))
    return 1 if hits else 0


if __name__ == '__main__':
    sys.exit(main())
