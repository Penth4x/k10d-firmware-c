#!/usr/bin/env python3
"""check_extraout_uninit.py -- hard gate guard: zero uninitialized extraout_* reads under GCC -Os.

Compiles every C file in cpu/src mentioning extraout_ with GCC -Os -Wuninitialized -Wmaybe-uninitialized
and fails (exit 1) if any extraout_* variable is read uninitialized.
"""
import glob, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
TOOLCHAIN = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
CC = os.path.join(TOOLCHAIN, "bin", "fr30-elf-gcc")
CFLAGS = [
    "-Os", "-std=gnu89", "-ffreestanding", "-funsigned-char", "-fleading-underscore",
    "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-fwrapv", "-fno-ivopts",
    "-Wuninitialized", "-Wmaybe-uninitialized",
    "-Wno-incompatible-pointer-types", "-Wno-int-conversion",
    "-Wno-implicit-function-declaration", "-Wno-return-type",
    "-S", "-o", "/dev/null",
    "-I", os.path.join(ROOT, "gnu-compat", "include"),
    "-I", os.path.join(ROOT, "cpu", "include"),
    "-D__GNUC_FR30__",
]

def check_one(path):
    r = subprocess.run([CC] + CFLAGS + [path], capture_output=True, text=True)
    if r.returncode != 0:
        return os.path.relpath(path, ROOT), ["COMPILE ERROR: " + (r.stderr.splitlines()[0] if r.stderr else "rc=" + str(r.returncode))]
    hits = [l for l in r.stderr.splitlines() if "extraout_" in l and "uninitialized" in l]
    return os.path.relpath(path, ROOT), hits

def main():
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = [f for f in k10d_headers.all_c_files(os.path.join(ROOT, "cpu", "src"))
             if "extraout_" in open(f, errors="replace").read()]
    bad = []
    with ThreadPoolExecutor(max_workers=min(32, os.cpu_count() or 8)) as ex:
        for rel, hits in ex.map(check_one, files):
            if hits:
                bad.append((rel, hits))
    total = sum(len(h) for _, h in bad)
    print(f"check_extraout_uninit: {total} warning(s) across {len(bad)} of {len(files)} file(s) mentioning extraout_")
    for rel, hits in bad:
        for h in hits:
            print(f"  {rel}: {h}")
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(main())
