#!/usr/bin/env python3
"""check_bogus_param_x.py -- HARD gate guard (task #12):
zero bogus param_xN parameters across cpu/src.

A param_xN parameter (N in 0..3) models an incoming argument register r(4+N)
that Ghidra missed. If a C function uses param_xN in its body, stock must
actually keep entry r(4+N) live (read, passed to a call/jmp, or preserved as
r4 across ret) before overwriting it. If stock kills entry r(4+N) on all paths
before any use, param_xN is provably bogus (as in dump_eeprom_calibration_data
and telemetry_dump_ae, where param_x0..3 were substituted for real call args).

Exit 0 if clean, 1 if any bogus param_xN is found.
"""
import argparse
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis

W_ONLY = {"ldi", "mov", "ld", "lduh", "ldub"}
COND = ("beq", "bne", "bc", "bnc", "bn", "bp", "bv", "bnv", "blt", "bge", "ble", "bgt", "bls", "bhi")


def reg_effect(t, reg):
    parts = t.split(None, 1)
    op = parts[0].split(":")[0]
    ops = parts[1] if len(parts) > 1 else ""
    if op == "call":
        return "call"
    if op in ("jmp", "ret", "reti"):
        return "exit"
    if not re.search(rf"\b{reg}\b", ops):
        return None
    if op in ("stm0", "stm1", "st", "sth", "stb", "cmp", "btst"):
        return "read"
    if op in ("ldm0", "ldm1"):
        return "write"
    op_list = [x.strip() for x in re.split(r",(?![^()]*\))", ops)]
    if op in W_ONLY and len(op_list) >= 2 and op_list[-1] == reg and not any(
        re.search(rf"\b{reg}\b", x) for x in op_list[:-1]
    ):
        return "write"
    return "read"


def stock_reads_entry_reg(va, hi, reg):
    ins = {}
    pc = va
    while pc <= hi:
        try:
            t, L = frdis.dis1(pc)
            ins[pc] = (t, L)
            pc += L
        except Exception:
            break
    visited = set()
    work = [va]
    while work:
        p = work.pop()
        if p in visited or p not in ins:
            continue
        visited.add(p)
        t, L = ins[p]
        op = t.split()[0]
        base = op.split(":")[0]
        eff = reg_effect(t, reg)
        if eff == "read":
            return True
        if eff == "write":
            continue
        if base in ("call", "jmp"):
            if ":d" in op and (p + L) in ins:
                deff = reg_effect(ins[p + L][0], reg)
                if deff == "read":
                    return True
                if deff == "write":
                    continue
            return True
        if base in ("ret", "reti"):
            if ":d" in op and (p + L) in ins:
                deff = reg_effect(ins[p + L][0], reg)
                if deff == "read":
                    return True
                if deff == "write":
                    continue
            if reg == "r4":
                return True
            continue
        if base == "bra":
            m = re.search(r"0x([0-9a-f]+)", t)
            if ":d" in op and (p + L) in ins:
                deff = reg_effect(ins[p + L][0], reg)
                if deff == "read":
                    return True
                if deff == "write":
                    continue
            if m:
                work.append(int(m.group(1), 16))
            continue
        if base in COND:
            m = re.search(r"0x([0-9a-f]+)", t)
            nxt = p + L + (2 if ":d" in op else 0)
            if ":d" in op and (p + L) in ins:
                deff = reg_effect(ins[p + L][0], reg)
                if deff == "read":
                    return True
                if deff == "write":
                    continue
            if m:
                work.append(int(m.group(1), 16))
            work.append(nxt)
            continue
        work.append(p + L)
    return False


