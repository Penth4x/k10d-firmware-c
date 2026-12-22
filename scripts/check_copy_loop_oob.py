#!/usr/bin/env python3
"""check_copy_loop_oob.py -- HARD gate check for out-of-bounds Ghidra copy loops on stack locals.

Class 9 (found live in b1_raw_multishot_play zoom x1.2 solid-green screen + 9-image `?`
thumbnails):
  Ghidra emits 4-byte-stepped struct-copy loops using a preceding stack local as the base
  pointer (because in stock the two locals were adjacent on the stack):
      copy_transformed_pair(local_84, param_3);
      iVar11 = 8;
      do {
        iVar16 = iVar11 + -4;
        *(uint32_t *)((int)auStack_2e4 + iVar11) = *(uint32_t *)((int)auStack_88 + iVar11);
        iVar11 = iVar16;
      } while (iVar16 != 0);
  When `auStack_88` (4 bytes) and `local_84` (8 bytes) are NOT merged into the same struct,
  or when `_cfg_60.auStack_48` (last 4 bytes of `_cfg_60`) is indexed at `+4`..`+8` expecting
  a separate `local_44[2]`, GCC lays them out independently so the copy loop reads/writes
  out of bounds (producing zero-width zoom crops in `search_and_apply_zoom_factor` and broken
  thumbnail descriptors in `process_sensor_readout_request_104ca646`).

This checker scans all C files in cpu/src/ for `*(T *)((int)BASE + idx [+ K])` copy-loop
accesses against both standalone stack locals (`Stack_*` / `local_*`) and fields of local
anonymous structs (`frame_`, `_cfg_*`, `_frm`), verifying that the maximum accessed byte
range fits inside the declared local or enclosing struct.

Usage:
  python3 scripts/check_copy_loop_oob.py [--self-test]
"""
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CPU_SRC = os.path.join(ROOT, "cpu", "src")

SZ = {
    "uint8_t": 1, "int8_t": 1, "char": 1, "uchar": 1, "byte": 1, "bool": 1,
    "undefined": 1, "undefined1": 1,
    "uint16_t": 2, "int16_t": 2, "short": 2, "ushort": 2, "undefined2": 2,
    "uint32_t": 4, "int32_t": 4, "int": 4, "uint": 4, "long": 4, "ulong": 4,
    "undefined4": 4, "float": 4, "uintptr_t": 4, "code": 4,
    "uint64_t": 8, "int64_t": 8, "double": 8, "undefined8": 8, "longlong": 8, "ulonglong": 8,
}

STRUCT_RE = re.compile(r"struct\s*\{([^}]*)\}\s*(\w+)\s*;", re.S)
FIELD_RE = re.compile(
    r"^(?:unsigned\s+|signed\s+|const\s+)*(\w+)(\s*\*+\s*|\s+)(\w+)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;$"
)
LOOP_ACCESS_RE = re.compile(
    r"\*\s*\([^)]+\*\s*\)\s*\(\s*(?:\([^)]+\)\s*)?(&?\s*[\w.]+)\s*\+\s*(\w+)(?:\s*\+\s*(-?(?:0x[0-9a-fA-F]+|\d+)))?\s*\)"
)


def parse_local_structs(src):
    res = {}
    for m in STRUCT_RE.finditer(src):
        body, sname = m.group(1), m.group(2)
        off = 0
        fields = {}
        ok = True
        body_clean = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
        for stmt in body_clean.split(";"):
            line = stmt.strip()
            if not line:
                continue
            fm = FIELD_RE.match(line + ";")
            if not fm:
                ok = False
                break
            ty, ptr, fn, cnt = fm.group(1), fm.group(2).strip(), fm.group(3), fm.group(4)
            n = int(cnt, 0) if cnt else 1
            if "*" in ptr:
                es = 4
            elif ty in SZ:
                es = SZ[ty]
            else:
                ok = False
                break
            align = min(es, 4)
            if off % align:
                off += align - (off % align)
            fields[fn] = off
            off += es * n
        if ok:
            res[sname] = (fields, off)
    return res


