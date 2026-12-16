#!/usr/bin/env python3
"""check_unrecovered_jumptable.py -- HARD gate guard (task #10):
zero UNRECOVERED_JUMPTABLE, 'Could not recover jumptable', halt_baddata(), or
halt_unimplemented() calls across cpu/src, cpu/include, and gnu-compat.

Exit 0 if clean, 1 if any unrecovered jumptable or bad-instruction artifact remains.
"""
import argparse
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)

PATTERNS = [
    ("UNRECOVERED_JUMPTABLE", re.compile(r"\bUNRECOVERED_JUMPTABLE\b")),
    ("UNRECOVERED_WARNING", re.compile(r"Could not recover jumptable")),
    ("HALT_BADDATA", re.compile(r"(?m)^(?!\s*#\s*define\b).*\bhalt_(?:baddata|unimplemented)\s*\(")),
]


def scan_root(root):
    hits = []
    nfiles = 0
    for sub in ("cpu/src", "cpu/include", "gnu-compat"):
        base = os.path.join(root, sub)
        if not os.path.isdir(base):
            continue
        for dp, _, fs in os.walk(base):
            for fn in sorted(fs):
                if not fn.endswith((".c", ".h")):
                    continue
                nfiles += 1
                p = os.path.join(dp, fn)
                rel = os.path.relpath(p, root)
                txt = open(p, encoding="utf-8", errors="replace").read()
                for kind, rx in PATTERNS:
                    m = rx.search(txt)
                    if m:
                        ln = txt.count("\n", 0, m.start()) + 1
                        hits.append((kind, rel, ln, m.group(0).strip()))
    return nfiles, hits


def main():
    ap = argparse.ArgumentParser(description="HARD gate guard for unrecovered jumptables and halt_baddata (task #10).")
    ap.add_argument("--root", default=DEFAULT_ROOT)
    args = ap.parse_args()
    nfiles, hits = scan_root(os.path.abspath(args.root))
    if hits:
        print(f"FAIL: check_unrecovered_jumptable: {len(hits)} artifact(s) across {len({h[1] for h in hits})} of {nfiles} files")
        for kind, rel, ln, tok in hits:
            print(f"  [{kind}] {rel}:{ln}: {tok}")
        return 1
    print(f"PASS: check_unrecovered_jumptable: 0 UNRECOVERED_JUMPTABLE/halt_baddata artifacts across {nfiles} files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
