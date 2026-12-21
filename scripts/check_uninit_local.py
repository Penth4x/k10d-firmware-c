#!/usr/bin/env python3
"""check_uninit_local.py -- HARD gate guard: zero 'local' uninitialized reads under FR30 GCC -Os.

Compiles every C file in cpu/src with FR30 GCC -Os -Wuninitialized -Wmaybe-uninitialized
(matching Makefile.gnu flags) and fails (exit 1) if any plain local variable (class 'local')
is read uninitialized or maybe-uninitialized.

Non-'local' Ghidra register/stack/CFG placeholders (classified identically to
scripts/check_uninitialized.py, plus FR30 in_mdl and UNRECOVERED_JUMPTABLE) are tracked
separately and do not fail this guard.

Usage:
  FR30_TOOLCHAIN=/home/memorai/fr30-toolchain \
    python3 scripts/check_uninit_local.py [--src cpu/src]
"""
import argparse
import glob
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)

NON_LOCAL = [
    ("return", re.compile(r"^(extraout_\w+)$")),
    ("stack-arg", re.compile(r"^(in_stack_\w+|stack_ptr|saved_retaddr)$")),
    ("forwarded-reg", re.compile(
        r"^(caller_r\d+\w*|r\d+_in\w*|reg_r\d+\w*|dropped_r\d+\w*|saved_r\d+\w*|ev_call_arg_r\d+\w*|in_mdl)$"
    )),
    ("flag", re.compile(r"^in_[A-Z]F$")),
    ("jumptable", re.compile(r"^UNRECOVERED_JUMPTABLE$")),
]

WARN_RE = re.compile(
    r"^(.*?):(\d+):(?:\d+:)?\s*warning:\s*['\u2018]([^'\u2019]+)['\u2019]\s+"
    r"(is used uninitialized|may be used uninitialized).*?\[(-W[\w-]+)\]"
)


def classify(var_expr):
    base = var_expr.split(".")[-1].split("[")[0]
    for name, rx in NON_LOCAL:
        if rx.match(base):
            return name
    return "local"


def main():
    ap = argparse.ArgumentParser(description="HARD gate guard: 0 'local' uninit warnings under FR30 GCC -Os.")
    ap.add_argument("--root", default=DEFAULT_ROOT, help="Repository root containing cpu/ and gnu-compat/")
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    tc = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
    cc = os.path.join(tc, "bin", "fr30-elf-gcc")

    cflags = [
        "-Os", "-std=gnu89", "-ffreestanding", "-funsigned-char",
        "-fleading-underscore", "-fno-strict-aliasing", "-fno-delete-null-pointer-checks",
        "-fwrapv", "-fno-ivopts", "-fno-aggressive-loop-optimizations",
        "-D__interrupt=__attribute__((interrupt))",
        "-Wno-implicit-function-declaration",
        "-Wno-incompatible-pointer-types",
        "-Wno-int-conversion",
        "-Wno-int-to-pointer-cast",
        "-Wno-pointer-to-int-cast",
        "-Wno-switch-outside-range",
        "-Wno-compare-distinct-pointer-types",
        "-Wuninitialized", "-Wmaybe-uninitialized",
        "-I", os.path.join(root, "gnu-compat", "include"),
        "-I", os.path.join(root, "cpu", "include"),
        "-S", "-o", "/dev/null",
    ]
    env = dict(os.environ, TMPDIR=os.environ.get("TMPDIR", "/dev/shm"), LC_ALL="C")

    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(os.path.join(root, "cpu", "src"))
    t0 = time.monotonic()

    def check_one(path):
        r = subprocess.run([cc] + cflags + [path], capture_output=True, text=True, env=env)
        if r.returncode != 0:
            err = r.stderr.splitlines()[0] if r.stderr else f"rc={r.returncode}"
            return os.path.relpath(path, root), [("error", os.path.relpath(path, root), 0, err, "-Werror")]
        hits = []
        for line in r.stderr.splitlines():
            m = WARN_RE.match(line)
            if m:
                fp, ln, var, _how, fl = m.groups()
                cls = classify(var)
                if cls == "local":
                    hits.append((cls, os.path.relpath(fp, root), int(ln), var, fl))
        return os.path.relpath(path, root), hits

    bad = []
    workers = min(16, os.cpu_count() or 8)
    with ThreadPoolExecutor(max_workers=workers) as ex:
        for rel, hits in ex.map(check_one, files):
            if hits:
                bad.append((rel, hits))

    dt = time.monotonic() - t0
    total = sum(len(h) for _, h in bad)
    print(f"check_uninit_local: {total} 'local' uninitialized warning(s) across {len(bad)} of {len(files)} file(s) ({dt:.1f}s)")
    for rel, hits in bad[:40]:
        for _cls, fp, ln, var, fl in hits:
            loc = f"{fp}:{ln}" if fp != rel else f"{rel}:{ln}"
            print(f"  FAIL {rel} ({loc}): {var} [{fl}]")
    if len(bad) > 40:
        print(f"  ... (+{len(bad) - 40} more files)")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
