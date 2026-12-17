#!/usr/bin/env python3
"""check_frm_pad_reads.py — HARD gate check for reads into uninitialized `_frm._pad_*` regions.

Caught live by Batch 16b (b16b_ura4_lens_rom_hex_editor):
  278_sr_calibration_ui/build_exposure_param_table.c (0x1051fa1e) had a `struct { ... } _frm;`
  frame struct where Ghidra dead-store-eliminated 16 `sth` prologue stores (`ldi:8 #0x90..0xa8;
  extsb; addn r14` initializing a 4x4 uint16_t highlight color matrix at FP-0x70..FP-0x50) and
  collapsed that 32-byte array into `uint8_t _pad_c[100]` (offsets 0x0c..0x70). The body then
  computed `puVar6 = ((uint8_t *)&_frm + 0xc0) + iVar3 * 2` and read `*(uint16_t *)(puVar6 + iVar15)`
  with `iVar15 = -0x58/-0x60/-0x68/-0x70` (offsets 0x68/0x60/0x58/0x50 inside `_pad_c`), reading
  uninitialized stack garbage (green highlight instead of blue in LENS ROM READ/WRITE).

Algorithm:
  For every C file in cpu/src/ containing `struct { ... } _frm;` and `&_frm`:
    1. Parse the exact byte layout of `struct { ... } _frm;` (supporting standard scalar types,
       pointer types, and 1D arrays) and collect all `_pad_*` byte intervals `[start, end)`.
    2. Scan the function body for every `&_frm + <base>` (or `&_frm - <base>`) expression:
       - Direct constant offset `((uint8_t *)&_frm + BASE) + OFF` (or `- OFF`).
       - Pointer variable assigned from `&_frm + BASE` (possibly with a variable stride like
         `+ iVar * 2`) and later dereferenced via `*(T *)(ptr + off_var)` or `*(T *)(ptr + CONST)`
         or `ptr[CONST]`, tracking negative/positive constant values assigned to `off_var` in the
         same `if`/`else` block or preceding statements.
    3. Flag any read dereference whose resolved `_frm` byte offset lands inside a `_pad_*` range
       (skipping pure LHS write-only assignments to `_pad_*`).

Usage:
  python3 scripts/check_frm_pad_reads.py
  python3 scripts/check_frm_pad_reads.py --self-test
"""
import argparse
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)

TYPE_SIZES = {
    "char": 1,
    "signed char": 1,
    "unsigned char": 1,
    "byte": 1,
    "bool": 1,
    "uint8_t": 1,
    "int8_t": 1,
    "undefined": 1,
    "undefined1": 1,
    "short": 2,
    "signed short": 2,
    "unsigned short": 2,
    "ushort": 2,
    "uint16_t": 2,
    "int16_t": 2,
    "undefined2": 2,
    "int": 4,
    "signed int": 4,
    "unsigned int": 4,
    "uint": 4,
    "long": 4,
    "unsigned long": 4,
    "ulong": 4,
    "uint32_t": 4,
    "int32_t": 4,
    "float": 4,
    "uintptr_t": 4,
    "intptr_t": 4,
    "size_t": 4,
    "undefined4": 4,
    "long long": 8,
    "unsigned long long": 8,
    "uint64_t": 8,
    "int64_t": 8,
    "double": 8,
    "undefined8": 8,
}

FRM_STRUCT_RE = re.compile(r"struct\s*\{(.*?)\}\s*_frm\s*;", re.S)
FIELD_RE = re.compile(
    r"^\s*([a-zA-Z_][\w\s\*]*?)\s+([a-zA-Z_]\w*)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;$"
)
INT_LIT_RE = r"(?:-?0x[0-9a-fA-F]+|-?\d+)"
AMP_FRM_RE = re.compile(
    r"&\s*_frm\s*([+-])\s*(0x[0-9a-fA-F]+|\d+)"
)


def strip_comments(src: str) -> str:
    src = re.sub(r"/\*.*?\*/", " ", src, flags=re.S)
    src = re.sub(r"//[^\n]*", "", src)
    return src


def parse_int(s: str) -> int:
    return int(re.sub(r"\s+", "", s), 0)


