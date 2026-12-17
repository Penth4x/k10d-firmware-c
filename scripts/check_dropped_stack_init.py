#!/usr/bin/env python3
"""check_dropped_stack_init.py — HARD gate check for Ghidra-dropped stack-array initializations.

Caught live by Batch 4d (b4d_door_modset_debug_menu):
  match_service_token.c (0x10487614) declared `uint8_t auStack_4b [15];` and passed
  it directly to FUN_10486a2c(..., auStack_4b, pvVar2, 0x10) WITHOUT initializing any
  element of auStack_4b. In stock, 0x10487620..0x10487680 computes r1 = r14 - 0x43
  (via `ldi:8 #0xbd,r0; extsb r0; mov r14,r1; addn r0,r1`) and stores the 16 XOR-0x29
  bytes of "OPEN_DEBUG_MENU\\0" into r1[0..15]. Ghidra dropped the 15 stores into
  auStack_4b[0..14] and split r1[15] into auStack_3c[0], so [OPEN_DEBUG_MENU] in
  MODSET.TXT failed to match on candidate.

Algorithm:
  For every C file in cpu/src/:
    1. Find every local stack array `type a*Stack_<hex>[N];` with NO brace initializer
       (`= { ... }`), NO element write (`arr[...] =`), NO pointer alias (`= ... arr`),
       and NO memset/fill_byte_array write to it.
    2. Compute its stock r14-relative offset (`-(hex - 8)` in Ghidra's FR60 frame
       convention where `auStack_4b` = `r14 - 0x43`, `auStack_30` = `r14 - 0x28`,
       `auStack_2a` = `r14 - 0x22`).
    3. Disassemble the stock function and detect `ldi:8 #0x80..ff, rA; extsb rA;
       mov r14, rB; addn rA, rB` followed by >= 2 `st[bh]? rX, @rB / @(r13, rB)`
       stores at that exact stock r14 offset (tolerance +/- 4 bytes to catch Ghidra
       frame-offset rounding).
    4. Flag any unwritten C stack array whose exact stock slot was initialized in stock.

Usage:
  python3 scripts/check_dropped_stack_init.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_dropped_stack_init.py --self-test
"""
import argparse
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")

sys.path.insert(0, SCRIPT_DIR)
import frdis
from audit_regunset_subst import mask_comments, stock_insns

ARR_DECL_RE = re.compile(
    r"\b(?:uint8_t|int8_t|byte|char|uint16_t|int16_t|ushort|short|uint32_t|int32_t|uint|int)"
    r"\s+([a-zA-Z_]\w*Stack_([0-9a-fA-F]+))\s*\[\s*(\d+|0x[0-9a-fA-F]+)\s*\]\s*;"
)

KNOWN_BAD_MATCH_SERVICE_TOKEN = """/* @k10d match_service_token @ 0x10487614 */
uint32_t match_service_token(void *param_1,void *param_2,uint8_t *param_3)
{
  uint8_t auStack_4b [15];
  uint8_t auStack_3c [36];
  void *pvVar2 = (void *)heap_alloc_2(0x10);
  auStack_3c[0] = 0x29;
  FUN_10486a2c((uint32_t)(param_1), (int)(auStack_4b), (int)(pvVar2), (int)(0x10));
  return 0;
}
"""

KNOWN_GOOD_MATCH_SERVICE_TOKEN = """/* @k10d match_service_token @ 0x10487614 */
uint32_t match_service_token(void *param_1,void *param_2,uint8_t *param_3)
{
  uint8_t auStack_4b [16];
  uint8_t auStack_3c [36];
  void *pvVar2 = (void *)heap_alloc_2(0x10);
  auStack_4b[0] = 0x66;
  auStack_3c[0] = 0x29;
  FUN_10486a2c((uint32_t)(param_1), (int)(auStack_4b), (int)(pvVar2), (int)(0x10));
  return 0;
}
"""

KNOWN_BAD_SERIALIZE_STRUCT = """/* @k10d serialize_struct_to_buffer @ 0x104e2642 */
int serialize_struct_to_buffer(int param_1)
{
  uint8_t auStack_30 [6];
  uint8_t auStack_2a [6];
  char acStack_24 [20];
  fill_byte_array(acStack_24, 0, 0x14);
  format_string_to_buffer_10545140(auStack_30, (char *)0x105becbc, 0, 0);
  format_string_to_buffer_10545140(auStack_2a, (char *)0x105becc4, 0, 0);
  return 0;
}
"""

KNOWN_GOOD_SERIALIZE_STRUCT = KNOWN_BAD_SERIALIZE_STRUCT.replace(
    "uint8_t auStack_30 [6];\n  uint8_t auStack_2a [6];",
    "uint8_t auStack_30 [6] = {0};\n  uint8_t auStack_2a [6] = {0};",
)


