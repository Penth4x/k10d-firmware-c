#!/usr/bin/env python3
"""check_vcall_stack_args.py — HARD gate check for dropped 5th+ stack args on indirect/vtable calls.

Ghidra drops outgoing stack arguments (arg 5+, written via `st/sth/stb rX, @r15` or
`@(r13, r15)` in stock FR60 Softune code) on indirect / vtable calls
`(((vtbl_entry*)...)[slot].fn)(a1, a2, a3, a4)` and `(*pcVar)(a1, a2, a3, a4)`.

Caught live by runtime scenario `b11b_extended_bracket_wb_real_3shot`:
  - `273_ae_register_writer/initialize_event_node.c` (@ 0x10515d1a) dropped the 5th stack arg `0`
    (`stb r0, @(3, r15)`) on vtable slot 32 (`build_event_record_and_dispatch`), causing it to read
    non-zero uninitialized stack garbage for `param_5` and write 16 KB `.SCN` screennail files
    instead of 465 KB `.JPG` photographs for all 3 Extended Bracket shots!
  - Tree-wide sweep also caught its twin `initialize_event_node_and_dispatch` (@ 0x10515d80) and
    all 4 vtable calls in `098_settings_manager/dispatch_four_virtual_queries.c` (@ 0x10421488),
    which dropped both 5th (`&_cfg_10.uStack_a`) and 6th (`1`/`0`) stack arguments.

Usage:
  python3 scripts/check_vcall_stack_args.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_vcall_stack_args.py --self-test
"""
import argparse
import os
import re
import subprocess
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
DEFAULT_OBJDUMP = os.environ.get(
    "OBJDUMP",
    os.path.join(os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"), "bin", "fr30-elf-objdump"),
)
ROM_BASE = 0x10000000

VA_RE = re.compile(r"@\s*0x(10[0-9a-fA-F]{6})")
ST_R15_RE = re.compile(r"\bst[bh]?\s+r\d+,@(\([^)]*,r15\)|r15\b)")
CTRL_RE = re.compile(r"\t(call|bra|beq|bne|blt|bge|ble|bgt|bc|bnc|bnv|bv|bhi|bls|jmp|ret)\b")
ICALL_PATS = [
    re.compile(r"\.fn\)\s*\("),
    re.compile(r"\(\*pcVar\d*\)\s*\("),
    re.compile(r"\bpcVar\d*\s*\("),
]

KNOWN_BAD_INIT_NODE = """/* @k10d initialize_event_node @ 0x10515d1a */
void initialize_event_node(int param_1, void *param_2) {
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2, 1, 0, 0);
}
"""

KNOWN_GOOD_INIT_NODE = """/* @k10d initialize_event_node @ 0x10515d1a */
void initialize_event_node(int param_1, void *param_2) {
  (((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_2 + 0x8d4)))[32].adj + (int)param_2, 1, 0, 0, 0);
}
"""

KNOWN_BAD_FOUR_QUERIES = """/* @k10d dispatch_four_virtual_queries @ 0x10421488 */
void dispatch_four_virtual_queries(int param_1) {
  (((vtbl_entry*)(iVar2))[28].fn)(a, b, c, d);
  (*pcVar4)(a, b, c, d);
  (*pcVar4)(a, b, c, d);
  (*pcVar4)(a, b, c, d);
}
"""

KNOWN_GOOD_FOUR_QUERIES = """/* @k10d dispatch_four_virtual_queries @ 0x10421488 */
void dispatch_four_virtual_queries(int param_1) {
  (((vtbl_entry*)(iVar2))[28].fn)(a, b, c, d, e, 1);
  (*pcVar4)(a, b, c, d, e, 0);
  (*pcVar4)(a, b, c, d, e, 1);
  (*pcVar4)(a, b, c, d, e, 0);
}
"""


def strip_comments(txt):
    txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    txt = re.sub(r"//[^\n]*", "", txt)
    return txt


def extract_icall_arg_counts(txt):
    clean = strip_comments(txt)
    counts = []
    for pat in ICALL_PATS:
        for m in pat.finditer(clean):
            j = m.end() - 1
            depth = 1
            k = j + 1
            commas = 0
            has_tok = False
            while k < len(clean) and depth > 0:
                c = clean[k]
                if c == "(":
                    depth += 1
                elif c == ")":
                    depth -= 1
                elif c == "," and depth == 1:
                    commas += 1
                elif not c.isspace():
                    has_tok = True
                k += 1
            counts.append((commas + 1) if has_tok else 0)
    return counts


def has_r15_store_bytes(rom_bytes, va, end):
    off = va - ROM_BASE
    chunk = rom_bytes[off : end - ROM_BASE]
    for i in range(0, len(chunk) - 1, 2):
        b0, b1 = chunk[i], chunk[i + 1]
        if b0 in (0x10, 0x11, 0x12, 0x14, 0x15, 0x16) and (b1 & 0xF0) == 0xF0:
            return True
    return False


def stock_icall_info(stock_path, objdump, va, end):
    """Return (icalls_with_stack, n_four_arg_icalls_without_stack) for indirect calls."""
    out = subprocess.check_output(
        [
            objdump, "-D", "-b", "binary", "-m", "fr30", "-EB",
            f"--adjust-vma=0x{ROM_BASE:x}",
            f"--start-address=0x{va:08x}", f"--stop-address=0x{end:08x}",
            stock_path,
        ],
        stderr=subprocess.DEVNULL,
    ).decode().splitlines()[6:]

    with_stack = []
    four_arg_no_stack = 0
    for idx_l, line in enumerate(out):
        if "\tcall" not in line or "@r" not in line:
            continue
        mreg = re.search(r"@(r\d+)", line)
        if not mreg:
            continue
        reg = mreg.group(1)
        sts = []
        is_direct = False
        has_r7 = False
        if "call:d" in line and idx_l + 1 < len(out):
            ds = out[idx_l + 1]
            if ST_R15_RE.search(ds) and "@-r15" not in ds:
                sts.append(ds.strip())
            if re.search(r",r7\b", ds):
                has_r7 = True
        for j in range(idx_l - 1, max(-1, idx_l - 25), -1):
            pl = out[j]
            if re.search(rf"ldi:32\s+0x10[0-9a-f]+,{reg}\b", pl):
                is_direct = True
                break
            if CTRL_RE.search(pl):
                break
            if ST_R15_RE.search(pl) and "@-r15" not in pl:
                sts.append(pl.strip())
            if re.search(r",r7\b", pl):
                has_r7 = True
        if not is_direct:
            if sts:
                with_stack.append((line.strip(), list(reversed(sts))))
            elif has_r7:
                four_arg_no_stack += 1
    return with_stack, four_arg_no_stack


def check_text(stock_path, rom_bytes, objdump, va, end, rel, txt):
    if "vtbl_entry" not in txt and "(*pcVar" not in txt and "vfn_" not in txt:
        return []
    if not has_r15_store_bytes(rom_bytes, va, end):
        return []
    cs = extract_icall_arg_counts(txt)
    if not cs:
        return []
    icalls, four_no_stack = stock_icall_info(stock_path, objdump, va, end)
    if not icalls:
        return []
    max_req = max(4 + len(sts) for _, sts in icalls)
    if max(cs) < max_req:
        return [(va, rel, max_req, cs, icalls)]
    # When every indirect call in the function pushes stack args (e.g. dispatch_four_virtual_queries),
    # every C indirect call must pass at least min_req args.
    min_req = min(4 + len(sts) for _, sts in icalls)
    if len(icalls) == len(cs) and min(cs) < min_req:
        return [(va, rel, min_req, cs, icalls)]
    return []


def run_self_test(stock_path, objdump):
    rom_bytes = open(stock_path, "rb").read()
    assert check_text(stock_path, rom_bytes, objdump, 0x10515D1A, 0x10515D80, "bad_init", KNOWN_BAD_INIT_NODE), \
        "self-test failed: missed KNOWN_BAD_INIT_NODE"
    assert not check_text(stock_path, rom_bytes, objdump, 0x10515D1A, 0x10515D80, "good_init", KNOWN_GOOD_INIT_NODE), \
        "self-test failed: false positive on KNOWN_GOOD_INIT_NODE"
    assert check_text(stock_path, rom_bytes, objdump, 0x10421488, 0x104218A0, "bad_four", KNOWN_BAD_FOUR_QUERIES), \
        "self-test failed: missed KNOWN_BAD_FOUR_QUERIES"
    assert not check_text(stock_path, rom_bytes, objdump, 0x10421488, 0x104218A0, "good_four", KNOWN_GOOD_FOUR_QUERIES), \
        "self-test failed: false positive on KNOWN_GOOD_FOUR_QUERIES"
    print("check_vcall_stack_args.py --self-test: PASS (4/4)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--objdump", default=DEFAULT_OBJDUMP)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if not os.path.exists(args.stock):
        print(f"SKIP: stock ROM not found at {args.stock}", file=sys.stderr)
        return 0
    if not os.path.exists(args.objdump):
        print(f"ERROR: objdump not found at {args.objdump}", file=sys.stderr)
        return 2

    if args.self_test:
        run_self_test(args.stock, args.objdump)
        return 0

    src_root = os.path.join(REPO_ROOT, "cpu", "src")
    rom_bytes = open(args.stock, "rb").read()

    all_vas = []
    candidates = []
    for root, _, files in os.walk(src_root):
        for fn in files:
            if not fn.endswith(".c"):
                continue
            p = os.path.join(root, fn)
            txt = open(p, errors="ignore").read()
            m = VA_RE.search(txt.splitlines()[0] if txt else "")
            if not m:
                continue
            va = int(m.group(1), 16)
            all_vas.append(va)
            if "vtbl_entry" in txt or "(*pcVar" in txt or "vfn_" in txt:
                candidates.append((va, os.path.relpath(p, src_root), txt))

    all_vas = sorted(set(all_vas))
    next_va = {all_vas[i]: all_vas[i + 1] for i in range(len(all_vas) - 1)}

    findings = []
    for va, rel, txt in sorted(candidates):
        end = min(next_va.get(va, va + 0x400), va + 0x2000)
        findings.extend(check_text(args.stock, rom_bytes, args.objdump, va, end, rel, txt))

    if findings:
        print(f"FAIL: {len(findings)} indirect/vtable call(s) missing 5th+ stack argument(s):")
        for va, rel, req, cs, icalls in findings:
            print(f"  0x{va:08x} {rel}: needs >= {req} args, C has {cs}")
            for cl, sts in icalls:
                for s in sts:
                    print(f"      stack_arg: {s}")
                print(f"      call     : {cl}")
        return 1

    print(f"PASS: 0 indirect/vtable calls missing 5th+ stack arguments (scanned {len(candidates)} files)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
