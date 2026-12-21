#!/usr/bin/env python3
"""check_mid_entry_dups.py -- HARD gate check for task #37.

Enforces three invariants with zero hardcoded allowlists:
  1. Exact-VA uniqueness: no two distinct source objects (cpu/src/*/*.c,
     cpu/gen/*.asm, gnu-compat/runtime/*.c) may declare the same stock
     address in their @k10d headers.
  2. No prologue-spill mid-entry duplicates: no object B may start 2..8 bytes
     of straight-line stock instructions after another object A at
     `st sr1,@-r15` (the fcc register-spill prologue split pattern).
  3. No unreferenced interior duplicate fragments: no C object B with 0 code
     or data-table references may sit inside another object A's stock extent
     (stock_functions.tsv [start, end] or 2..8 byte straight-line fallthrough
     with no stock ROM pointer/call to B).
"""
import argparse
import bisect
import collections
import glob
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
DEFAULT_STOCK = os.environ.get('FW131', '/home/memorai/k10d-re/FWDC162B.BIN')
sys.path.insert(0, HERE)
import chunk_layout as cl
import frdis

_RE_K10D = re.compile(r'@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)')


def _load_stock_refs(stock_bin):
    with open(stock_bin, 'rb') as f:
        rom = f.read()
    refs = set()
    for off in range(0, len(rom) - 3, 2):
        v = struct.unpack_from('>I', rom, off)[0]
        if 0x10000000 <= v < 0x10800000:
            refs.add(v)
    for off in range(0, len(rom) - 1, 2):
        w = (rom[off] << 8) | rom[off + 1]
        if (w & 0xf000) == 0xd000:
            d11 = w & 0x07ff
            if d11 & 0x400:
                d11 -= 0x800
            refs.add((0x10000000 + off) + 2 + d11 * 2)
    return refs


