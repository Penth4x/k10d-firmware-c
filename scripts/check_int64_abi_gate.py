#!/usr/bin/env python3
"""HARD gate check [26/29]: 64-bit register-pair ABI (r4:r5), 32-bit >>0x20, and __cmpd/__cmpf callers.

Enforces zero violations (zero allowlists) across five checks (source + binary):
  1. [FCC64_RELIC] Zero `return (uint64_t)(uint32_t)` / `return (ulonglong)(uint)` /
     fcc-32-bit-64bit comments in cpu/src (under GCC FR30 ABI, widening a 32-bit value
     to 64-bit puts 0 in r4 and the value in r5, corrupting both 64-bit doubles and 32-bit r4 returns).
  2. [UNDEF_5_7] Zero Ghidra partial register-pair artifact types (`undefined5..7`, `uint5..7`, `int5..7`).
  3. [SHR32_ON_32BIT_RET] Zero `v >> 0x20` / `v >> 32` on variables assigned from 32-bit-returning
     functions declared in cpu/include/funcs.h (always evaluates to 0 or sign-bit!).
  4. [BROKEN_3ARG_CMPD] Zero calls in cpu/src to the broken 3-arg/CCR-clobbering softfloat compare
     wrappers `compute_lens_fw_block_offset_10544502(` or `pack_lens_fw_update_word(` (must use
     4-arg `soft_double_compare4` or `lib911_fcmp`).
  5. [BINARY_R4_ZERO_RET] Binary check on --elf (inplace.elf): for every 64-bit-returning C
     function in cpu/src, disassemble its ELF body and verify it does NOT unconditionally zero r4
     (`ldi:8 0x0,r4`) across all `ret` / `ret:d` epilogues.
"""

import argparse
import glob
import os
import re
import subprocess
import sys


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    text = re.sub(r"//[^\n]*", "", text)
    return text


def load_funcs_h_ret_widths(root: str) -> tuple[set[str], set[str]]:
    fh = os.path.join(root, "cpu", "include", "funcs.h")
    txt = open(fh, "r", errors="replace").read()
    ret64 = set(
        re.findall(
            r"^\s*(?:uint64_t|int64_t|ulonglong|longlong|undefined8|double)\s+([A-Za-z_]\w*)\s*\(",
            txt,
            re.M,
        )
    )
    ret32 = set(
        re.findall(
            r"^\s*(?:void|int|uint|uint32_t|int32_t|short|ushort|uint16_t|int16_t|char|byte|uint8_t|int8_t|bool|unsigned\s+int|(?:void|int|char|uint8_t|uint16_t|uint32_t)\s*\*)\s+([A-Za-z_]\w*)\s*\(",
            txt,
            re.M,
        )
    )
    ret32 -= ret64
    return ret64, ret32


def load_elf_syms(elf: str, nm: str) -> dict[str, tuple[int, int]]:
    out = subprocess.check_output([nm, "-S", elf], text=True)
    syms: dict[str, tuple[int, int]] = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4:
            syms[parts[3].lstrip("_")] = (int(parts[0], 16), int(parts[1], 16))
    return syms


