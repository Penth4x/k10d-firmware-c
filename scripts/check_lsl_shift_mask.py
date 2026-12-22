#!/usr/bin/env python3
"""check_lsl_shift_mask.py — HARD gate check against Ghidra FR30 SLEIGH 4-bit shift mask bug.

Ghidra's FR30 SLEIGH spec erroneously emitted `& 0xf` (4-bit mask, 0..15) on register
left-shift `0xB6 lsl Rj, Ri` instead of `& 0x1f` (5-bit mask, 0..31 per Fujitsu FR30 ISA).
This silently corrupted 32-bit shifts >= 16 across USB (`usb_buf_read_be`/`usb_buf_read_le`),
SD/SDHC capacity & timeout math, FAT32 free-space shifts, RTOS pool size classes, and
`rt_log2_of_power_of_two`.

Scans all C files in cpu/src/ for shift-count expressions masked with `& 0xf` / `& 0x0f` /
`& 15` (after stripping C comments so inline `/*ROM*/` tags cannot hide a site).

Usage:
  python3 scripts/check_lsl_shift_mask.py [--self-test] [repo_root]
"""
import os
import re
import sys

P0 = r"[^()]*"
P1 = rf"(?:[^()]|\({P0}\))*"
P2 = rf"(?:[^()]|\({P1}\))*"
P3 = rf"(?:[^()]|\({P2}\))*"
SHIFT_0XF_RE = re.compile(
    rf"(?:<<|>>)\s*\({P3}(?:&\s*(?:0x0?f|15)[uU]?|(?:0x0?f|15)[uU]?\s*&)\s*\)"
)


def strip_comments_preserve_lines(txt):
    def _repl(m):
        return "\n" * m.group(0).count("\n")
    return re.sub(r"/\*.*?\*/|//[^\n]*", _repl, txt, flags=re.S)


def check_source(txt, rel):
    clean = strip_comments_preserve_lines(txt)
    hits = []
    for m in SHIFT_0XF_RE.finditer(clean):
        lno = clean.count("\n", 0, m.start()) + 1
        expr = " ".join(m.group(0).split())
        hits.append((rel, lno, expr))
    return hits


def run_self_test():
    cases = [
        (
            "usb_buf_read_le BAD",
            "uint f(uint8_t *p, uint i) { return p[i] << ((byte)(i << 3) & 0xf); }\n",
            True,
        ),
        (
            "usb_buf_read_be multiline BAD",
            "uint f(uint8_t *p, uint n, uint i) {\n  return p[i] <<\n    ((((char)n + -1) - (char)i) * '\\b' & 0xfU);\n}\n",
            True,
        ),
        (
            "inline /*ROM*/ comment BAD",
            "uint f(uint a, uint b) { return a << (3U - (char)b/*ROM*/ & 0xf); }\n",
            True,
        ),
        (
            "right-shift & 0xf BAD",
            "uint f(uint a, uint b) { return a >> (b & 0xf); }\n",
            True,
        ),
        (
            "fixed & 0x1f GOOD",
            "uint f(uint8_t *p, uint i) { return p[i] << ((byte)(i << 3) & 0x1f); }\n",
            False,
        ),
        (
            "commented-out 0xf GOOD",
            "/* old: x << (i & 0xf) */\nuint f(uint x, uint i) { return x << (i & 0x1f); }\n",
            False,
        ),
    ]
    ok = True
    for name, src, expect_fail in cases:
        h = check_source(src, name + ".c")
        got = len(h) > 0
        if got == expect_fail:
            print(f"SELF-TEST PASS [{name}]: fail={got} ({len(h)} hit(s))")
        else:
            print(f"SELF-TEST FAIL [{name}]: expected fail={expect_fail}, got {h}")
            ok = False
    return ok


def check_tree(root):
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = sorted(k10d_headers.all_c_files(os.path.join(root, "cpu", "src")))
    if not files:
        print(f"ERROR: check_lsl_shift_mask: scanned 0 files under {root!r}")
        return 1
    all_hits = []
    for p in files:
        rel = os.path.relpath(p, root)
        txt = open(p, errors="replace").read()
        if "0xf" not in txt and "0x0f" not in txt and "15" not in txt:
            continue
        all_hits.extend(check_source(txt, rel))
    if all_hits:
        print(f"FAIL: check_lsl_shift_mask: {len(all_hits)} spurious 4-bit shift mask(s) across {len(files)} files:")
        for rel, lno, expr in all_hits[:50]:
            print(f"  {rel}:{lno}: {expr}")
        return 1
    print(f"PASS: check_lsl_shift_mask: 0 spurious 4-bit shift masks across {len(files)} files")
    return 0


def main():
    args = sys.argv[1:]
    if "--self-test" in args:
        if not run_self_test():
            sys.exit(1)
        if len(args) == 1:
            sys.exit(0)
    pos = [a for a in args if not a.startswith("--")]
    root = pos[0] if pos else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    sys.exit(check_tree(root))


if __name__ == "__main__":
    main()
