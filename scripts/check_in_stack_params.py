#!/usr/bin/env python3
"""check_in_stack_params.py -- HARD gate check for task #16 (in_stack_* & callee stack-param parity).

Enforces three invariants with zero hardcoded allowlists:
  1. Zero Ghidra `in_stack_*` placeholder identifiers in code (comments stripped)
     across cpu/src/*/*.c, cpu/include/*.h, gnu-compat/*.c, and gnu-compat/runtime/*.c.
  2. Zero `cpu/include/funcs.h` vs `cpu/src/*/*.c` parameter-count or variadic
     declaration/definition mismatches.
  3. Zero stock-callee stack-parameter signature shortfalls: for every non-variadic
     C function in cpu/src/*/*.c (VA >= 0x10000000) that uses an `enter` frame in
     stock FWDC162B.BIN and reads stack parameters above its frame (`ld @(r14, +N)`
     at `off >= 4 + pushed_before_enter`), its C definition must declare at least
     `4 + stock_stack_slots` parameters.
"""
import argparse
import collections
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
sys.path.insert(0, HERE)
import frdis

_RE_IN_STACK = re.compile(r'\bin_stack_[0-9a-fA-F_a-zA-Z]+\b')
_RE_K10D = re.compile(r'@k10d\s+(\w+)\s+@\s+0x([0-9a-fA-F]{8})')


def _strip_c_comments(txt):
    return re.sub(r'//.*', '', re.sub(r'/\*.*?\*/', '', txt, flags=re.S))


def _parse_params(args_s):
    args_s = args_s.strip()
    is_va = '...' in args_s
    if not args_s or args_s == 'void':
        return 0, False
    depth = 0
    cnt = 1
    for ch in args_s:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        elif ch == ',' and depth == 0:
            cnt += 1
    return cnt - (1 if is_va else 0), is_va


