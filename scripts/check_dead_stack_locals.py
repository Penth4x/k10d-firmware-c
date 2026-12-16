#!/usr/bin/env python3
"""check_dead_stack_locals.py — HARD gate check for write-only *Stack_* locals.

Flags any function in cpu/src/ that declares a standalone scalar *Stack_* local
outside a struct {} which is written (via `v = ...;`) and never read or had its
address taken. In Ghidra decompiles, these are fields adjacent to a stack buffer
passed by address (or trailing fields of a partially structified _cfg_* buffer)
which GCC -Os silently deletes as dead stores.

Exit status: 0 if clean, 1 if any violations found.
"""
import pathlib
import re
import sys

TYPE_PAT = (
    r"(?:const\s+)?(?:unsigned\s+|signed\s+)?"
    r"(?:uint8_t|uint16_t|uint32_t|int8_t|int16_t|int32_t|ushort|short|int|uint|"
    r"byte|char|undefined[124]?|ulong|long|bool|"
    r"void\s*\*|int\s*\*|short\s*\*|uint16_t\s*\*|uint32_t\s*\*|"
    r"uint8_t\s*\*|char\s*\*|byte\s*\*)"
)


def scan_tree(src_root: pathlib.Path):
    hits = {}
    checked = 0
    for f in sorted(src_root.rglob("*.c")):
        checked += 1
        txt = f.read_text(errors="replace")
        if "Stack_" not in txt:
            continue
        i = txt.find("{")
        if i < 0:
            continue
        body = txt[i:]
        no_struct = re.sub(r"struct\s*\{[^}]*\}\s*\w+\s*;", "", body, flags=re.S)
        decls = re.findall(
            rf"^\s+{TYPE_PAT}\s+([a-zA-Z0-9_]*Stack_[0-9a-fA-F]+)\s*;",
            no_struct,
            re.M,
        )
        for v in decls:
            occ = [l.strip() for l in body.splitlines() if re.search(rf"\b{re.escape(v)}\b", l)]
            non_wo = []
            for l in occ:
                if re.match(rf"^{TYPE_PAT}\s+{re.escape(v)}\s*;", l):
                    continue
                if re.match(rf"^{re.escape(v)}\s*=[^=]", l) and not re.search(
                    rf"\b{re.escape(v)}\b", l.split("=", 1)[1]
                ):
                    continue
                non_wo.append(l)
            if not non_wo and len(occ) >= 2:
                hits.setdefault(str(f.relative_to(src_root)), []).append(v)
    return checked, hits


def main():
    root = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent.parent / "cpu" / "src"
    checked, hits = scan_tree(root)
    nvars = sum(len(v) for v in hits.values())
    print(f"check_dead_stack_locals: {len(hits)} file(s) ({nvars} write-only *Stack_* local(s)) across {checked} files")
    for fn, vs in sorted(hits.items()):
        print(f"  {fn}: {vs}")
    sys.exit(1 if hits else 0)


if __name__ == "__main__":
    main()
