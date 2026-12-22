#!/usr/bin/env python3
"""Run a bare-metal FR30 unit-test binary in qemu-system-frn and assert clean PASS."""
import os
import subprocess
import sys

def main():
    if len(sys.argv) < 2:
        print("Usage: run_fr30_tests.py <test_fr30.bin>", file=sys.stderr)
        sys.exit(2)
    bin_path = sys.argv[1]
    qemu = os.environ.get("QEMU_FRN", "/home/memorai/qemu-frn/build/qemu-system-frn")
    env = os.environ.copy()
    env["FRN_COMPANION"] = "0"
    env["FRN_ENTRY"] = "0x10000000"
    env["FRN_ETRACE"] = "/dev/null"
    env["FRN_ETRACE_MAXINSN"] = "500000"
    r = subprocess.run(
        ["timeout", "15", qemu, "-M", "k10d", "-bios", bin_path, "-display", "none"],
        env=env, text=True, capture_output=True,
    )
    out = r.stdout + r.stderr
    for ln in out.splitlines():
        if ln.startswith(("===", "FAIL ", "FR30_SUMMARY:")):
            print(ln)
    if "=== FR30_TESTS_ALL_PASSED ===" not in out or "FAIL " in out:
        print("ERROR: FR30 bare-metal test suite did not pass cleanly!", file=sys.stderr)
        print("--- raw output ---", file=sys.stderr)
        print(out[-2000:], file=sys.stderr)
        sys.exit(1)
    sys.exit(0)

if __name__ == "__main__":
    main()
