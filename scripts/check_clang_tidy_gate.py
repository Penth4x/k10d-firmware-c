#!/usr/bin/env python3
"""HARD gate check [27/30]: clang-tidy zero-allowlist gate on cleared bug classes.

Runs clang-tidy (v23) across cpu/src/**/*.c with powerpc-unknown-elf (big-endian 32-bit,
matching FR30 data widths) and enforces ZERO parse errors (`clang-diagnostic-error`) and
ZERO findings across every cleared check in ENFORCED_CHECKS (zero allowlists).

Fails loud (exit 2) if the clang-tidy binary is missing or unexecutable.
"""

import argparse
import glob
import os
import re
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor

DEFAULT_CLANG_TIDY = "/home/memorai/tools/clang-tidy-venv/bin/clang-tidy"

ENFORCED_CHECKS = [
    "bugprone-infinite-loop",
    "bugprone-chained-comparison",
    "clang-analyzer-core.uninitialized.UndefReturn",
    "clang-analyzer-core.CallAndMessage",
    "clang-analyzer-core.NullPointerArithm",
    "clang-analyzer-core.UndefinedBinaryOperatorResult",
    "clang-analyzer-core.uninitialized.Assign",
    "clang-analyzer-core.NullDereference",
    "clang-analyzer-deadcode.DeadStores",
    "misc-redundant-expression",
    "bugprone-branch-clone",
    "bugprone-unhandled-code-paths",
]

DIAG_RE = re.compile(
    r"^(.+?):(\d+):(\d+):\s+(warning|error):\s+(.*?)\s+\[([^\]]+)\]$"
)


def run_batch(clang_tidy: str, root: str, checks_arg: str, batch: list[str], is_companion: bool) -> list[str]:
    cmd = [
        clang_tidy,
        f"--checks={checks_arg}",
        "--quiet",
        *batch,
        "--",
        "--target=powerpc-unknown-elf",
        "-std=gnu89",
        "-funsigned-char",
        "-ffreestanding",
        "-fno-strict-aliasing",
        "-D__interrupt=__attribute__((interrupt))",
        "-Wno-everything",
    ]
    if is_companion:
        cmd += [
            "-include", os.path.join(root, "gnu-compat", "include-gnu", "gnu_compat_intrinsics.h"),
            "-I", os.path.join(root, "gnu-compat", "include"),
            "-I", os.path.join(root, "companion", "include"),
            "-I", os.path.join(root, "cpu", "include"),
        ]
    else:
        cmd += [
            "-I", os.path.join(root, "gnu-compat", "include"),
            "-I", os.path.join(root, "cpu", "include"),
        ]
    r = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    hits = []
    for line in r.stdout.splitlines():
        m = DIAG_RE.match(line)
        if not m:
            continue
        path, lno, col, sev, msg, chk = m.groups()
        if sev == "error" or chk == "clang-diagnostic-error" or chk in ENFORCED_CHECKS:
            rel = os.path.relpath(path, root) if os.path.isabs(path) else path
            hits.append(f"{rel}:{lno}:{col}: {sev}: {msg} [{chk}]")
    if r.returncode not in (0, 1) and not hits:
        hits.append(f"{batch[0]}:0:0: error: clang-tidy exited with rc={r.returncode}")
    return hits


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap.add_argument("--clang-tidy", default=os.environ.get("CLANG_TIDY", DEFAULT_CLANG_TIDY))
    ap.add_argument("--jobs", type=int, default=16)
    ap.add_argument("--batch-size", type=int, default=32)
    ap.add_argument("--files", nargs="*", help="Optional explicit file list (for known-answer tests)")
    args = ap.parse_args()

    if not os.path.isfile(args.clang_tidy) or not os.access(args.clang_tidy, os.X_OK):
        print(f"FAIL: check_clang_tidy_gate.py: clang-tidy binary not found or not executable: {args.clang_tidy}")
        return 2

    root = os.path.abspath(args.root)
    if args.files:
        files = [f if os.path.isabs(f) else os.path.abspath(os.path.join(root, f)) for f in args.files]
        missing = [f for f in files if not os.path.isfile(f)]
        if missing:
            print(f"FAIL: check_clang_tidy_gate.py: missing file(s): {', '.join(missing[:5])}")
            return 2
    else:
        files = sorted(
            glob.glob(os.path.join(root, "cpu", "src", "**", "*.c"), recursive=True)
            + glob.glob(os.path.join(root, "companion", "src", "**", "*.c"), recursive=True)
        )

    # Partition into cpu vs companion batches (branched include flags)
    cpu_files = [f for f in files if not os.path.relpath(f, root).startswith("companion/")]
    comp_files = [f for f in files if os.path.relpath(f, root).startswith("companion/")]

    checks_arg = "-*," + ",".join(ENFORCED_CHECKS)
    cpu_batches = [cpu_files[i : i + args.batch_size] for i in range(0, len(cpu_files), args.batch_size)]
    comp_batches = [comp_files[i : i + args.batch_size] for i in range(0, len(comp_files), args.batch_size)]

    t0 = time.monotonic()
    violations: list[str] = []
    with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, len(cpu_batches) + len(comp_batches)))) as ex:
        for batch_hits in ex.map(lambda b: run_batch(args.clang_tidy, root, checks_arg, b[0], b[1]),
                                  [(b, False) for b in cpu_batches] + [(b, True) for b in comp_batches]):
            violations.extend(batch_hits)
    elapsed = time.monotonic() - t0

    violations = sorted(set(violations))
    if violations:
        print(
            f"FAIL: check_clang_tidy_gate.py: {len(violations)} violation(s) across {len(files)} file(s) "
            f"({elapsed:.1f}s; enforced: {', '.join(ENFORCED_CHECKS)})"
        )
        for v in violations[:50]:
            print(f"  {v}")
        return 1

    print(
        f"PASS: check_clang_tidy_gate.py: 0 violations across {len(files)} file(s) "
        f"({elapsed:.1f}s; 0 parse errors; enforced: {', '.join(ENFORCED_CHECKS)})"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