def field_size(type_str: str, count_str: str | None) -> int | None:
    t = " ".join(type_str.split())
    if "*" in t:
        elem = 4
    else:
        t = re.sub(r"\b(?:volatile|const|struct)\b", "", t).strip()
        t = " ".join(t.split())
        elem = TYPE_SIZES.get(t)
        if elem is None:
            return None
    count = parse_int(count_str) if count_str else 1
    return elem * count


def parse_frm_pads(clean_src: str) -> list[tuple[str, int, int]]:
    m = FRM_STRUCT_RE.search(clean_src)
    if not m:
        return []
    body = m.group(1)
    offset = 0
    pads: list[tuple[str, int, int]] = []
    for raw_line in body.splitlines():
        line = raw_line.strip()
        if not line:
            continue
        fm = FIELD_RE.match(line)
        if not fm:
            # Handle pointer-attached name like `uint8_t *pcStack_10;`
            m2 = re.match(
                r"^\s*([a-zA-Z_][\w\s]*?\*+)\s*([a-zA-Z_]\w*)\s*(?:\[\s*(0x[0-9a-fA-F]+|\d+)\s*\])?\s*;$",
                line,
            )
            if not m2:
                continue
            t_str, name, cnt = m2.group(1), m2.group(2), m2.group(3)
        else:
            t_str, name, cnt = fm.group(1), fm.group(2), fm.group(3)
        sz = field_size(t_str, cnt)
        if sz is None:
            return []
        align = 4 if "*" in t_str else min(4, sz // (parse_int(cnt) if cnt else 1))
        if align > 1 and (offset % align) != 0:
            offset += align - (offset % align)
        start = offset
        end = offset + sz
        if name.startswith("_pad_"):
            pads.append((name, start, end))
        offset = end
    return pads


def find_pad_for_offset(pads: list[tuple[str, int, int]], off: int) -> tuple[str, int, int] | None:
    for pad in pads:
        if pad[1] <= off < pad[2]:
            return pad
    return None


def scan_source(src: str, relpath: str) -> list[str]:
    clean = strip_comments(src)
    if "&_frm" not in clean and "& _frm" not in clean:
        return []
    pads = parse_frm_pads(clean)
    if not pads:
        return []

    findings: list[str] = []
    seen: set[tuple[int, str]] = set()
    lines = clean.splitlines()

    # Track pointer vars derived from `&_frm + base`, along with constant integer offsets
    # assigned in the same statement block (so `if { off = -0x58; ptr = &_frm + 0xc0; }
    # else { off = 0x28; ptr = other; } *(ptr + off)` pairs `ptr` ONLY with `-0x58`,
    # never cross-pairing across branches).
    ptr_bases: dict[str, set[int]] = {}
    ptr_block_ints: dict[str, dict[str, set[int]]] = {}
    cur_block_ints: dict[str, int] = {}
    cur_block_ptrs: set[str] = set()
    all_int_consts: dict[str, set[int]] = {}

    for lineno, line in enumerate(lines, 1):
        stripped = line.strip()
        if not stripped:
            continue

        if "{" in stripped:
            cur_block_ints = {}
            cur_block_ptrs = set()

        # 1. Track scalar integer constant assignments: `var = -0x58;`
        m_int = re.match(
            rf"^([a-zA-Z_]\w*)\s*=\s*({INT_LIT_RE})\s*;$", stripped
        )
        if m_int:
            vname, vval = m_int.group(1), parse_int(m_int.group(2))
            cur_block_ints[vname] = vval
            all_int_consts.setdefault(vname, set()).add(vval)
            for pv in cur_block_ptrs:
                ptr_block_ints.setdefault(pv, {}).setdefault(vname, set()).add(vval)

        # 2. Check for `&_frm +/- BASE` on this line
        frm_matches = list(AMP_FRM_RE.finditer(stripped))
        if frm_matches:
            # Determine if this line assigns a pointer variable from `&_frm +/- BASE`
            m_ptr_assign = re.match(r"^([a-zA-Z_]\w*)\s*=\s*(.+);$", stripped)
            if m_ptr_assign and not stripped.startswith("*"):
                lhs_var = m_ptr_assign.group(1)
                rhs = m_ptr_assign.group(2)
                for fm in frm_matches:
                    base = parse_int(fm.group(2)) * (1 if fm.group(1) == "+" else -1)
                    # Check if rhs ALSO adds/subtracts a second constant offset directly
                    # e.g. `((uint8_t *)&_frm + 0xc0) + -0x58`
                    after = rhs[fm.end() - (len(stripped) - len(rhs)):]
                    extra_offs = [
                        parse_int(x)
                        for x in re.findall(r"(?<![\w])([+-]\s*(?:0x[0-9a-fA-F]+|\d+))", after)
                    ]
                    eff = base
                    for eo in extra_offs:
                        eff += eo
                    ptr_bases.setdefault(lhs_var, set()).add(eff)
                    cur_block_ptrs.add(lhs_var)
                    for iv, val in cur_block_ints.items():
                        ptr_block_ints.setdefault(lhs_var, {}).setdefault(iv, set()).add(val)
                    # Also if rhs is a direct dereference on this line (e.g. `uVar = *(T *)(&_frm + 0x50);`)
                    if re.search(r"\*\s*\([^)]*\*\s*\)\s*\(", rhs):
                        pad = find_pad_for_offset(pads, eff)
                        if pad is not None:
                            key = (eff, pad[0])
                            if key not in seen:
                                seen.add(key)
                                findings.append(
                                    f"{relpath}:{lineno}: read at _frm+0x{eff:x} lands inside "
                                    f"uninitialized {pad[0]} [0x{pad[1]:x}..0x{pad[2]:x})"
                                )
            else:
                # Non-variable-assignment line with `&_frm +/- BASE` (e.g. direct deref or `if (...) { u = *(T *)(...&_frm...); }`)
                # Check each `*(T *)(...)` dereference on RHS (skip LHS write targets `*(T *)(...&_frm...) = ...`).
                for dm in re.finditer(r"\*\s*\([^)]*\*\s*\)\s*\(", stripped):
                    # Determine if this dereference is on the LHS of an assignment `=`
                    start_pos = dm.start()
                    # Walk balanced parens of the address expression
                    depth = 1
                    idx = dm.end()
                    while idx < len(stripped) and depth > 0:
                        if stripped[idx] == "(":
                            depth += 1
                        elif stripped[idx] == ")":
                            depth -= 1
                        idx += 1
                    addr_expr = stripped[dm.end():idx - 1]
                    if "_frm" not in addr_expr:
                        continue
                    after_deref = stripped[idx:].lstrip()
                    if after_deref.startswith("=") and not after_deref.startswith("=="):
                        # Write target, not a read
                        continue
                    fm = AMP_FRM_RE.search(addr_expr)
                    if not fm:
                        continue
                    base = parse_int(fm.group(2)) * (1 if fm.group(1) == "+" else -1)
                    tail = addr_expr[fm.end():]
                    # Strip harmless `+ 0x0` / `) + 0x0)` cast wrappers
                    tail_clean = re.sub(r"\)\s*\+\s*0x0\b|\)\s*\+\s*0\b", ")", tail)
                    # Remove any `* stride` indexed terms like `+ iVar1 * 4` (base of array is index 0)
                    tail_no_scale = re.sub(r"[+-]\s*(?:\([^)]*\)\s*)?[a-zA-Z_]\w*\s*\*\s*(?:0x[0-9a-fA-F]+|\d+)", "", tail_clean)
                    # Check remaining additive terms in tail_no_scale:
                    # - constant integers (`+ -0x10`, `- 8`)
                    # - constant-tracked scalar vars (`+ (int)cVar4`, `+ cVar4`)
                    # - untracked dynamic vars (`+ iVar1`): if present, offset is runtime-dynamic (e.g. loop index), skip
                    var_terms = re.findall(r"([+-])\s*(?:\([^)]*\)\s*)?([a-zA-Z_]\w*)\b", tail_no_scale)
                    const_terms = re.findall(r"(?<![\w])([+-]\s*(?:0x[0-9a-fA-F]+|\d+))", tail_no_scale)
                    eff_set = {base + sum(parse_int(c) for c in const_terms)}
                    dynamic_unknown = False
                    for vop, vname in var_terms:
                        if vname in all_int_consts:
                            new_set: set[int] = set()
                            for cur in eff_set:
                                for val in all_int_consts[vname]:
                                    new_set.add(cur + (-val if vop == "-" else val))
                            eff_set = new_set
                        else:
                            dynamic_unknown = True
                            break
                    if dynamic_unknown:
                        continue
                    for eff in sorted(eff_set):
                        pad = find_pad_for_offset(pads, eff)
                        if pad is not None:
                            key = (eff, pad[0])
                            if key not in seen:
                                seen.add(key)
                                findings.append(
                                    f"{relpath}:{lineno}: direct read at _frm+0x{eff:x} lands inside "
                                    f"uninitialized {pad[0]} [0x{pad[1]:x}..0x{pad[2]:x})"
                                )

        # 3. Check dereferences of tracked `ptr_bases` variables on RHS (reads):
        #    e.g. `uVar1 = *(uint16_t *)(puVar6 + iVar15);`
        #         `uVar1 = *(uint16_t *)(puVar6 + -0x58);`
        #         `uVar1 = *(uint16_t *)(puVar6 - 0x58);`
        if ptr_bases:
            # Extract RHS if assignment, else whole expression
            if "=" in stripped and not re.match(r"^(?:if|while|for|return)\b", stripped):
                parts = stripped.split("=", 1)
                if parts[0] and parts[0][-1] not in "!<>=" and not parts[1].startswith("="):
                    expr = parts[1]
                else:
                    expr = stripped
            else:
                expr = stripped

            # Pattern A: `*(T *)(ptr + var)` or `*(T *)(ptr + const)` or `*(T *)(ptr - const)`
            for dm in re.finditer(
                r"\*\s*\([^)]*\*\s*\)\s*\(\s*([a-zA-Z_]\w*)\s*([+-])\s*([a-zA-Z_]\w*|-?0x[0-9a-fA-F]+|-?\d+)\s*\)",
                expr,
            ):
                pvar, op, rhs_tok = dm.group(1), dm.group(2), dm.group(3)
                if pvar not in ptr_bases:
                    continue
                if re.match(rf"^{INT_LIT_RE}$", rhs_tok):
                    deltas = {parse_int(rhs_tok)}
                elif rhs_tok in ptr_block_ints.get(pvar, {}):
                    deltas = ptr_block_ints[pvar][rhs_tok]
                elif rhs_tok in all_int_consts:
                    deltas = all_int_consts[rhs_tok]
                else:
                    continue
                for base in sorted(ptr_bases[pvar]):
                    for raw_delta in sorted(deltas):
                        delta = -raw_delta if op == "-" else raw_delta
                        eff = base + delta
                        pad = find_pad_for_offset(pads, eff)
                        if pad is not None:
                            key = (eff, pad[0])
                            if key not in seen:
                                seen.add(key)
                                findings.append(
                                    f"{relpath}:{lineno}: read via *({pvar} {op} {rhs_tok}) "
                                    f"at _frm+0x{eff:x} lands inside uninitialized {pad[0]} "
                                    f"[0x{pad[1]:x}..0x{pad[2]:x})"
                                )

            # Pattern B: direct deref `*(T *)ptr`
            for dm in re.finditer(
                r"\*\s*\([^)]*\*\s*\)\s*([a-zA-Z_]\w*)\b",
                expr,
            ):
                pvar = dm.group(1)
                if pvar not in ptr_bases:
                    continue
                for base in sorted(ptr_bases[pvar]):
                    pad = find_pad_for_offset(pads, base)
                    if pad is not None:
                        key = (base, pad[0])
                        if key not in seen:
                            seen.add(key)
                            findings.append(
                                f"{relpath}:{lineno}: read via *{pvar} at _frm+0x{base:x} "
                                f"lands inside uninitialized {pad[0]} [0x{pad[1]:x}..0x{pad[2]:x})"
                            )

        if "}" in stripped:
            cur_block_ints = {}
            cur_block_ptrs = set()

    return findings


KNOWN_BAD_BUILD_EXPOSURE = """/* @k10d build_exposure_param_table @ 0x1051fa1e */
int * build_exposure_param_table(int *param_1)
{
  struct {
    uint8_t auStack_c8[12];
    uint8_t _pad_c[100];
    uint8_t auStack_58[80];
    uint8_t _pad_c0[8];
  } _frm;
  uint16_t uVar1;
  uint8_t *puVar6;
  int iVar3 = 0;
  int iVar15;
  if (param_1[0] == 2) {
    iVar15 = -0x58;
    puVar6 = ((uint8_t *)((uint32_t *)((uint8_t *)&_frm + 0xc0)) + 0x0) + iVar3 * 2;
  } else {
    iVar15 = 0x28;
    puVar6 = (uint8_t *)0x105b2dc8;
  }
  uVar1 = *(uint16_t *)(puVar6 + iVar15);
  return param_1;
}
"""

KNOWN_GOOD_BUILD_EXPOSURE = KNOWN_BAD_BUILD_EXPOSURE.replace(
    "uint8_t _pad_c[100];",
    "uint8_t _pad_c[68];\n    uint16_t auStack_78[16];",
)

KNOWN_BAD_DIRECT = """/* @k10d synthetic_direct @ 0x10000000 */
uint16_t synthetic_direct(void)
{
  struct {
    uint8_t a[16];
    uint8_t _pad_10[32];
    uint8_t b[16];
  } _frm;
  return *(uint16_t *)((uint8_t *)&_frm + 0x18);
}
"""

KNOWN_GOOD_WRITE_ONLY = """/* @k10d synthetic_write_only @ 0x10000000 */
void synthetic_write_only(void)
{
  struct {
    uint8_t a[16];
    uint8_t _pad_10[32];
    uint8_t b[16];
  } _frm;
  *(uint32_t *)((uint8_t *)&_frm + 0x18) = 0x12345678;
}
"""


def run_self_test() -> int:
    b1 = scan_source(KNOWN_BAD_BUILD_EXPOSURE, "bad_build_exposure.c")
    g1 = scan_source(KNOWN_GOOD_BUILD_EXPOSURE, "good_build_exposure.c")
    b2 = scan_source(KNOWN_BAD_DIRECT, "bad_direct.c")
    g2 = scan_source(KNOWN_GOOD_WRITE_ONLY, "good_write_only.c")
    ok = True
    if not b1:
        print("SELF-TEST FAIL: missed unfixed build_exposure_param_table _pad_c read")
        ok = False
    if g1:
        print(f"SELF-TEST FAIL: false positive on fixed build_exposure_param_table: {g1}")
        ok = False
    if not b2:
        print("SELF-TEST FAIL: missed direct &_frm + 0x18 _pad_10 read")
        ok = False
    if g2:
        print(f"SELF-TEST FAIL: false positive on write-only _pad_10 store: {g2}")
        ok = False
    if ok:
        print("SELF-TEST PASS: 4/4 cases matched expected results")
        return 0
    return 1


def main() -> int:
    ap = argparse.ArgumentParser(description="Check for reads into uninitialized _frm._pad_* fields.")
    ap.add_argument("--self-test", action="store_true", help="Run built-in unit tests and exit.")
    ap.add_argument("--src", default=os.path.join(REPO_ROOT, "cpu", "src"), help="Source directory to scan.")
    args = ap.parse_args()

    if args.self_test:
        return run_self_test()

    total_files = 0
    frm_files = 0
    all_findings: list[str] = []

    for root, _dirs, files in os.walk(args.src):
        for fn in sorted(files):
            if not fn.endswith(".c"):
                continue
            path = os.path.join(root, fn)
            total_files += 1
            with open(path, "r", encoding="utf-8", errors="replace") as f:
                src = f.read()
            if "_frm" not in src:
                continue
            frm_files += 1
            rel = os.path.relpath(path, REPO_ROOT)
            all_findings.extend(scan_source(src, rel))

    print(
        f"check_frm_pad_reads: scanned {total_files} C files ({frm_files} with _frm), "
        f"{len(all_findings)} violation(s)"
    )
    for line in all_findings:
        print(f"  FAIL: {line}")
    return 1 if all_findings else 0


if __name__ == "__main__":
    sys.exit(main())
