#!/usr/bin/env python3
"""elf_to_etr_map.py -- convert a GNU fr30-elf firmware ELF into a Softune-style
.map file for scripts/etr.py, marking lib911 C-library shims and GCC libgcc /
soft-float runtime helpers as `Addr.  LIB` so etr.py maps C library calls to
stock's lib911 addresses and treats compiler arithmetic helpers as transparent
(matching stock's fcc LIB entries).

Usage:
  python3 scripts/elf_to_etr_map.py <firmware_gnu.elf> <out.map> [--nm PATH]
"""
import argparse
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIB911_TSV = os.path.join(ROOT, "scripts", "data", "lib911_in_stock.tsv")

RUNTIME_HELPER_PREFIXES = (
    "_soft_double_",
    "_soft_float_",
    "_soft_uint_",
)
RUNTIME_HELPER_EXACT = {
    "_fr60_udivrem",
    "_b64",
    "_f64",
}


def load_lib911_syms(tsv_path):
    syms = set()
    if not os.path.exists(tsv_path):
        return syms
    with open(tsv_path, encoding="utf-8", errors="replace") as f:
        for line in f:
            parts = line.strip().split()
            if len(parts) >= 2:
                syms.add(parts[1])
    return syms


def is_lib_sym(sym, lib911_syms):
    if sym in lib911_syms:
        return True
    if sym.startswith("___") and not sym.startswith("___trap_"):
        return True
    if sym.startswith(RUNTIME_HELPER_PREFIXES) or sym in RUNTIME_HELPER_EXACT:
        return True
    return False


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf")
    ap.add_argument("out_map")
    ap.add_argument("--nm", default=None)
    args = ap.parse_args()

    tc = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
    nm = args.nm or os.path.join(tc, "bin", "fr30-elf-nm")
    lib911_syms = load_lib911_syms(LIB911_TSV)

    out = subprocess.check_output([nm, "-n", args.elf], text=True)
    n_total = 0
    n_lib = 0
    with open(args.out_map, "w") as f:
        for line in out.splitlines():
            parts = line.split()
            if len(parts) != 3:
                continue
            addr_s, typ, sym = parts
            if typ not in ("T", "t", "W", "w"):
                continue
            if sym.startswith(".") or not addr_s.startswith("10"):
                continue
            if not sym.startswith("_"):
                sym = "_" + sym
            kind = "LIB" if is_lib_sym(sym, lib911_syms) else "OM/LM"
            if kind == "LIB":
                n_lib += 1
            f.write(f"{addr_s.upper()}(ABS)      Addr.  {kind:<5s}  {sym}\n")
            n_total += 1
    print(f"elf_to_etr_map: {n_total} symbols ({n_lib} LIB) -> {args.out_map}")


if __name__ == "__main__":
    main()