def iter_function_slices(src):
    """Yield (fn_text, base_line_0) for each top-level brace-delimited function body."""
    lines = src.splitlines(keepends=True)
    depth = 0
    fn_start = 0
    in_fn = False
    for i, ln in enumerate(lines):
        # Strip line/block comments and string literals loosely for brace counting
        clean = re.sub(r"//.*", "", ln)
        clean = re.sub(r"/\*.*?\*/", "", clean)
        clean = re.sub(r'"(?:\\.|[^"\\])*"', '""', clean)
        opens = clean.count("{")
        closes = clean.count("}")
        if depth == 0 and opens > 0:
            in_fn = True
        depth += opens - closes
        if depth < 0:
            depth = 0
        if in_fn and depth == 0:
            yield "".join(lines[fn_start:i + 1]), fn_start
            fn_start = i + 1
            in_fn = False
    if fn_start < len(lines):
        yield "".join(lines[fn_start:]), fn_start


def _check_function_slice(src, rel, base_line_0):
    if "!= 0);" not in src:
        return []
    hits = []
    seen = set()
    structs = parse_local_structs(src)
    for m in LOOP_ACCESS_RE.finditer(src):
        expr, idxv, add_s = m.group(1).strip(), m.group(2), m.group(3)
        add = int(add_s, 0) if add_s else 0
        ctx = src[max(0, m.start() - 250):m.start()]
        lm = re.findall(rf"\b{re.escape(idxv)}\s*=\s*(0x[0-9a-fA-F]+|\d+)\s*;", ctx)
        if not lm:
            continue
        lmax = int(lm[-1], 0)
        if re.search(rf"\b{re.escape(idxv)}\s*=\s*\w+\s*\+\s*-4\s*;", src[max(0, m.start() - 120):m.start()]):
            max_i = lmax - 4
        else:
            max_i = lmax
        if max_i < 0:
            continue
        line_no = base_line_0 + src.count("\n", 0, m.start()) + 1
        clean_expr = expr.lstrip("&").strip()
        if "." in clean_expr:
            sn, fn = clean_expr.split(".", 1)
            if sn not in structs or fn not in structs[sn][0]:
                continue
            foff = structs[sn][0][fn]
            stot = structs[sn][1]
            end_off = foff + max_i + add + 4
            if end_off > stot:
                key = (rel, line_no, clean_expr)
                if key not in seen:
                    seen.add(key)
                    hits.append((
                        rel, line_no,
                        f"{clean_expr} (off {foff}/{stot}) +{idxv}({max_i})+{add} reaches byte {end_off} > struct size {stot}",
                    ))
        else:
            var = clean_expr
            if not ("Stack_" in var or var.startswith("local_")):
                continue
            # Match standalone local declaration (not a field inside struct { ... })
            src_no_structs = STRUCT_RE.sub("", src)
            dm = re.search(
                rf"^\s*(?:unsigned\s+|signed\s+|const\s+)*(\w+)(\s*\*+\s*|\s+){re.escape(var)}\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;",
                src_no_structs, re.M,
            )
            if not dm:
                continue
            ty, ptr, cnt = dm.group(1), dm.group(2), dm.group(3)
            if "*" in ptr:
                continue
            n = int(cnt, 0) if cnt else 1
            es = SZ.get(ty, 4)
            sz = es * n
            has_byte_cast = bool(re.search(r"\(\s*(?:int|uint|uintptr_t|uint8_t\s*\*|byte\s*\*|char\s*\*)\s*\)", m.group(0)))
            step_scale = 1 if has_byte_cast else es
            end_off = (max_i + add) * step_scale + 4
            if end_off > sz:
                key = (rel, line_no, var)
                if key not in seen:
                    seen.add(key)
                    hits.append((
                        rel, line_no,
                        f"{var} (size {sz} B) +{idxv}({max_i})+{add} reaches byte {end_off} > local size {sz}",
                    ))
    return hits


def check_source(src, rel):
    if "!= 0);" not in src:
        return []
    hits = []
    for fn_src, base_line_0 in iter_function_slices(src):
        hits.extend(_check_function_slice(fn_src, rel, base_line_0))
    return hits