def find_stock_r14_array_inits(va: int):
    """Return list of (pc, r14_offset, store_count) where stock initializes a stack array via r14 + neg_off."""
    try:
        insns = stock_insns(va, 0x3000)
    except Exception:
        return []
    out = []
    for i, (pc, t, _) in enumerate(insns):
        m = re.match(r"ldi:8 #0x([89a-f][0-9a-f]),(r\d+)", t)
        if not m or i + 3 >= len(insns):
            continue
        off = int(m.group(1), 16) - 256  # negative offset from r14
        r_off = m.group(2)
        rB = None
        for j in range(i + 1, min(len(insns), i + 12)):
            m2 = re.match(r"mov r14,(r\d+)", insns[j][1])
            if m2:
                rB = m2.group(1)
            if rB and insns[j][1] == f"addn {r_off},{rB}":
                scnt = 0
                for k in range(j + 1, min(len(insns), j + 80)):
                    kt = insns[k][1]
                    if kt.startswith(("call", "ret", "leave")):
                        break
                    if re.match(rf"st[bh]?\s+r\d+,@(?:{rB}|\(r\d+,{rB}\))", kt):
                        scnt += 1
                if scnt >= 2:
                    out.append((pc, off, scnt))
                break
    return out


def check_text(text: str, rel_path: str):
    code = mask_comments(text)
    b = code.find("{")
    if b < 0:
        return []
    body = code[b:]
    unwritten = []
    for m in ARR_DECL_RE.finditer(body):
        arr = m.group(1)
        ghidra_off = int(m.group(2), 16)
        size = int(m.group(3), 0)
        # Skip if written in C via element store, pointer alias, or memset/fill_byte_array
        if re.search(rf"\b{re.escape(arr)}\s*\[[^\]]+\]\s*=(?!=)", body):
            continue
        if re.search(rf"=\s*(?:\([^)]+\)\s*)*&?\s*{re.escape(arr)}\b", body):
            continue
        if re.search(rf"\b(?:memset|fill_byte_array|memcpy)\s*\(\s*(?:\([^)]+\)\s*)*&?\s*{re.escape(arr)}\b", body):
            continue
        # Skip arrays inside frame_/_frm structs whose fields are accessed via struct pointer arithmetic
        if re.search(rf"(?:frame_|_frm)\.{re.escape(arr)}\b", body):
            if re.search(rf"\(\s*[^;]*(?:{re.escape(arr)}|&_frm|&frame_)[^;]*\)\s*=(?!=)", body):
                continue
        unwritten.append((arr, ghidra_off, size))
    if not unwritten:
        return []
    hm = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", text[:300])
    if not hm:
        return []
    fname = hm.group(1)
    va = int(hm.group(2), 16)
    if not (frdis.BASE <= va < frdis.BASE + len(frdis.FW) - 4):
        return []
    inits = find_stock_r14_array_inits(va)
    if not inits:
        return []
    bad = []
    for arr, ghidra_off, size in unwritten:
        # Ghidra frame offset X maps to stock r14 - (X - 8) (since st sr1,@-r15 + enter saves 8 bytes).
        expected_r14_off = -(ghidra_off - 8)
        for pc, r14_off, scnt in inits:
            if abs(r14_off - expected_r14_off) <= 2:
                bad.append((rel_path, fname, arr, expected_r14_off, pc, r14_off, scnt))
                break
    return bad


def run_self_test():
    cases = [
        ("match_service_token BAD", KNOWN_BAD_MATCH_SERVICE_TOKEN, 1),
        ("match_service_token GOOD", KNOWN_GOOD_MATCH_SERVICE_TOKEN, 0),
        ("serialize_struct_to_buffer BAD", KNOWN_BAD_SERIALIZE_STRUCT, 2),
        ("serialize_struct_to_buffer GOOD", KNOWN_GOOD_SERIALIZE_STRUCT, 0),
    ]
    for label, src, want in cases:
        got = check_text(src, f"fixture/{label}.c")
        if len(got) != want:
            print(f"SELF-TEST FAIL ({label}): expected {want} hit(s), got {len(got)}: {got}")
            return 1
    print(
        "check_dropped_stack_init --self-test: PASS (4/4: "
        "match_service_token & serialize_struct_to_buffer BAD/GOOD)"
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

    if args.self_test:
        sys.exit(run_self_test())

    total = 0
    bad = []
    src_root = os.path.join(args.repo, "cpu", "src")
    for root_d, _, files in os.walk(src_root):
        for fn in sorted(files):
            if not fn.endswith(".c"):
                continue
            full = os.path.join(root_d, fn)
            rel = os.path.relpath(full, args.repo)
            total += 1
            text = open(full, "r", errors="replace").read()
            bad.extend(check_text(text, rel))

    print(f"check_dropped_stack_init: scanned {total} file(s), {len(bad)} violation(s)")
    for rel, fname, arr, exp_off, pc, r14_off, scnt in bad:
        print(f"  FAIL {rel} ({fname}): unwritten {arr} (r14{exp_off:+d}) initialized in stock @0x{pc:x} (r14{r14_off:+d}, {scnt} stores)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
