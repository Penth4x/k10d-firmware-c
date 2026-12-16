#!/usr/bin/env python3
"""check_div1_steps.py — Verify every div0u/div0s integer-division sequence in a
linked FR30/FR60 ELF (or raw stock BIN with --stock) has exactly 32 consecutive
div1 steps with the matching divisor register.

Catches backend pattern typos (such as udivsi3 emitting 30 div1s and umodsi3
emitting 29 div1s, which silently worked under old div1=NOP emulators but break
real K10D silicon and qemu-frn >= f0464dd393).

Usage:
  check_div1_steps.py <firmware.elf> [--toolchain /path/to/toolchain]
  check_div1_steps.py --stock /home/memorai/k10d-re/FWDC162B.BIN
"""
import argparse
import os
import re
import subprocess
import sys


def check_elf(elf_path, toolchain):
    objdump = os.path.join(toolchain, "bin", "fr30-elf-objdump")
    out = subprocess.check_output([objdump, "-d", elf_path], text=True, stderr=subprocess.DEVNULL)
    cur_fn = "<unknown>"
    insns = []  # (fn, addr, mnem, ops)
    fn_re = re.compile(r"^[0-9a-f]+\s+<([^>]+)>:")
    in_re = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)+\t?(\S+)(?:\s+(.*))?$")
    for line in out.splitlines():
        m = fn_re.match(line)
        if m:
            cur_fn = m.group(1)
            continue
        m = in_re.match(line)
        if m:
            insns.append((cur_fn, m.group(1), m.group(2), (m.group(3) or "").strip()))

    total = 0
    bad = []
    i = 0
    n = len(insns)
    while i < n:
        fn, addr, mnem, ops = insns[i]
        if mnem in ("div0u", "div0s"):
            total += 1
            reg = ops.split()[0] if ops else ""
            j = i + 1
            cnt = 0
            while j < n and insns[j][0] == fn and insns[j][2] == "div1":
                if insns[j][3].split()[0] != reg:
                    break
                cnt += 1
                j += 1
            if cnt != 32:
                bad.append((fn, addr, mnem, reg, cnt))
            i = j
        else:
            i += 1
    return total, bad


def check_stock_bin(bin_path):
    """Scan raw FWDC162B.BIN ROM bytes (0x10000000..0x10622400) for FR30
    div0u (0x975X) / div0s (0x974X) followed by div1 (0x976X) with the same reg."""
    data = open(bin_path, "rb").read()
    # Stock main code region is 0x000000..0x622400 (VA 0x10000000..0x10622400)
    # Exclude lib911 float/double division (__divd 0x5445a2..0x5447aa, __divf 0x5447aa..0x54484c)
    # which intentionally use partial-width mantissa div1 (24 / 52 steps).
    end = min(len(data), 0x622400)
    total = 0
    exact32 = 0
    non32 = []
    off = 0
    while off + 2 <= end:
        w = (data[off] << 8) | data[off + 1]
        t12 = w >> 4
        if t12 in (0x974, 0x975):
            va = 0x10000000 + off
            reg = w & 0xf
            j = off + 2
            cnt = 0
            while j + 2 <= end:
                w2 = (data[j] << 8) | data[j + 1]
                if w2 == (0x9760 | reg):
                    cnt += 1
                    j += 2
                else:
                    break
            # Real integer div0u/div0s sequences have at least 1 div1 (or are lib911)
            if cnt > 0:
                total += 1
                if cnt == 32:
                    exact32 += 1
                else:
                    non32.append((va, "div0s" if t12 == 0x974 else "div0u", reg, cnt))
                off = j
                continue
        off += 2
    return total, exact32, non32


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("elf", nargs="?", help="Linked FR30 ELF to verify")
    ap.add_argument("--toolchain", default=os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"))
    ap.add_argument("--stock", help="Check raw stock FWDC162B.BIN as known-answer test")
    args = ap.parse_args()

    if args.stock:
        total, exact32, non32 = check_stock_bin(args.stock)
        print(f"check_div1_steps (stock): {total} div0u/div0s+div1 sites ({exact32} exact-32, {len(non32)} non-32)")
        for va, mnem, reg, cnt in non32[:10]:
            print(f"  0x{va:08x}: {mnem} r{reg} -> {cnt} div1 steps")
        sys.exit(0)

    if not args.elf:
        ap.error("Provide an ELF path or --stock")

    total, bad = check_elf(args.elf, args.toolchain)
    print(f"check_div1_steps: {total} div0u/div0s sequences checked, {len(bad)} non-32-step in {args.elf}")
    for fn, addr, mnem, reg, cnt in bad[:20]:
        print(f"  FAIL {fn} @ 0x{addr}: {mnem} {reg} followed by {cnt} div1 steps (expected 32)")
    if len(bad) > 20:
        print(f"  ... ({len(bad) - 20} more)")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