def _stock_enter_stack_slots(start, length):
    """Count max 4-byte stack-parameter slots read above enter frame in stock."""
    pc, end = start, start + min(length, 0x2000)
    p = start
    pushed = 0
    has_enter = False
    prol_end = start
    for _ in range(16):
        if p >= end:
            break
        try:
            t, sz = frdis.dis1(p)
        except Exception:
            break
        if re.match(r'st (r\d+|sr1|rp),@-r15$', t):
            pushed += 4
            p += max(sz, 2)
            prol_end = p
            continue
        m = re.match(r'stm[01] \((0x[0-9a-f]+)\)$', t)
        if m:
            pushed += 4 * bin(int(m.group(1), 16)).count('1')
            p += max(sz, 2)
            prol_end = p
            continue
        if t.startswith('enter'):
            has_enter = True
            p += max(sz, 2)
            prol_end = p
            break
        break
    if not has_enter:
        return 0

    base = 4 + pushed
    max_slots = 0
    r13 = None
    seen_ret = False
    pc = prol_end
    while pc < end:
        try:
            t, sz = frdis.dis1(pc)
        except Exception:
            break
        if seen_ret and (t.startswith(('st sr1,@-r15', 'enter ')) or re.match(r'stm[01] ', t)):
            break
        m = re.match(r'ldi:\d+ #(0x[0-9a-f]+),r13$', t)
        if m:
            r13 = int(m.group(1), 16)
        elif re.search(r',r13$', t):
            r13 = None
        m = re.match(r'ld(ub|uh)? @\(r14,(\d+)\),', t)
        off = (
            int(m.group(2))
            if m
            else (r13 if re.match(r'ld(ub|uh)? @\(r13,r14\),', t) and r13 is not None and r13 < 0x80 else None)
        )
        if off is not None and off >= base:
            max_slots = max(max_slots, (off - base) // 4 + 1)
        if t in ('ret', 'ret:d', 'reti'):
            seen_ret = True
        pc += max(sz, 2)
    return max_slots


def check(root, stock_bin):
    os.environ['K10D_BIN'] = stock_bin
    issues = []

    # 1. Scan all C and header files for in_stack_* placeholders
    n_files = 0
    for pat in ('cpu/src/*/*.c', 'cpu/include/*.h', 'gnu-compat/*.c', 'gnu-compat/runtime/*.c'):
        for fp in sorted(glob.glob(os.path.join(root, pat))):
            n_files += 1
            rel = os.path.relpath(fp, root)
            clean = _strip_c_comments(open(fp, errors='replace').read())
            ms = sorted(set(_RE_IN_STACK.findall(clean)))
            if ms:
                issues.append(('IN_STACK_PLACEHOLDER', rel, f'{len(ms)} identifier(s): {", ".join(ms[:6])}'))

    # 2. Parse cpu/include/funcs.h prototypes
    funcs_h = os.path.join(root, 'cpu/include/funcs.h')
    hdr_clean = _strip_c_comments(open(funcs_h, errors='replace').read())
    proto_info = {}
    for m in re.finditer(r'\b([A-Za-z_]\w*)\s*\(([^;{}()]*)\)\s*;', hdr_clean):
        nm = m.group(1)
        proto_info[nm] = _parse_params(m.group(2))

    # 3. Parse all cpu/src/*/*.c definitions, check funcs.h parity & stock callee stack-param count
    c_defs = {}
    for fp in sorted(glob.glob(os.path.join(root, 'cpu/src/*/*.c'))):
        rel = os.path.relpath(fp, root)
        txt = open(fp, errors='replace').read()
        km = _RE_K10D.search(txt[:400])
        if not km:
            continue
        nm, va = km.group(1), int(km.group(2), 16)
        clean = _strip_c_comments(txt)
        dm = re.search(r'\b' + re.escape(nm) + r'\s*\(([^)]*)\)\s*\{', clean)
        if not dm:
            continue
        n_p, is_va = _parse_params(dm.group(1))
        c_defs[nm] = (va, rel, n_p, is_va)
        if nm in proto_info and proto_info[nm] != (n_p, is_va):
            pn, pva = proto_info[nm]
            issues.append((
                'PROTO_ARITY_MISMATCH',
                rel,
                f'{nm}: funcs.h declares {pn}{"+..." if pva else ""} params, .c defines {n_p}{"+..." if is_va else ""}',
            ))

    all_vas = sorted({v[0] for v in c_defs.values() if v[0] >= 0x10000000})
    nxt_va = {a: b for a, b in zip(all_vas, all_vas[1:])}
    n_stack_callees = 0
    for nm, (va, rel, n_p, is_va) in sorted(c_defs.items()):
        if va < 0x10000000 or is_va:
            continue
        ln = nxt_va.get(va, va + 0x800) - va
        stk = _stock_enter_stack_slots(va, ln)
        if stk > 0:
            n_stack_callees += 1
            if n_p < 4 + stk:
                issues.append((
                    'CALLEE_STACK_SHORTFALL',
                    rel,
                    f'{nm} @ 0x{va:08x}: stock reads {stk} stack slot(s) (needs >= {4 + stk} params), C declares {n_p}',
                ))

    return issues, n_files, len(c_defs), n_stack_callees


def main():
    ap = argparse.ArgumentParser(description='Check for in_stack_* placeholders and callee stack-param shortfalls.')
    ap.add_argument('--root', default=DEFAULT_ROOT, help='Repository root')
    ap.add_argument('--stock', default=DEFAULT_STOCK, help='Stock FWDC162B.BIN')
    args = ap.parse_args()

    issues, n_files, n_defs, n_stk = check(args.root, args.stock)
    if issues:
        counts = collections.Counter(x[0] for x in issues)
        print(f'FAIL: check_in_stack_params: {len(issues)} issue(s) across {n_files} files '
              f'({n_defs} C defs, {n_stk} stack-param callees; {dict(counts)})')
        for kind, rel, desc in issues[:40]:
            print(f'  [{kind}] {rel}: {desc}')
        if len(issues) > 40:
            print(f'  ... ({len(issues) - 40} more)')
        sys.exit(1)

    print(f'PASS: check_in_stack_params: 0 in_stack_* placeholders, 0 proto mismatches, '
          f'0 callee stack-param shortfalls across {n_files} files ({n_defs} C defs, {n_stk} stack-param callees)')
    sys.exit(0)


if __name__ == '__main__':
    main()