def check(root, stock_bin):
    os.environ['K10D_BIN'] = stock_bin
    by_va = collections.defaultdict(list)  # va -> [(kind, nm, rel, is_primary)]
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    n_objs = 0
    for kind, fps in (
        ('C', k10d_headers.all_c_files(os.path.join(root, 'cpu', 'src'))),
        ('GEN', sorted(glob.glob(os.path.join(root, 'cpu/gen/*.asm')))),
        ('RT', sorted(glob.glob(os.path.join(root, 'gnu-compat/runtime/*.c')))),
    ):
        for fp in fps:
            rel = os.path.relpath(fp, root)
            with open(fp, errors='replace') as f:
                txt = f.read()
            seen = []
            for m in _RE_K10D.finditer(txt):
                pair = (m.group(1), int(m.group(2), 16))
                if pair not in seen:
                    seen.append(pair)
            if seen:
                n_objs += 1
            for i, (nm, va) in enumerate(seen):
                by_va[va].append((kind, nm, rel, i == 0))

    issues = []

    # 1. Exact-VA collisions across distinct files
    for va, lst in sorted(by_va.items()):
        files = {r for _, _, r, _ in lst}
        if len(files) > 1:
            desc = ' | '.join(f'{k}:{nm} ({r})' for k, nm, r, _ in lst)
            issues.append(('EXACT_VA_DUP', va, desc))

    # 2. Straight-line prologue-spill mid-entry duplicates (+2..8 -> st sr1,@-r15)
    #    and straight-line <=8B fallthrough zero-stock-ref interiors
    stock_refs = _load_stock_refs(stock_bin)
    vas = sorted(by_va)
    prol_vas = set()
    fall_cands = []
    for a, b in zip(vas, vas[1:]):
        if not (2 <= b - a <= 8):
            continue
        files_a = {r for _, _, r, _ in by_va[a]}
        files_b = {r for _, _, r, _ in by_va[b]}
        if files_b <= files_a:
            continue
        pc = a
        ok = True
        while pc < b:
            try:
                t, sz = frdis.dis1(pc)
            except Exception:
                ok = False
                break
            if t.split()[0].startswith(('ret', 'bra', 'jmp', 'b', 'call', 'int')):
                ok = False
                break
            pc += max(sz, 2)
        if not ok or pc != b:
            continue
        try:
            tb, _ = frdis.dis1(b)
        except Exception:
            continue
        if tb == 'st sr1,@-r15':
            prol_vas.add(b)
            la, lb = by_va[a][0], by_va[b][0]
            issues.append((
                'PROLOGUE_MID_ENTRY',
                b,
                f'{lb[0]}:{lb[1]} ({lb[2]}) is +0x{b-a:x} inside {la[0]}:{la[1]} ({la[2]})',
            ))
        elif b not in stock_refs and by_va[b][0][0] == 'C':
            fall_cands.append((a, by_va[a][0], b, by_va[b][0]))

    # 3. Unreferenced interior C fragments inside stock_functions.tsv [start, end]
    #    or in fall_cands
    confirmed = set()
    cf_path = os.path.join(root, 'scripts/confirmed_fnptrs.txt')
    if os.path.exists(cf_path):
        with open(cf_path) as f:
            for line in f:
                m = re.match(r'0x([0-9a-fA-F]+)', line.strip())
                if m:
                    confirmed.add(int(m.group(1), 16))

    tsv_cands = []
    seen_interior_vas = set(prol_vas)
    for a, la, b, lb in fall_cands:
        if b not in seen_interior_vas:
            seen_interior_vas.add(b)
            tsv_cands.append((a, la, b, lb))

    for s, e, _ in sorted(cl.stock_functions('cpu')):
        if s not in by_va:
            continue
        idx = bisect.bisect_right(vas, s)
        while idx < len(vas) and vas[idx] <= e:
            v = vas[idx]
            if v not in seen_interior_vas:
                files_s = {r for _, _, r, _ in by_va[s]}
                files_v = {r for _, _, r, _ in by_va[v]}
                if not (files_v <= files_s) and by_va[v][0][0] == 'C':
                    seen_interior_vas.add(v)
                    tsv_cands.append((s, by_va[s][0], v, by_va[v][0]))
            idx += 1

    if tsv_cands:
        cand_names = {lb[1] for _, _, _, lb in tsv_cands}
        cand_own = {lb[1]: lb[2] for _, _, _, lb in tsv_cands}
        rx = re.compile(
            r'(?<![A-Za-z0-9_])_?('
            + '|'.join(re.escape(n) for n in sorted(cand_names, key=len, reverse=True))
            + r')(?![A-Za-z0-9_])'
        )
        live_syms = set()
        scan_fps = list(k10d_headers.all_c_files(os.path.join(root, 'cpu', 'src')))
        for pat in ('cpu/gen/*.asm', 'gnu-compat/*.c', 'gnu-compat/runtime/*.c'):
            scan_fps.extend(glob.glob(os.path.join(root, pat)))
        for fp in scan_fps:
                rel = os.path.relpath(fp, root)
                with open(fp, errors='replace') as f:
                    txt = f.read()
                if rel.endswith('.c'):
                    clean = re.sub(r'//.*', '', re.sub(r'/\*.*?\*/', '', txt, flags=re.S))
                else:
                    clean = re.sub(r';.*', '', txt)
                for nm in rx.findall(clean):
                    if rel != cand_own.get(nm):
                        live_syms.add(nm)

        for s, la, v, lb in sorted(tsv_cands, key=lambda x: x[2]):
            if lb[1] not in live_syms and v not in confirmed:
                issues.append((
                    'DEAD_INTERIOR_DUP',
                    v,
                    f'{lb[0]}:{lb[1]} ({lb[2]}) is +0x{v-s:x} inside {la[0]}:{la[1]} ({la[2]}) with 0 code/table refs',
                ))

    return issues, n_objs, len(by_va)


def main():
    ap = argparse.ArgumentParser(description='Check for duplicate @k10d VAs and mid-entry duplicate functions.')
    ap.add_argument('--root', default=DEFAULT_ROOT, help='Repository root')
    ap.add_argument('--stock', default=DEFAULT_STOCK, help='Stock FWDC162B.BIN')
    args = ap.parse_args()

    issues, n_objs, n_vas = check(args.root, args.stock)
    if issues:
        counts = collections.Counter(x[0] for x in issues)
        print(f'FAIL: check_mid_entry_dups: {len(issues)} issue(s) across {n_objs} objects '
              f'({dict(counts)})')
        for kind, va, desc in issues[:30]:
            print(f'  [{kind}] 0x{va:08x}: {desc}')
        if len(issues) > 30:
            print(f'  ... ({len(issues) - 30} more)')
        sys.exit(1)

    print(f'PASS: check_mid_entry_dups: 0 duplicate @k10d VAs, 0 prologue-spill mid-entry dups, '
          f'0 unreferenced interior dups across {n_objs} objects ({n_vas} unique VAs)')
    sys.exit(0)


if __name__ == '__main__':
    main()
