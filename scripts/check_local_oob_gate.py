#!/usr/bin/env python3
"""HARD gate check [25/28]: Local OOB, escaped frame neighbours, and -funsigned-char negative locals.

Enforces zero violations (zero allowlists) across four layers:
  1. [BUILD_FLAGS] Makefile.gnu must enforce --param=min-pagesize=0, -Warray-bounds=2,
     -Werror=array-bounds, and -Werror=stringop-overflow so GCC rejects OOB local/frame
     accesses across all 16,073 C files on every build.
  2. [OOB_LOCALS] scripts/check_oob_locals.py must report 0 out-of-bounds local-array accesses.
  3. [ESCAPED_FRAME_NEIGHBOURS] scripts/check_escaped_frame_neighbours.py must report 0
     escaped locals with write-only frame neighbours.
  4. [UNSIGNED_CHAR_NEG_LOCAL] Zero plain `char` locals assigned negative literals under
     -funsigned-char (which silently wrap to 128..255, turning negative frame offsets into
     +256 OOB reads or folding bounds checks to dead code / returning +250..+251 instead of -6..-5).
"""

import argparse
import glob
import os
import re
import subprocess
import sys


REQUIRED_FLAGS = [
    "--param=min-pagesize=0",
    "-Warray-bounds=2",
    "-Werror=array-bounds",
    "-Werror=stringop-overflow",
]


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def check_build_flags(root: str) -> list[str]:
    mk = os.path.join(root, "Makefile.gnu")
    if not os.path.isfile(mk):
        return [f"[BUILD_FLAGS] Makefile.gnu missing at {mk}"]
    txt = open(mk, "r", errors="replace").read()
    errs = []
    for flag in REQUIRED_FLAGS:
        if flag not in txt:
            errs.append(f"[BUILD_FLAGS] Makefile.gnu missing required flag: {flag}")
    return errs


def check_subscript(script_path: str, args: list[str], tag: str) -> tuple[list[str], str]:
    p = subprocess.run(
        [sys.executable, script_path] + args,
        capture_output=True,
        text=True,
    )
    out = (p.stdout + p.stderr).strip()
    if p.returncode != 0:
        lines = [l for l in out.splitlines() if l.strip()]
        summary = lines[0] if lines else f"rc={p.returncode}"
        errs = [f"[{tag}] {summary}"]
        for l in lines[1:12]:
            errs.append(f"  {l}")
        return errs, out
    return [], out


def check_unsigned_char_neg_locals(root: str) -> tuple[list[str], int]:
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    src_root = os.path.join(root, "cpu", "src")
    files = k10d_headers.all_c_files(src_root)
    errs = []
    decl_re = re.compile(r"(?<!signed\s)(?<!unsigned\s)\bchar\s+([A-Za-z_]\w*)\s*[;=]")
    for path in files:
        txt = strip_comments(open(path, "r", errors="replace").read())
        decls = set(decl_re.findall(txt))
        if not decls:
            continue
        rel = os.path.relpath(path, root)
        for v in sorted(decls):
            if re.search(rf"\b{re.escape(v)}\s*=\s*-[0-9xXa-fA-F]", txt) or re.search(
                rf"\b{re.escape(v)}\s*=\s*\(\s*char\s*\)\s*-", txt
            ):
                errs.append(
                    f"[UNSIGNED_CHAR_NEG_LOCAL] {rel}: plain `char {v}` assigned negative literal under -funsigned-char"
                )
    return errs, len(files)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=None, help="Repository root (default: parent of scripts/)")
    args = ap.parse_args()

    script_dir = os.path.dirname(os.path.abspath(__file__))
    root = os.path.abspath(args.root) if args.root else os.path.dirname(script_dir)

    violations: list[str] = []

    violations.extend(check_build_flags(root))

    oob_errs, oob_out = check_subscript(
        os.path.join(script_dir, "check_oob_locals.py"),
        [os.path.join(root, "cpu", "src")],
        "OOB_LOCALS",
    )
    violations.extend(oob_errs)

    esc_errs, esc_out = check_subscript(
        os.path.join(script_dir, "check_escaped_frame_neighbours.py"),
        ["--root", root],
        "ESCAPED_FRAME_NEIGHBOURS",
    )
    violations.extend(esc_errs)

    neg_errs, n_files = check_unsigned_char_neg_locals(root)
    violations.extend(neg_errs)

    if violations:
        print(
            f"FAIL: check_local_oob_gate.py: {len(violations)} violation(s) across {n_files} files (root={root})"
        )
        for v in violations[:40]:
            print(f"  {v}")
        if len(violations) > 40:
            print(f"  ... ({len(violations) - 40} more)")
        return 1

    print(
        f"PASS: check_local_oob_gate.py: 0 violations across {n_files} files "
        f"(Makefile.gnu -Werror=array-bounds/-Werror=stringop-overflow, 0 OOB locals, "
        f"0 escaped frame neighbours, 0 negative plain-char locals)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