def check_binary_r4_zero_ret(
    elf: str, objdump: str, syms: dict[str, tuple[int, int]], ret64_defs: list[tuple[str, str]]
) -> tuple[list[str], int]:
    errs: list[str] = []
    checked = 0
    for rel, fn in ret64_defs:
        if fn not in syms:
            continue
        va, sz = syms[fn]
        if sz == 0:
            continue
        checked += 1
        out = subprocess.check_output(
            [objdump, "-d", f"--start-address={hex(va)}", f"--stop-address={hex(va + sz)}", elf],
            text=True,
        )
        insns = [
            l.split("\t", 2)[2].strip()
            for l in out.splitlines()
            if ":\t" in l and len(l.split("\t")) >= 3
        ]
        ret_idxs = [i for i, ins in enumerate(insns) if ins.startswith("ret")]
        if not ret_idxs:
            continue
        zero_rets = 0
        for ri in ret_idxs:
            win = insns[max(0, ri - 5) : ri + 2]
            if any("ldi:8 0x0,r4" in w for w in win):
                zero_rets += 1
        if zero_rets == len(ret_idxs):
            errs.append(
                f"[BINARY_R4_ZERO_RET] {rel} ({fn} @ {hex(va)}): all {len(ret_idxs)} ret epilogue(s) unconditionally emit `ldi:8 0x0,r4` (64-bit return high word always 0)"
            )
    return errs, checked


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=None, help="Repository root (default: parent of scripts/)")
    ap.add_argument("--elf", required=True, help="Candidate ELF (inplace.elf)")
    ap.add_argument("--nm", default="/home/memorai/fr30-toolchain/bin/fr30-elf-nm")
    ap.add_argument("--objdump", default="/home/memorai/fr30-toolchain/bin/fr30-elf-objdump")
    args = ap.parse_args()

    script_dir = os.path.dirname(os.path.abspath(__file__))
    root = os.path.abspath(args.root) if args.root else os.path.dirname(script_dir)

    if not os.path.isfile(args.elf):
        print(f"FAIL: check_int64_abi_gate.py: ELF not found: {args.elf}")
        return 1

    ret64_syms, ret32_syms = load_funcs_h_ret_widths(root)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    files = k10d_headers.all_c_files(os.path.join(root, "cpu", "src"))

    violations: list[str] = []
    ret64_defs: list[tuple[str, str]] = []

    fcc64_re = re.compile(
        r"return\s+\(\s*(?:uint64_t|ulonglong|int64_t|longlong)\s*\)\s*\(\s*(?:uint32_t|uint|int|int32_t)\s*\)|fcc's 64-bit types are 32 bits"
    )
    undef57_re = re.compile(r"\b(?:undefined[5-7]|uint[5-7]|int[5-7])\b")
    cmp_re = re.compile(r"\b(?:compute_lens_fw_block_offset_10544502|pack_lens_fw_update_word)\s*\(")
    ret64_def_re = re.compile(
        r"^(?:uint64_t|int64_t|ulonglong|longlong|double)\s+([A-Za-z_]\w*)\s*\(", re.M
    )
    shr32_var_re = re.compile(r"\b([A-Za-z_]\w*)\s*>>\s*(?:0x20|32)\b")

    for path in files:
        raw = open(path, "r", errors="replace").read()
        code = strip_comments(raw)
        rel = os.path.relpath(path, root)

        if fcc64_re.search(raw):
            violations.append(
                f"[FCC64_RELIC] {rel}: widening 32-bit return via (uint64_t)(uint32_t) / fcc 64-bit relic"
            )

        m_u = undef57_re.search(code)
        if m_u:
            violations.append(f"[UNDEF_5_7] {rel}: partial register-pair type `{m_u.group(0)}`")

        m_c = cmp_re.search(code)
        if m_c:
            violations.append(
                f"[BROKEN_3ARG_CMPD] {rel}: calls broken CCR-clobbering `{m_c.group(0)}...)` (use soft_double_compare4 / lib911_fcmp)"
            )

        if re.search(r">>\s*(?:0x20|32)\b", code):
            for chunk_raw in re.split(r"(?=/\*\s*@k10d\b)", raw):
                chunk = strip_comments(chunk_raw)
                if not re.search(r">>\s*(?:0x20|32)\b", chunk):
                    continue
                for v in sorted(set(shr32_var_re.findall(chunk))):
                    for m_a in re.finditer(
                        rf"\b{re.escape(v)}\s*=\s*(?:\([^)]+\)\s*)*([A-Za-z_]\w*)\s*\(", chunk
                    ):
                        callee = m_a.group(1)
                        if callee in ret32_syms:
                            violations.append(
                                f"[SHR32_ON_32BIT_RET] {rel}: `{v} = {callee}(...)` (32-bit return) shifted right by 32"
                            )

        for m_def in ret64_def_re.finditer(code):
            ret64_defs.append((rel, m_def.group(1)))

    syms = load_elf_syms(args.elf, args.nm)
    bin_errs, n_bin = check_binary_r4_zero_ret(args.elf, args.objdump, syms, ret64_defs)
    violations.extend(bin_errs)

    if violations:
        print(
            f"FAIL: check_int64_abi_gate.py: {len(violations)} violation(s) across {len(files)} files "
            f"({n_bin} binary 64-bit funcs checked in {args.elf})"
        )
        for v in violations[:40]:
            print(f"  {v}")
        return 1

    print(
        f"PASS: check_int64_abi_gate.py: 0 violations across {len(files)} files "
        f"({n_bin} binary 64-bit funcs checked in {args.elf}, 0 fcc64 relics, "
        f"0 undefined5..7, 0 32-bit>>0x20, 0 broken 3-arg __cmpd/__cmpf calls)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
