#!/usr/bin/env python3
"""check_narrow_struct_width.py — HARD gate check for 32-bit values truncated via narrow struct fields.

When Ghidra merged a base class struct with a subclass that placed a uint8_t or
uint16_t at an offset where a sibling subclass stores a 32-bit pointer/word, an
assignment like:
    ((cls_105b3cdc *)param_1)->field16_0x28 = iVar3;
emits a 16-bit `sth` instead of stock's 32-bit `st`, corrupting the 32-bit heap
pointer and crashing on virtual dispatch (`[BADPC] call -> 0x00000000` caught
live in Set-up Page 2 Brightness Level by b3_setup_pages23_clean_reset).

For every C file under cpu/src/, this checker parses all narrow scalar fields
(1-byte / 2-byte) from cpu/include/structs.h, finds every non-address-taken
store of a 32-bit expression into a narrow struct field (or non-address-taken
load from a narrow struct field), and checks stock FR60 disassembly at the same
function to flag any offset where stock ONLY performs 32-bit `st` (or `ld`) and
never `sth`/`stb` (or `lduh`/`ldub`).

Usage:
  python3 scripts/check_narrow_struct_width.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_narrow_struct_width.py --self-test [--stock <FWDC162B.BIN>]
"""
import argparse
import glob
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")

sys.path.insert(0, SCRIPT_DIR)
import frdis
from audit_regunset_subst import stock_insns

TYPE_SIZES = {
    "uint8_t": 1, "int8_t": 1, "char": 1, "bool": 1, "byte": 1, "uchar": 1,
    "uint16_t": 2, "int16_t": 2, "short": 2, "ushort": 2,
    "uint32_t": 4, "int32_t": 4, "int": 4, "uint": 4, "uintptr_t": 4,
}


def load_narrow_fields(structs_h_path: str) -> dict:
    sh = open(structs_h_path, errors="ignore").read()
    narrow = {}
    for m in re.finditer(r"typedef struct (\w+) \{([^}]*)\} \1;", sh):
        st, body = m.group(1), m.group(2)
        off = 0
        for line in body.splitlines():
            line = line.strip().rstrip(";")
            if not line:
                continue
            am = re.match(r"^(\w+(?:\s*\*)?)\s+(\w+)(?:\[(0x[0-9a-fA-F]+|\d+)\])?$", line)
            if not am:
                am = re.match(r"^([\w\s]+?\*)\s*(\w+)(?:\[(0x[0-9a-fA-F]+|\d+)\])?$", line)
            if not am:
                continue
            ty, fn, arr = am.group(1).strip(), am.group(2), am.group(3)
            sz = 4 if "*" in ty else TYPE_SIZES.get(ty, 4)
            cnt = int(arr, 0) if arr else 1
            if arr is None and sz in (1, 2):
                narrow[(st, fn)] = (ty, sz, off)
            off += sz * cnt
    return narrow


def stock_offset_widths(va: int):
    insns = stock_insns(va)
    st_widths = {}
    ld_widths = {}
    for i, (a, t, s) in enumerate(insns):
        lm = re.match(r"^ldi:\d+\s+#(0x[0-9a-f]+|\d+),r13$", t)
        if not lm:
            continue
        o = int(lm.group(1), 0)
        for j in range(i + 1, min(len(insns), i + 8)):
            jt = insns[j][1]
            if re.match(r"^ldi:\d+\s+.*,r13$", jt):
                break
            sm = re.match(r"^(st[bh]?)\s+r\d+,@\(r13,r\d+\)$", jt)
            if sm:
                st_widths.setdefault(o, set()).add(sm.group(1))
            dm = re.match(r"^(ld(?:u[bh])?)\s+@\(r13,r\d+\),r\d+$", jt)
            if dm:
                ld_widths.setdefault(o, set()).add(dm.group(1))
    return st_widths, ld_widths