def run_self_test():
    bad_nostruct = """
void process_sensor_readout_request_104ca646(void *param_2) {
  int iVar7, iVar12;
  struct { uint32_t auStack_54[7]; } _cfg_58;
  uint16_t auStack_14[2];
  uint8_t local_10[8];
  copy_structured_record_104bbb28(local_10, param_2);
  iVar7 = 8;
  do {
    iVar12 = iVar7 + -4;
    *(uint32_t *)((int)_cfg_58.auStack_54 + iVar7) = *(uint32_t *)((int)auStack_14 + iVar7);
    iVar7 = iVar12;
  } while (iVar12 != 0);
}
"""
    good_nostruct = """
void process_sensor_readout_request_104ca646(void *param_2) {
  int iVar7, iVar12;
  struct { uint32_t auStack_54[7]; } _cfg_58;
  struct { uint16_t auStack_14[2]; uint8_t local_10[8]; } _cfg_2c;
  copy_structured_record_104bbb28(_cfg_2c.local_10, param_2);
  iVar7 = 8;
  do {
    iVar12 = iVar7 + -4;
    *(uint32_t *)((int)_cfg_58.auStack_54 + iVar7) = *(uint32_t *)((int)_cfg_2c.auStack_14 + iVar7);
    iVar7 = iVar12;
  } while (iVar12 != 0);
}
"""
    bad_struct = """
void search_and_apply_zoom_factor(void) {
  int iVar10, iVar11;
  struct { uint32_t auStack_60[4]; uint16_t uStack_50; uint16_t uStack_4e; uint16_t uStack_4c; uint16_t uStack_4a; uint16_t auStack_48[2]; } _cfg_60;
  uint32_t local_44[2];
  struct { uint16_t auStack_88[2]; uint8_t local_84[8]; } _cfg_bc;
  iVar10 = 8;
  do {
    iVar11 = iVar10 + -4;
    *(uint32_t *)((int)_cfg_60.auStack_48 + iVar10) = *(uint32_t *)((int)_cfg_bc.auStack_88 + iVar10);
    iVar10 = iVar11;
  } while (iVar11 != 0);
}
"""
    good_struct = bad_struct.replace(
        "uint16_t auStack_48[2]; } _cfg_60;\n  uint32_t local_44[2];",
        "uint16_t auStack_48[2]; uint32_t local_44[2]; } _cfg_60;",
    )
    multi_good = """
void earlier_fn(void) {
  struct { uint32_t auStack_20[4]; } _cfg_58;
  _cfg_58.auStack_20[0] = 0;
}
void later_fn_good(void) {
  int iVar5, iVar8;
  uint32_t auStack_20[5];
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)((int)auStack_20 + iVar5) = *(uint32_t *)((int)auStack_20 + iVar5 + 8);
    iVar5 = iVar8;
  } while (iVar8 != 0);
}
"""
    multi_bad = """
void earlier_fn(void) {
  uint32_t auStack_20[5];
  auStack_20[0] = 0;
}
void later_fn_bad(void) {
  int iVar5, iVar8;
  uint32_t auStack_20[4];
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)((int)auStack_20 + iVar5) = *(uint32_t *)((int)auStack_20 + iVar5 + 8);
    iVar5 = iVar8;
  } while (iVar8 != 0);
}
"""
    cases = [
        ("process_sensor_readout_request_104ca646 BAD", bad_nostruct, True),
        ("process_sensor_readout_request_104ca646 GOOD", good_nostruct, False),
        ("search_and_apply_zoom_factor BAD", bad_struct, True),
        ("search_and_apply_zoom_factor GOOD", good_struct, False),
        ("multi-func shadowing GOOD", multi_good, False),
        ("multi-func shadowing BAD", multi_bad, True),
    ]
    ok = True
    for name, src, expect_fail in cases:
        h = check_source(src, name + ".c")
        got = len(h) > 0
        if got == expect_fail:
            print(f"SELF-TEST PASS [{name}]: fail={got} ({len(h)} hit(s))")
        else:
            print(f"SELF-TEST FAIL [{name}]: expected fail={expect_fail}, got {h}")
            ok = False
    return ok


def main():
    if "--self-test" in sys.argv:
        if not run_self_test():
            sys.exit(1)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(CPU_SRC)
    all_hits = []
    for p in files:
        rel = os.path.relpath(p, ROOT)
        src = open(p, errors="replace").read()
        all_hits.extend(check_source(src, rel))
    if all_hits:
        print(f"FAIL: {len(all_hits)} out-of-bounds stack copy-loop site(s):")
        for rel, lno, msg in all_hits:
            print(f"  {rel}:{lno}: {msg}")
        sys.exit(1)
    print(f"PASS: 0 out-of-bounds stack copy-loop violations across {len(files)} files")


if __name__ == "__main__":
    main()