def scan_tree(root, stock_path, src_root=None):
    frdis.FW = open(stock_path, "rb").read()
    stock = {}
    tsv = os.path.join(root, "scripts", "data", "stock_functions.tsv")
    for l in open(tsv):
        if l.startswith("#"):
            continue
        f = l.rstrip("\n").split("\t")
        if len(f) >= 3 and f[1] != "-":
            stock[int(f[0], 16)] = (int(f[1], 16), int(f[2], 16))

    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    if src_root is None:
        src_root = os.path.join(root, "cpu", "src")
    files = k10d_headers.all_c_files(src_root)
    all_fns = list(k10d_headers.all_c_functions(src_root))
    checked = 0
    bad = []
    for fn in all_fns:
        s = fn.text
        if "param_x" not in s:
            continue
        name, va = fn.c_name, fn.orig_va
        if va not in stock:
            continue
        bi = s.find("\n{")
        if bi < 0:
            continue
        sig = " ".join(s[:bi].splitlines()[-3:])
        pxs = sorted(set(int(x) for x in re.findall(r"\bparam_x(\d+)\b", sig)))
        if not pxs:
            continue
        checked += 1
        body = s[bi:]
        lo, hi = stock[va]
        dead_regs = []
        for k in pxs:
            if k <= 3 and re.search(rf"\bparam_x{k}\b", body):
                if not stock_reads_entry_reg(va, hi, f"r{4 + k}"):
                    dead_regs.append(f"param_x{k}(r{4 + k})")
        if dead_regs:
            bad.append((os.path.relpath(fn.path, root), name, va, dead_regs))
    return bad, checked, len(files)


def run_self_test(root, stock_path):
    """Known-answer self-test on multi-function nested-dir C files with real stock VAs."""
    import tempfile
    # 0x10008000: r4 live on entry; 0x1000cd5a: r4 overwritten before use in stock
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        # 1. BAD: fn #2 uses dead-at-entry param_x0 (r4 @ 0x1000cd5a)
        open(os.path.join(nested, "mixed.c"), "w").write(
            "/* @k10d ok_fn @ 0x10008000 @end */\n"
            "int ok_fn(int param_x0)\n{\n    return param_x0 + 1;\n}\n\n"
            "/* @k10d dead_fn @ 0x1000cd5a @end */\n"
            "int renamed_dead_fn(int param_x0)\n{\n    return param_x0 + 2;\n}\n"
        )
        bad, checked, nfiles = scan_tree(root, stock_path, src_root=td)
        assert nfiles == 1 and checked == 2, f"Expected 1 file / 2 checked, got {nfiles}/{checked}"
        assert len(bad) == 1 and bad[0][1] == "renamed_dead_fn" and bad[0][3] == ["param_x0(r4)"], f"Unexpected bad: {bad}"

    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        # 2. GOOD: only live-at-entry param_x0
        open(os.path.join(nested, "clean.c"), "w").write(
            "/* @k10d ok_fn @ 0x10008000 @end */\n"
            "int ok_fn(int param_x0)\n{\n    return param_x0 + 1;\n}\n"
        )
        bad, checked, _ = scan_tree(root, stock_path, src_root=td)
        assert checked == 1 and not bad, f"False-flagged live param_x0: {bad}"

    print("PASS: check_bogus_param_x --self-test: 2/2 known-answer tests passed (dead fn #2 caught, live fn #1 clean)")
    return 0


def main():
    ap = argparse.ArgumentParser(description="HARD gate guard for bogus param_xN parameters (task #12).")
    ap.add_argument("--root", default=DEFAULT_ROOT)
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN")
    ap.add_argument("--self-test", action="store_true", help="Run known-answer self-test and exit")
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    if args.self_test:
        return run_self_test(root, args.stock)

    bad, checked, nfiles = scan_tree(root, args.stock)

    if bad:
        print(f"FAIL: check_bogus_param_x: {len(bad)} function(s) use dead-at-entry param_xN (checked {checked} param_x functions across {nfiles} files)")
        for rel, name, va, regs in bad:
            print(f"  [BOGUS_PARAM_X] {rel} ({name} @ 0x{va:08x}): {', '.join(regs)} overwritten before use in stock")
        return 1
    print(f"PASS: check_bogus_param_x: 0 bogus param_xN across {checked} param_x functions ({nfiles} C files)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
