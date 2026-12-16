#!/usr/bin/env python3
"""check_signed_compares_gate.py -- HARD gate guard for unsigned-vs-signed compares.

Zero-allowlist check combining build-flag, source, and binary-vs-stock invariants:
  1. [BUILD_FLAGS] Makefile.gnu CFLAGS must enable -Werror=type-limits and
     -Werror=sign-compare (gcc enforces zero folded unsigned compares like uint < 0 /
     char == -1 and zero mixed-signedness compares like int < uint / short == uint64_t
     across all 16,073 C files + runtime).
  2. [SOURCE_UNSIGNED_VS_ZERO] No uncast unsigned variable compared against < 0, >= 0,
     -1 <, or > -1 in cpu/src/*/*.c or gnu-compat/runtime/*.c.
  3. [BINARY_S_TO_U_32BIT] Binary-vs-stock (FWDC162B.BIN vs candidate ELF): no non-RTOS
     function where stock uses only signed ordered branches (blt/ble/bgt/bge) may flip a
     non-stack 32-bit word load (ld -> cmp, not a switch/bitmask/equality-set lowering
     or 2->1 range collapse) to an unsigned branch (bc/bnc/bls/bhi).
  4. [BINARY_U_TO_S_32BIT] Binary-vs-stock: no non-RTOS function with explicit ordered
     comparisons in C where stock uses only unsigned ordered branches may flip to only
     signed ordered branches in the candidate.

Resolves __abi_body symbols for in-place linked ELFs.
Exit 0 on PASS, 1 on any violation or missing required input.
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis  # noqa: E402
import check_signed_compares  # noqa: E402

SIGNED_OPS = frozenset(("blt", "ble", "bgt", "bge"))
UNSIGNED_OPS = frozenset(("bc", "bnc", "bls", "bhi"))


def check_build_flags(root: str):
    errs = []
    mk = os.path.join(root, "Makefile.gnu")
    if not os.path.isfile(mk):
        return [("BUILD_FLAGS", "Makefile.gnu", "Makefile.gnu missing")]
    txt = open(mk, errors="replace").read()
    for flag in ("-Werror=type-limits", "-Werror=sign-compare"):
        if flag not in txt:
            errs.append(("BUILD_FLAGS", "Makefile.gnu", f"missing {flag} in CFLAGS"))
    for bad in ("-Wno-type-limits", "-Wno-sign-compare"):
        if bad in txt:
            errs.append(("BUILD_FLAGS", "Makefile.gnu", f"forbidden {bad} in Makefile.gnu"))
    return errs


def check_source_patterns(root: str):
    errs = []
    for f, v, expr in check_signed_compares.scan(root):
        errs.append(("SOURCE_UNSIGNED_VS_ZERO", f, f"unsigned var {v} in `{expr}`"))
    for p in sorted(glob.glob(os.path.join(root, "gnu-compat", "runtime", "*.c"))):
        src = open(p, errors="replace").read()
        unsigned = set(
            re.findall(r"\b" + check_signed_compares.UNSIGNED + r"\s+\**\s*(\w+)\s*[;,)=\[]", src)
        )
        body = src[src.find("{") :] if "{" in src else src
        for pat in check_signed_compares.COMPARES:
            for m in re.finditer(pat, body):
                if m.group(1) in unsigned:
                    prefix = body[max(0, m.start(1) - 24) : m.start(1)]
                    if re.search(
                        r"\(\s*(?:int|short|signed(?:\s+(?:char|short|int|long))?|schar|int8_t|int16_t|int32_t|int64_t)\s*\)\s*$",
                        prefix,
                    ):
                        continue
                    errs.append(
                        (
                            "SOURCE_UNSIGNED_VS_ZERO",
                            os.path.relpath(p, root),
                            f"unsigned var {m.group(1)} in `{m.group(0).strip()}`",
                        )
                    )
    return errs


def load_elf_code(elf_path: str, nm_bin: str):
    nm = subprocess.check_output([nm_bin, "-S", "--defined-only", elf_path], text=True)
    syms = {}
    for line in nm.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[2] in ("T", "t"):
            addr, sz, name = int(parts[0], 16), int(parts[1], 16), parts[3]
            syms[name] = (addr, sz)
            if name.startswith("_"):
                syms[name[1:]] = (addr, sz)
    data = open(elf_path, "rb").read()
    shoff = struct.unpack(">I", data[32:36])[0]
    shentsize, shnum = struct.unpack(">HH", data[46:50])
    segs = []
    for i in range(shnum):
        off = shoff + i * shentsize
        _, sh_type, sh_flags, sh_addr, sh_offset, sh_size = struct.unpack(
            ">IIIIII", data[off : off + 24]
        )
        if sh_type == 1 and (sh_flags & 2) and sh_size > 0:
            segs.append((sh_addr, sh_addr + sh_size, sh_offset))
    return syms, data, segs


def read_seg(data: bytes, segs, va: int, sz: int):
    if sz <= 0:
        return None
    for s, e, off in segs:
        if s <= va and va + sz <= e:
            return data[off + (va - s) : off + (va - s) + sz]
    return None


def dis_buf(buf: bytes, va: int):
    frdis.FW = buf
    frdis.BASE = va
    out = []
    pc = va
    end = va + len(buf)
    while pc + 2 <= end:
        try:
            mnem, step = frdis.dis1(pc)
        except Exception:
            break
        if step <= 0:
            step = 2
        if pc + step > end:
            break
        out.append((pc, mnem))
        pc += step
    return out


def is_eq_or_bitmask_lowering(insns, idx, cm):
    """Detect GCC lowering of `x == 0 || x == 1` (cmp #1) or small-set bitmask
    `(uint)x <= K && ((1 << x) & M)` (variable shift by reg or jump-table)."""
    m_imm = re.match(r"^cmp #(\d+),r\d+$", cm)
    if m_imm:
        imm = int(m_imm.group(1))
        if imm == 1:
            return True
        window = "\n".join(insns[j][1] for j in range(idx + 1, min(len(insns), idx + 8)))
        if re.search(r"^(?:lsl|lsr|asr)\s+r\d+,r\d+", window, re.M) or "jmp " in window:
            return True
    return False


def find_direct_nonstack_ld32_ubr(insns):
    """Find unsigned branches whose cmp directly compares a non-stack 32-bit `ld` result
    (excluding stack-spill reloads @(r15,...) / @r15 and equality-set/bitmask lowerings)."""
    hits = []
    for idx, (pc, m) in enumerate(insns):
        op = m.split()[0].split(":")[0]
        if op not in UNSIGNED_OPS:
            continue
        cmp_i = None
        for k in range(idx - 1, max(-1, idx - 4), -1):
            if insns[k][1].startswith("cmp "):
                cmp_i = k
                break
        if cmp_i is None:
            continue
        cm = insns[cmp_i][1]
        if is_eq_or_bitmask_lowering(insns, idx, cm):
            continue
        parts = cm[4:].split(",")
        if len(parts) != 2:
            continue
        src, dst = parts[0].strip(), parts[1].strip()
        regs = [r for r in (src, dst) if re.fullmatch(r"r\d+", r)]
        for reg in regs:
            for k in range(cmp_i - 1, max(-1, cmp_i - 8), -1):
                im = insns[k][1]
                iop = im.split()[0].split(":")[0]
                if im.endswith("," + reg) or im.endswith(" " + reg):
                    if iop == "ld" and "r15" not in im and "r14" not in im:
                        hits.append((pc, cm, m, im))
                    break
                if iop in SIGNED_OPS or iop in UNSIGNED_OPS or iop in ("beq", "bne", "bra", "jmp", "call", "ret"):
                    break
    return hits


def check_binary_vs_stock(root: str, elf_path: str, stock_path: str, nm_bin: str):
    errs = []
    stock_bin = open(stock_path, "rb").read()
    extents = []
    ext_p = os.path.join(root, "scripts", "data", "cpu_code_extents.tsv")
    if os.path.isfile(ext_p):
        for line in open(ext_p):
            parts = line.strip().split("\t")
            if len(parts) >= 2 and parts[0].startswith("0x"):
                extents.append((int(parts[0], 16), int(parts[1], 16)))

    va_list = []
    for fn_path in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        head = open(fn_path, errors="replace").read(400)
        m = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", head)
        if m:
            va_list.append((int(m.group(2), 16), m.group(1), os.path.relpath(fn_path, root)))
    va_list.sort()

    syms, elf_data, segs = load_elf_code(elf_path, nm_bin)
    checked = 0
    for idx, (va, sym, rel) in enumerate(va_list):
        if rel.startswith("cpu/src/000_rtos_kernel"):
            continue
        next_va = va_list[idx + 1][0] if idx + 1 < len(va_list) else va + 0x400
        end = min(next_va, va + 0x4000)
        for es, ee in extents:
            if es <= va < ee:
                end = min(end, ee)
                break
        sz = max(0, end - va)
        if sz <= 0:
            continue
        c_entry = syms.get(sym + "__abi_body", syms.get(sym))
        if not c_entry:
            continue
        off = va - 0x10000000
        if off < 0 or off + sz > len(stock_bin):
            continue
        sb = stock_bin[off : off + sz]
        cb = read_seg(elf_data, segs, c_entry[0], c_entry[1])
        if not cb:
            continue
        checked += 1
        s_ins = dis_buf(sb, va)
        c_ins = dis_buf(cb, c_entry[0])
        ss = sum(1 for _, m in s_ins if m.split()[0].split(":")[0] in SIGNED_OPS)
        su = sum(1 for _, m in s_ins if m.split()[0].split(":")[0] in UNSIGNED_OPS)
        cs = sum(1 for _, m in c_ins if m.split()[0].split(":")[0] in SIGNED_OPS)
        cu = sum(1 for _, m in c_ins if m.split()[0].split(":")[0] in UNSIGNED_OPS)

        # (3) Stock ONLY signed -> candidate flipped non-stack 32-bit ld to unsigned branch
        if ss > 0 and su == 0 and cs < ss and cu > 0 and not (ss - cs >= 2 * cu):
            hits = find_direct_nonstack_ld32_ubr(c_ins)
            if hits:
                errs.append(
                    (
                        "BINARY_S_TO_U_32BIT",
                        rel,
                        f"0x{va:08x} S({ss},{su})->C({cs},{cu}) {hits[0][3]} ; {hits[0][1]} ; {hits[0][2]}",
                    )
                )

        # (4) Stock ONLY unsigned -> candidate ONLY signed (with explicit ordered C compare)
        if su > 0 and ss == 0 and cu == 0 and cs > 0:
            src = open(os.path.join(root, rel), errors="replace").read()
            has_ord = False
            for line in src.splitlines():
                if line.strip().startswith(("*", "/", "#")):
                    continue
                clean = re.sub(r"->|<<|>>|/\*.*?\*/", "", line)
                if re.search(r"(?:<=|>=|<|>)", clean):
                    has_ord = True
                    break
            if has_ord:
                errs.append(
                    (
                        "BINARY_U_TO_S_32BIT",
                        rel,
                        f"0x{va:08x} S({ss},{su})->C({cs},{cu}) signed loop/compare where stock is unsigned",
                    )
                )

    return errs, checked


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=DEFAULT_ROOT)
    ap.add_argument("--elf", required=True)
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN")
    ap.add_argument("--nm", default="/home/memorai/fr30-toolchain/bin/fr30-elf-nm")
    args = ap.parse_args()

    if not os.path.isfile(args.elf):
        print(f"FAIL: ELF missing: {args.elf}", file=sys.stderr)
        return 1
    if not os.path.isfile(args.stock):
        print(f"FAIL: stock binary missing: {args.stock}", file=sys.stderr)
        return 1

    errs = []
    errs.extend(check_build_flags(args.root))
    errs.extend(check_source_patterns(args.root))
    bin_errs, checked = check_binary_vs_stock(args.root, args.elf, args.stock, args.nm)
    errs.extend(bin_errs)

    for tag, path, detail in errs:
        print(f"  [{tag}] {path}: {detail}")
    print(
        f"check_signed_compares_gate: {len(errs)} violation(s) "
        f"(checked {checked} binary functions vs stock)"
    )
    return 1 if errs else 0


if __name__ == "__main__":
    sys.exit(main())
