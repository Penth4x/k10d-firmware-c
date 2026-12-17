#!/usr/bin/env python3
"""check_mmio_rmw_read.py -- HARD gate for Bug Class #17 (dropped volatile 16-bit full-mask MMIO RMW reads).

Stock FCC compiles a 16-bit volatile bitfield write (`reg->full16 = val`) as:
    lduh @rN, rM            (0x05 NM)
    ldi:32 #0xffff0000, rK  (0x9f 8K ff ff 00 00)
    ...
    and rK, rM              (0x82 KM)
    or rJ, rM               (0x92 JM)
    sth rM, @rN             (0x15 NM)

Because `lduh` zero-extends to 32 bits, `(val16 & 0xffff0000) == 0`, so Ghidra simplifies
`((*reg & 0) | param) -> param`, dropping both `volatile` and the MMIO bus read before
the store. Live repro: b33_hwtest_cmd15_afe (`0x5c00301e` and `0x5c003020` had stock
reads=2 vs cand reads=0 in write_word_at_offset_0x24 / write_word_at_offset_0x28).

This checker scans the stock ROM for every catalogued C function containing that exact
full-mask volatile 16-bit RMW sequence (`lduh` + `ldi:32 #0xffff0000` + `and`) and
verifies the corresponding C source preserves a `volatile` read (`(void)*` or
`volatile` RMW) rather than a bare store.
"""
import argparse
import glob
import os
import re
import sys


def load_functions(src_root):
    funcs = []
    for p in sorted(glob.glob(os.path.join(src_root, "*/*.c"))):
        head = open(p, encoding="utf-8", errors="replace").read(400)
        m = re.search(r"@k10d\s+(\w+)\s+@\s+0x([0-9a-fA-F]+)", head)
        if m:
            funcs.append((int(m.group(2), 16), m.group(1), p))
    funcs.sort()
    return funcs


def scan_rom_for_fullmask_rmw(rom, funcs):
    """Return list of (va, func_va, func_name, path) where a catalogued function's own body
    contains `lduh @rN, rM` followed by `ldi:32 #0xffff0000, rK` and `and` within 4 bytes."""
    hits = []
    for idx, (fva, fname, path) in enumerate(funcs):
        # Bound function end by next catalogued function (capped at 0x2000)
        nxt = funcs[idx + 1][0] if idx + 1 < len(funcs) else fva + 0x2000
        end = min(nxt, fva + 0x2000)
        off_start = fva - 0x10000000
        off_end = min(len(rom) - 12, end - 0x10000000)
        if off_start < 0 or off_start >= off_end:
            continue
        # Walk up to the first ret/ret:d (97 20 or 9f 20 + 2) if small leaf, else whole function
        # Check for uncatalogued trailing helpers by stopping after a leaf ret:d + 2 if we already saw ret
        seen_ret = False
        for off in range(off_start, off_end, 2):
            w = (rom[off] << 8) | rom[off + 1]
            # Stop if we hit a 2nd function prologue (17 81 = st rp, @-r15) after seeing ret
            if seen_ret and w == 0x1781:
                break
            # Match: 05 xx (lduh @rI, rJ) + 9f 8k ff ff 00 00 + ... 82 ..
            if rom[off] == 0x05 and off + 12 <= off_end:
                if rom[off + 2] == 0x9F and (rom[off + 3] & 0xF0) == 0x80 and rom[off + 4:off + 8] == b"\xff\xff\x00\x00":
                    after = rom[off + 8:off + 14]
                    if any(after[k] == 0x82 for k in range(0, len(after), 2)):
                        # Ignore uncatalogued sibling leaf functions that follow a prior ret:d (e.g. after 0x1043eda8)
                        if seen_ret:
                            break
                        hits.append((0x10000000 + off, fva, fname, path))
            if w == 0x9720 or w == 0x9F20:
                seen_ret = True
    return hits


def source_preserves_volatile_read(src_text):
    """Return True if the C source explicitly performs a volatile read before storing."""
    if "volatile" not in src_text:
        return False
    # Accept either `(void)*<var>;` read or `|=` / `&=` / `= *<var> &` RMW on volatile
    if re.search(r"\(void\)\s*\*", src_text):
        return True
    if re.search(r"volatile\b[^;]*\*[^;]*;[\s\S]{0,120}(\|=|&=|\*\w+\s*[&|])", src_text):
        return True
    return False


def self_test():
    bad = "void f(void *p, uint16_t v) { **(uint16_t **)((int)p + 0x24) = v; }"
    good = "void f(void *p, uint16_t v) { volatile uint16_t *r = *(volatile uint16_t **)((int)p + 0x24); (void)*r; *r = v; }"
    assert not source_preserves_volatile_read(bad), "self-test failed: accepted bare non-volatile store"
    assert source_preserves_volatile_read(good), "self-test failed: rejected volatile read+write"
    print("check_mmio_rmw_read.py: self-test PASS")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN")
    ap.add_argument("--src", default=os.path.join(os.path.dirname(__file__), "..", "cpu", "src"))
    args = ap.parse_args()

    if args.self_test:
        self_test()
        if not os.path.exists(args.stock):
            return 0

    rom = open(args.stock, "rb").read()
    funcs = load_functions(args.src)
    hits = scan_rom_for_fullmask_rmw(rom, funcs)
    bad = []
    seen_funcs = set()
    for va, fva, fname, path in hits:
        if fva in seen_funcs:
            continue
        seen_funcs.add(fva)
        src = open(path, encoding="utf-8", errors="replace").read()
        if not source_preserves_volatile_read(src):
            bad.append((va, fva, fname, os.path.relpath(path, args.src)))

    print(f"check_mmio_rmw_read.py: scanned {len(funcs)} functions, {len(seen_funcs)} stock volatile-16-RMW sites, {len(bad)} broken")
    for va, fva, fname, rel in bad:
        print(f"  FAIL: {fname} @ {hex(fva)} (site {hex(va)}) in {rel} drops volatile MMIO read before store")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