def check_text(txt: str, rel: str, narrow_fields: dict):
    if "->" not in txt:
        return []
    code = re.sub(r"/\*.*?\*/", " ", txt, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    var_st = {}
    for vm in re.finditer(r"\b(cls_[0-9a-f]+)\s*\*\s*([A-Za-z_]\w*)\b", code):
        var_st[vm.group(2)] = vm.group(1)
    var_ty = {}
    for vm in re.finditer(
        r"\b(int|uint32_t|uint|int32_t|uintptr_t|void\s*\*|cls_\w+\s*\*|short|ushort|uint16_t|int16_t|uint8_t|int8_t|char|bool)\s*(\*?)\s*([A-Za-z_]\w*)\b",
        code,
    ):
        var_ty[vm.group(3)] = vm.group(1) + vm.group(2)

    st_sites = []
    for m in re.finditer(
        r"(?<!&)(?:\(\(\s*(cls_[0-9a-f]+)\s*\*\s*\)[^;{}]+\)|\b([A-Za-z_]\w*))\s*->\s*(\w+)\s*=\s*([^;]+);",
        code,
    ):
        pre = code[max(0, m.start() - 20) : m.start()]
        if re.search(r"&\s*\(?\s*$", pre):
            continue
        st = m.group(1) or var_st.get(m.group(2))
        fn = m.group(3)
        rhs = m.group(4).strip()
        if not st or (st, fn) not in narrow_fields:
            continue
        ty, sz, off = narrow_fields[(st, fn)]
        cm = re.match(r"^(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*$", rhs)
        if cm:
            iv = int(cm.group(1), 0)
            if (sz == 1 and -128 <= iv <= 255) or (sz == 2 and -32768 <= iv <= 65535):
                continue
        if re.match(r"^\((?:uint8_t|int8_t|char|uint16_t|int16_t|short|ushort)\)", rhs):
            continue
        is_32 = False
        if re.match(r"^[A-Za-z_]\w*$", rhs):
            rt = var_ty.get(rhs, "")
            if rt in ("int", "uint32_t", "uint", "int32_t", "uintptr_t") or "*" in rt:
                is_32 = True
        elif "(" in rhs or "&" in rhs or "0x" in rhs:
            is_32 = True
        if is_32:
            st_sites.append((st, fn, ty, sz, off, rhs))

    ld_sites = set()
    for m in re.finditer(
        r"(?:\(\(\s*(cls_[0-9a-f]+)\s*\*\s*\)[^;{}()]+\)|\b([A-Za-z_]\w*))\s*->\s*(\w+)\b",
        code,
    ):
        pre = code[max(0, m.start() - 10) : m.start()]
        if re.search(r"&\s*\(?\s*$", pre):
            continue
        post = code[m.end() : m.end() + 6].lstrip()
        if post.startswith("=") and not post.startswith("=="):
            continue
        st = m.group(1) or var_st.get(m.group(2))
        fn = m.group(3)
        if not st or (st, fn) not in narrow_fields:
            continue
        ty, sz, off = narrow_fields[(st, fn)]
        if off == 0:
            continue
        ld_sites.add((st, fn, ty, sz, off))

    if not st_sites and not ld_sites:
        return []
    hm = re.search(r"@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)", txt)
    if not hm:
        return []
    va = int(hm.group(1), 16)
    st_w, ld_w = stock_offset_widths(va)
    hits = []
    for st, fn, ty, sz, off, rhs in st_sites:
        w = st_w.get(off, set())
        if "st" in w and ((sz == 2 and "sth" not in w) or (sz == 1 and "stb" not in w)):
            hits.append(("STORE", rel, hex(va), f"{st}->{fn} ({ty} @ 0x{off:x})", rhs[:60], sorted(w)))
    for st, fn, ty, sz, off in sorted(ld_sites):
        w = ld_w.get(off, set())
        if "ld" in w and ((sz == 2 and "lduh" not in w) or (sz == 1 and "ldub" not in w)):
            hits.append(("LOAD", rel, hex(va), f"{st}->{fn} ({ty} @ 0x{off:x})", "", sorted(w)))
    return hits


def check_file(path: str, rel: str, narrow_fields: dict):
    """Scan a (potentially multi-function consolidated) C file per @k10d function."""
    import k10d_headers
    hits = []
    for fn in k10d_headers.iter_c_functions(path):
        if "->" not in fn.text:
            continue
        hits.extend(check_text(fn.text, f"{rel}:{fn.c_name}", narrow_fields))
    return hits


KNOWN_BAD_EC0_NEW = """/* @k10d cls_105b3ec0_new @ 0x1048e9d6 */
cls_105b3cdc * cls_105b3ec0_new(cls_105b3ec0 *param_1)
{
  int iVar3 = cls_105b3ea0_new_2(0, &((cls_105b3cdc *)param_1)->field_0x4, 0, 0, 0x103, 1, 0);
  ((cls_105b3cdc *)param_1)->field16_0x28 = iVar3;
  iVar3 = cls_105b3d9c_new_2(0, &((cls_105b3cdc *)param_1)->field_0x4, 0, 0, 8, 0x18, 2, 1, 0);
  ((cls_105b3cdc *)param_1)->field17_0x2c = iVar3;
  return (cls_105b3cdc *)param_1;
}
"""

KNOWN_GOOD_EC0_NEW = """/* @k10d cls_105b3ec0_new @ 0x1048e9d6 */
cls_105b3cdc * cls_105b3ec0_new(cls_105b3ec0 *param_1)
{
  int iVar3 = cls_105b3ea0_new_2(0, &((cls_105b3cdc *)param_1)->field_0x4, 0, 0, 0x103, 1, 0);
  param_1->field_0x28 = (uint32_t)iVar3;
  iVar3 = cls_105b3d9c_new_2(0, &((cls_105b3cdc *)param_1)->field_0x4, 0, 0, 8, 0x18, 2, 1, 0);
  param_1->field_0x2c = (uint32_t)iVar3;
  return (cls_105b3cdc *)param_1;
}
"""


def run_self_test(narrow_fields: dict):
    import tempfile
    bad_hits = check_text(KNOWN_BAD_EC0_NEW, "fixture/cls_105b3ec0_new_bad.c", narrow_fields)
    good_hits = check_text(KNOWN_GOOD_EC0_NEW, "fixture/cls_105b3ec0_new_good.c", narrow_fields)
    if len(bad_hits) != 2:
        print(f"SELF-TEST FAIL: expected 2 hits on pre-fix cls_105b3ec0_new, got {len(bad_hits)}: {bad_hits}")
        return 1
    if len(good_hits) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits on fixed cls_105b3ec0_new, got {len(good_hits)}: {good_hits}")
        return 1

    # Consolidated multi-function file test (line 0 is #include, violation lives in func #2).
    # Pre-fix line-0 splitlines()[0] silently returned 0 hits on this fixture!
    preamble = '#include "frv_intrinsics.h"\n#include "funcs.h"\n\n/* @k10d dummy_first @ 0x10400000 */\nvoid dummy_first(void) { return; }\n\n'
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf_bad, \
         tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf_good:
        tf_bad.write(preamble + KNOWN_BAD_EC0_NEW)
        tf_good.write(preamble + KNOWN_GOOD_EC0_NEW)
        bad_p, good_p = tf_bad.name, tf_good.name
    try:
        mb = check_file(bad_p, "fixture/consolidated_bad.c", narrow_fields)
        mg = check_file(good_p, "fixture/consolidated_good.c", narrow_fields)
    finally:
        os.unlink(bad_p)
        os.unlink(good_p)
    if len(mb) != 2:
        print(f"SELF-TEST FAIL (consolidated multi-func BAD): expected 2 hits, got {len(mb)}: {mb}")
        return 1
    if len(mg) != 0:
        print(f"SELF-TEST FAIL (consolidated multi-func GOOD): expected 0 hits, got {len(mg)}: {mg}")
        return 1

    print(
        "check_narrow_struct_width --self-test: PASS (4/4: "
        "single-func BAD/GOOD + consolidated multi-func #include-line-0 BAD/GOOD)"
    )
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=REPO_ROOT)
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.stock and os.path.exists(args.stock):
        frdis.FW = open(args.stock, "rb").read()

    narrow_fields = load_narrow_fields(os.path.join(args.repo, "cpu/include/structs.h"))
    if args.self_test:
        sys.exit(run_self_test(narrow_fields))

    violations = []
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(os.path.join(args.repo, "cpu", "src"))
    for p in files:
        txt = open(p, errors="ignore").read()
        if "->" not in txt:
            continue
        rel = os.path.relpath(p, args.repo)
        violations.extend(check_file(p, rel, narrow_fields))

    print(
        f"check_narrow_struct_width: scanned {len(files)} file(s) against "
        f"{len(narrow_fields)} narrow struct field(s), {len(violations)} violation(s)"
    )
    for kind, rel, hva, fld, rhs, w in violations:
        print(f"  FAIL [{kind}] {rel} ({hva}): {fld} = {rhs} (stock widths={w})")
    sys.exit(1 if violations else 0)


if __name__ == "__main__":
    main()
