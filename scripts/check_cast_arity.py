#!/usr/bin/env python3
"""check_cast_arity.py — HARD gate check for arity-dropping function-pointer casts.

Flags any call in cpu/src/ of the form `((ret (*)(...))known_func)(args...)`
where `known_func` is declared in cpu/include/funcs.h and the cast call passes
fewer arguments than the prototype requires (or casts a known function to a
different signature to silence C arity checks). In Ghidra decompiles, these
arise when r4/r5/r6/r7 were already live at entry or returned by the preceding
call and Ghidra omitted them from the call expression.

Exit status: 0 if clean, 1 if any violations found.
"""
import pathlib
import re
import sys

PROTO_RE = re.compile(
    r"^\s*[^/#\n][^;\n]*?\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*)\)\s*;",
    re.M,
)
CAST_CALL_RE = re.compile(
    r"\(\s*\([^()]*\(\s*\*\s*\)\s*\(([^()]*)\)\s*\)\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\("
)


def load_protos(funcs_h: pathlib.Path):
    txt = funcs_h.read_text(errors="replace")
    protos = {}
    for m in PROTO_RE.finditer(txt):
        name, params = m.group(1), m.group(2).strip()
        if params in ("", "void"):
            protos[name] = (0, False)
        else:
            parts = [p.strip() for p in params.split(",") if p.strip()]
            is_var = any("..." in p for p in parts)
            n = sum(1 for p in parts if "..." not in p)
            protos[name] = (n, is_var)
    return protos


def count_call_args(txt: str, start_idx: int) -> int:
    depth = 1
    i = start_idx
    n = len(txt)
    args = []
    cur = []
    while i < n and depth > 0:
        c = txt[i]
        if c == "(":
            depth += 1
            cur.append(c)
        elif c == ")":
            depth -= 1
            if depth == 0:
                a = "".join(cur).strip()
                if a:
                    args.append(a)
                break
            cur.append(c)
        elif c == "," and depth == 1:
            args.append("".join(cur).strip())
            cur = []
        else:
            cur.append(c)
        i += 1
    return len(args)


def scan_tree(src_root: pathlib.Path, funcs_h: pathlib.Path):
    protos = load_protos(funcs_h)
    hits = []
    checked = 0
    for f in sorted(src_root.rglob("*.c")):
        checked += 1
        txt = f.read_text(errors="replace")
        if "(*)" not in txt:
            continue
        for m in CAST_CALL_RE.finditer(txt):
            callee = m.group(2)
            if callee not in protos:
                continue
            n_proto, _ = protos[callee]
            n_args = count_call_args(txt, m.end())
            if n_args < n_proto:
                line = txt.count("\n", 0, m.start()) + 1
                hits.append((str(f.relative_to(src_root)), line, callee, n_args, n_proto))
    return checked, hits


def main():
    repo = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent.parent
    src_root = repo / "cpu" / "src"
    funcs_h = repo / "cpu" / "include" / "funcs.h"
    checked, hits = scan_tree(src_root, funcs_h)
    nfiles = len({h[0] for h in hits})
    print(f"check_cast_arity: {len(hits)} arity-dropping cast call(s) in {nfiles} file(s) across {checked} files")
    for rel, line, callee, na, np in hits:
        print(f"  {rel}:{line}: {callee} passed {na} < proto {np}")
    sys.exit(1 if hits else 0)


if __name__ == "__main__":
    main()
