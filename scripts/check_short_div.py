#!/usr/bin/env python3
"""check_short_div.py — HARD gate check for Ghidra FR60 16-bit div0u misdecompilation.

Fujitsu FR60 implements 16-bit unsigned division (a / b) via:
    lsl #16, rN       ; place 16-bit dividend in top half of MDL
    mov rN, sr5
    div0u rM
    16 x div1 rM      ; 16 iterations -> low 16 bits of sr5 = a / b

Ghidra's FR60 decompiler mis-reads `lsl #16` + `div0u` + 16x `div1` as a 32-bit
division `(a << 0x10) / b`, inflating the quotient by 65,536x (caught live on
the P-mode INFO screen where shutter speed 1/25 rendered as "99999" in
format_ratio_with_special_cases @ 0x103b1c0e).

This checker scans stock FWDC162B.BIN for every short-width (<30 steps) div0u/div0s
sequence inside catalogued cpu/src/ functions and verifies the C source does not
shift the dividend left by 16 (`<< 0x10` or `<< 16`) before dividing.

Usage:
  python3 scripts/check_short_div.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_short_div.py --self-test
"""
import argparse
import bisect
import glob
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
ROM_BASE = 0x10000000

SHIFT16_DIV_RE = re.compile(r"<<\s*(?:0x10|16)\b[^;\n]*/")
HEADER_RE = re.compile(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)")

KNOWN_BAD_SNIPPET = """
void format_ratio_with_special_cases(void *param_1,void *param_2,void *param_3,uint8_t *param_4) {
  void *pvVar3 = (void *)((uint)((int)param_2 << 0x10) / (uint)param_3);
  if ((int)pvVar3 < 99999) {
    if ((int)((uint)((int)param_3 << 0x10) / (uint)param_2) < 99999) {}
  }
}
"""

KNOWN_GOOD_SNIPPET = """
void format_ratio_with_special_cases(void *param_1,void *param_2,void *param_3,uint8_t *param_4) {
  void *pvVar3 = (void *)(((uint)param_2 & 0xffff) / (uint)param_3);
  if ((int)pvVar3 < 99999) {
    if ((int)(((uint)param_3 & 0xffff) / (uint)param_2) < 99999) {}
  }
}
"""


def strip_comments(src: str) -> str:
    s = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), src, flags=re.S)
    return re.sub(r"//[^\n]*", "", s)


def find_shift16_divs(src: str):
    code = strip_comments(src)
    hits = []
    for i, ln in enumerate(code.splitlines(), 1):
        if SHIFT16_DIV_RE.search(ln):
            hits.append((i, ln.strip()))
    return hits


def scan_stock_short_divs(stock_bytes: bytes, src_root: str):
    """Return list of (relpath, fn_name, fn_va, [(div_va, n_div1)]) for stock 16-bit divs."""
    funcs = []
    for p in sorted(glob.glob(os.path.join(src_root, "*", "*.c"))):
        with open(p, "r", errors="replace") as f:
            head = f.read(400)
        m = HEADER_RE.search(head)
        if m:
            va = int(m.group(2), 16)
            if ROM_BASE <= va < ROM_BASE + len(stock_bytes):
                funcs.append((va, m.group(1), p))
    funcs.sort()
    f_addrs = [x[0] for x in funcs]

    def owner(va):
        idx = bisect.bisect_right(f_addrs, va) - 1
        return funcs[idx] if idx >= 0 else None

    end_off = min(len(stock_bytes), 0x622400)
    by_func = {}
    off = 0
    while off + 2 <= end_off:
        w = (stock_bytes[off] << 8) | stock_bytes[off + 1]
        if (w & 0xFFE0) == 0x9740:  # div0s (0x974X) or div0u (0x975X)
            reg = w & 0xF
            # Look back up to 8 bytes for `lsl #16, rX` (0xb50X) + `mov rX, sr5` (0xb35X)
            has_lsl16 = False
            for bk in range(2, 10, 2):
                if off - bk >= 0:
                    wb = (stock_bytes[off - bk] << 8) | stock_bytes[off - bk + 1]
                    if (wb & 0xFFF0) == 0xB500:
                        has_lsl16 = True
                        break
            # Count div1 r{reg} (0x9760 | reg) within next 90 bytes
            cnt = 0
            for fwd in range(2, 96, 2):
                if off + fwd + 2 > end_off:
                    break
                w2 = (stock_bytes[off + fwd] << 8) | stock_bytes[off + fwd + 1]
                if w2 == (0x9760 | reg):
                    cnt += 1
                elif (w2 & 0xFFE0) == 0x9740:
                    break
            if has_lsl16 and 0 < cnt < 30:
                va = ROM_BASE + off
                ow = owner(va)
                if ow:
                    by_func.setdefault(ow, []).append((va, cnt))
        off += 2
    return by_func


def run_self_test():
    bad_hits = find_shift16_divs(KNOWN_BAD_SNIPPET)
    good_hits = find_shift16_divs(KNOWN_GOOD_SNIPPET)
    if len(bad_hits) != 2:
        print(f"SELF-TEST FAIL: expected 2 hits in KNOWN_BAD_SNIPPET, got {len(bad_hits)}")
        return 1
    if len(good_hits) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits in KNOWN_GOOD_SNIPPET, got {len(good_hits)}")
        return 1
    print("check_short_div --self-test: PASS (pre-fix format_ratio_with_special_cases fails with 2 hits; fixed passes with 0)")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--repo", default=REPO_ROOT)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.self_test:
        sys.exit(run_self_test())

    stock_bytes = open(args.stock, "rb").read()
    src_root = os.path.join(args.repo, "cpu", "src")
    by_func = scan_stock_short_divs(stock_bytes, src_root)
    violations = []
    for (fva, fname, path), sites in sorted(by_func.items()):
        src = open(path, "r", errors="replace").read()
        hits = find_shift16_divs(src)
        for ln, txt in hits:
            rel = os.path.relpath(path, args.repo)
            violations.append((rel, ln, fname, sites, txt))

    print(
        f"check_short_div: {len(by_func)} stock 16-bit div function(s) checked, "
        f"{len(violations)} << 0x10 / div violation(s)"
    )
    for rel, ln, fname, sites, txt in violations:
        s_str = ", ".join(f"0x{va:x}({cnt}x)" for va, cnt in sites)
        print(f"  FAIL {rel}:{ln} ({fname}, stock short-div {s_str}): {txt}")
    sys.exit(1 if violations else 0)


if __name__ == "__main__":
    main()
