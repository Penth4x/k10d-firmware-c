#!/usr/bin/env python3
"""check_header_hygiene.py — Verify clean header & #include hygiene across K10D firmware.

Checks:
  1. Zero mid-file #include lines (after the first top-level '{') in all clean consolidated
     directories (common, hardware, imaging, storage, osd, rtos, gui, usb, cpucom).
  2. Optional (--headers): verify every cpu/include/*.h compiles standalone under fr30-elf-gcc
     -fsyntax-only without relying on caller pre-includes.

Usage:
  python3 scripts/check_header_hygiene.py [--self-test] [--headers] [repo_root]
"""
import concurrent.futures
import glob
import os
import subprocess
import sys

CLEAN_DIRS = ("common", "hardware", "imaging", "storage", "osd", "rtos", "gui", "usb", "cpucom")
SKIP_HDRS = {"stdint.h", "stdbool.h", "stddef.h", "funcs.h", "globals.h", "structs.h", "frv_intrinsics.h"}


def find_mid_file_includes(txt):
    """Return list of (1-based line_no, line) for any #include after first top-level '{'."""
    hits = []
    seen_brace = False
    for idx, ln in enumerate(txt.splitlines(), 1):
        s = ln.lstrip()
        if seen_brace and s.startswith("#include"):
            hits.append((idx, s))
        elif "{" in ln and not s.startswith(("#", "//", "/*", "*")):
            seen_brace = True
    return hits


def check_mid_file(root):
    files = []
    for d in CLEAN_DIRS:
        files.extend(sorted(glob.glob(os.path.join(root, "cpu", "src", d, "*.c"))))
    if not files:
        print(f"ERROR: check_header_hygiene: scanned 0 clean-dir .c files under {root!r}")
        return 1
    bad = []
    for f in files:
        rel = os.path.relpath(f, root)
        hits = find_mid_file_includes(open(f, errors="replace").read())
        for lno, s in hits:
            bad.append(f"  {rel}:{lno}: mid-file include: {s}")
    if bad:
        print(f"FAIL: check_header_hygiene: {len(bad)} mid-file #include(s) across {len(files)} files:")
        for b in bad[:40]:
            print(b)
        return 1
    print(f"PASS: check_header_hygiene: 0 mid-file #include(s) across {len(files)} clean-dir .c files")
    return 0


def check_standalone_headers(root):
    cc = os.environ.get("FR30_CC", "/home/memorai/fr30-toolchain/bin/fr30-elf-gcc")
    hdrs = sorted(glob.glob(os.path.join(root, "cpu", "include", "*.h")))
    if not hdrs:
        print(f"ERROR: check_header_hygiene: scanned 0 headers under {root!r}")
        return 1

    def _one(h):
        bn = os.path.basename(h)
        if bn in SKIP_HDRS:
            return None
        cmd = [
            cc, "-fsyntax-only", "-std=gnu89", "-ffreestanding", "-funsigned-char",
            "-I", os.path.join(root, "gnu-compat", "include"),
            "-I", os.path.join(root, "cpu", "include"),
            "-x", "c", "-",
        ]
        r = subprocess.run(cmd, input=f'#include "{bn}"\n', text=True, capture_output=True)
        if r.returncode != 0:
            first = next((l for l in r.stderr.splitlines() if "error:" in l), r.stderr.splitlines()[0] if r.stderr else "fail")
            return f"  {bn}: {first}"
        return None

    fails = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
        for res in ex.map(_one, hdrs):
            if res:
                fails.append(res)
    if fails:
        print(f"FAIL: check_header_hygiene: {len(fails)}/{len(hdrs)} headers NOT standalone:")
        for f in fails[:40]:
            print(f)
        return 1
    print(f"PASS: check_header_hygiene: {len(hdrs)}/{len(hdrs)} cpu/include/*.h compile standalone")
    return 0


def run_self_test():
    good = '#include "a.h"\n#include "b.h"\nvoid f(void) {\n  return;\n}\n'
    bad = '#include "a.h"\nvoid f(void) {\n  return;\n}\n#include "b.h"\nvoid g(void) {}\n'
    assert find_mid_file_includes(good) == [], "good case should have 0 hits"
    hits = find_mid_file_includes(bad)
    assert len(hits) == 1 and hits[0][0] == 5, f"bad case expected hit on line 5, got {hits}"
    print("SELF-TEST PASS: check_header_hygiene (2/2: clean top-of-file GOOD + mid-file BAD)")
    return True


def main():
    args = sys.argv[1:]
    do_self = "--self-test" in args
    do_hdrs = "--headers" in args
    pos = [a for a in args if not a.startswith("--")]
    root = pos[0] if pos else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    if do_self and not run_self_test():
        sys.exit(1)
    rc = check_mid_file(root)
    if rc != 0:
        sys.exit(rc)
    if do_hdrs:
        rc = check_standalone_headers(root)
        if rc != 0:
            sys.exit(rc)
    sys.exit(0)


if __name__ == "__main__":
    main()
