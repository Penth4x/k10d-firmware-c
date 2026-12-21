#!/usr/bin/env python3
"""check_unaligned_int_derefs.py — HARD gate for Bug Class #21 (demoted-pointer unaligned derefs).

Catches pointer-to-int demotion bugs such as compute_and_send_two_offsets_10375936.c:59
(introduced by cleanup sweep 6ab024cf), where `short *psVar2` was demoted to `int vtbl_ptr_b`
while leaving `(**(code **)(vtbl_ptr_b + 2))` unscaled:
  - Under `short *psVar2`, `psVar2 + 2` was +4 bytes (vtbl[3].fn at vtable + 0x1c).
  - Under `int vtbl_ptr_b`, `vtbl_ptr_b + 2` became +2 bytes (vtable + 0x1a).
  - On FR60, `ld @(r13, 0x1a)` silently clears the low 2 bits and reads 0x18 (adj/pad = 0),
    jumping to NULL (0x00000000) when 16-image Select & Delete (0x302) opens!

Checks every C file in cpu/src/ for:
  1. 32-bit pointer derefs `*(code **|int *|uint32_t *|uint *|void **)(int_var +/- N)` where N % 4 != 0
  2. 32-bit pointer derefs `*(code **|int *|uint32_t *|uint *|void **)((int|uint|uint32_t|uintptr_t)expr +/- N)` where N % 4 != 0
  3. 16-bit pointer derefs `*(short *|ushort *|uint16_t *|int16_t *)(int_var +/- N)` where N % 2 != 0

Usage:
  python3 scripts/check_unaligned_int_derefs.py [--self-test]
"""

import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

RE_INT_DECL = re.compile(r'\b(?:int|uint|uint32_t|int32_t|uintptr_t)\s+(\w+)\s*[;=,\)]')
RE_PTR_DECL = re.compile(r'\*\s*(\w+)\s*[;=,\)]')

RE_DEREF32_VAR = re.compile(
    r'\*\s*\(\s*(code\s*\*\*|int\s*\*|uint32_t\s*\*|uint\s*\*|void\s*\*\*)\s*\)\s*'
    r'\(\s*(\w+)\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)\s*\)'
)
RE_DEREF32_CAST = re.compile(
    r'\*\s*\(\s*(code\s*\*\*|int\s*\*|uint32_t\s*\*|uint\s*\*|void\s*\*\*)\s*\)\s*'
    r'\(\s*\((?:int|uint|uint32_t|uintptr_t)\)\s*[^)]+\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)\s*\)'
)
RE_DEREF16_VAR = re.compile(
    r'\*\s*\(\s*(short\s*\*|ushort\s*\*|uint16_t\s*\*|int16_t\s*\*)\s*\)\s*'
    r'\(\s*(\w+)\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)\s*\)'
)


def strip_comments(src: str) -> str:
    src = re.sub(r'/\*.*?\*/', lambda m: '\n' * m.group(0).count('\n'), src, flags=re.S)
    src = re.sub(r'//[^\n]*', '', src)
    return src


def scan_source(src: str, label: str):
    clean = strip_comments(src)
    int_vars = set(RE_INT_DECL.findall(clean)) - set(RE_PTR_DECL.findall(clean))
    hits = []
    for lineno, line in enumerate(clean.splitlines(), 1):
        for m in RE_DEREF32_VAR.finditer(line):
            ty, var, op, num_s = m.group(1), m.group(2), m.group(3), m.group(4)
            val = int(num_s, 0)
            if var in int_vars and (val % 4 != 0):
                hits.append(f'{label}:{lineno}: unaligned 32-bit deref *({ty})({var} {op} {num_s})')
        for m in RE_DEREF32_CAST.finditer(line):
            ty, op, num_s = m.group(1), m.group(2), m.group(3)
            val = int(num_s, 0)
            if val % 4 != 0:
                hits.append(f'{label}:{lineno}: unaligned 32-bit cast-expr deref *({ty})(.. {op} {num_s})')
        for m in RE_DEREF16_VAR.finditer(line):
            ty, var, op, num_s = m.group(1), m.group(2), m.group(3), m.group(4)
            val = int(num_s, 0)
            if var in int_vars and (val % 2 != 0):
                hits.append(f'{label}:{lineno}: unaligned 16-bit deref *({ty})({var} {op} {num_s})')
    return hits


def run_self_test() -> int:
    bad_cases = [
        (
            'demoted_short_ptr_vcall',
            'void f(int obj_b) { int vtbl_ptr_b; vtbl_ptr_b = *(int *)(obj_b + 0xc) + 0x18; '
            '(**(code **)(vtbl_ptr_b + 2))(0, *(short *)vtbl_ptr_b + obj_b); }',
        ),
        (
            'unaligned_int_load',
            'int f(int base) { return *(int *)(base + 2); }',
        ),
        (
            'unaligned_cast_vcall',
            'void f(void *p) { (**(code **)((int)p + 0x1a))(p); }',
        ),
        (
            'unaligned_short_load',
            'short f(uint32_t base) { return *(short *)(base + 1); }',
        ),
    ]
    good_cases = [
        (
            'aligned_vcall',
            'void f(int obj_b) { int vtbl_ptr_b; vtbl_ptr_b = *(int *)(obj_b + 0xc) + 0x18; '
            '(**(code **)(vtbl_ptr_b + 4))(0, *(short *)vtbl_ptr_b + obj_b); }',
        ),
        (
            'typed_short_ptr',
            'void f(int obj_b) { short *psVar2 = (short *)(*(int *)(obj_b + 0xc) + 0x18); '
            '(**(code **)(psVar2 + 2))(0, *psVar2 + obj_b); }',
        ),
        (
            'aligned_short_load',
            'short f(uint32_t base) { return *(short *)(base + 2); }',
        ),
    ]
    ok = True
    for name, code in bad_cases:
        h = scan_source(code, name)
        if not h:
            print(f'SELF-TEST FAIL: missed synthetic bug {name}')
            ok = False
    for name, code in good_cases:
        h = scan_source(code, name)
        if h:
            print(f'SELF-TEST FAIL: false positive on {name}: {h}')
            ok = False
    if ok:
        print(f'SELF-TEST PASS: caught {len(bad_cases)}/{len(bad_cases)} synthetic bugs, 0/{len(good_cases)} false positives')
        return 0
    return 1


def main() -> int:
    if '--self-test' in sys.argv:
        rc = run_self_test()
        if rc != 0:
            return rc

    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(os.path.join(ROOT, 'cpu', 'src'))
    violations = []
    for p in files:
        rel = os.path.relpath(p, ROOT)
        with open(p, 'r', errors='replace') as f:
            violations.extend(scan_source(f.read(), rel))

    print(f'check_unaligned_int_derefs: scanned {len(files)} C files, {len(violations)} violations')
    for v in violations[:50]:
        print(f'  FAIL: {v}')
    return 1 if violations else 0


if __name__ == '__main__':
    sys.exit(main())
