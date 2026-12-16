#!/usr/bin/env python3
"""check_struct_overflow.py — HARD gate check for constant-overflow struct field ops.

Flags any assignment or comparison in cpu/src/ of an integer constant exceeding
the declared width of a cls_* struct field in cpu/include/structs.h (e.g.,
assigning 0x280 / 0x1e0 / 0x200 to a uint8_t field, which silently truncates
640x480 to 128x224 or 512 to 0).

Exit status: 0 if clean, 1 if any violations found.
"""
import pathlib
import re
import sys

STRUCT_START_RE = re.compile(r"^typedef struct (\w+)\s*\{")
FIELD_RE = re.compile(
    r"^\s+(uint8_t|int8_t|char|byte|uchar|uint16_t|int16_t|short|ushort)\s+(field[A-Za-z0-9_]+)\s*;"
)
VTYPE_RE = re.compile(r"\b(cls_[0-9a-f]+)\s*\*\s*(\w+)")
OP_RE = re.compile(r"(\w+)->(field[A-Za-z0-9_]+)\s*(=|==|!=|<=|>=|<|>)\s*(0x[0-9a-fA-F]+|\d+)\b")


def load_fields(structs_h: pathlib.Path):
    fields = {}
    cur_s = None
    for ln in structs_h.read_text(errors="replace").splitlines():
        m = STRUCT_START_RE.match(ln)
        if m:
            cur_s = m.group(1)
            continue
        if ln.startswith("}"):
            cur_s = None
            continue
        if cur_s:
            fm = FIELD_RE.match(ln)
            if fm:
                bits = 8 if fm.group(1) in ("uint8_t", "int8_t", "char", "byte", "uchar") else 16
                fields[(cur_s, fm.group(2))] = bits
    return fields


def main():
    repo = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent.parent
    src_root = repo / "cpu" / "src"
    structs_h = repo / "cpu" / "include" / "structs.h"
    fields = load_fields(structs_h)

    hits = []
    c_files = sorted(src_root.rglob("*.c"))
    for f in c_files:
        txt = f.read_text(errors="replace")
        if "->field" not in txt:
            continue
        vtypes = {vm.group(2): vm.group(1) for vm in VTYPE_RE.finditer(txt)}
        for m in OP_RE.finditer(txt):
            var, fld, op, val_s = m.group(1), m.group(2), m.group(3), m.group(4)
            st = vtypes.get(var)
            if not st or (st, fld) not in fields:
                continue
            bits = fields[(st, fld)]
            limit = 0xFF if bits == 8 else 0xFFFF
            if int(val_s, 0) > limit:
                line = txt.count("\n", 0, m.start()) + 1
                hits.append((str(f.relative_to(src_root)), line, bits, st, fld, op, val_s))

    nfiles = len({h[0] for h in hits})
    print(f"check_struct_overflow: {len(hits)} constant-overflow struct op(s) in {nfiles} file(s) across {len(c_files)} files")
    for rel, line, bits, st, fld, op, val_s in hits:
        print(f"  {rel}:{line}: ({bits}b) {st}->{fld} {op} {val_s}")
    sys.exit(1 if hits else 0)


if __name__ == "__main__":
    main()
