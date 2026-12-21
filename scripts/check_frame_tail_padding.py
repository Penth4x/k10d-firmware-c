#!/usr/bin/env python3
"""check_frame_tail_padding.py -- HARD gate check for truncated frame_struct.py structs.

Class 7 (found live in b1_raw_multishot_play step 54 Delete confirm: BADPC ret -> 0x01010000
from dispatch_event_if_pending @ 0x1047c650):
  `frame_struct.py` wraps a function's Ghidra Stack_NN locals in a `struct { ... } frame_;`
  spanning `stock frame offsets 0xHI..0xLO`, stopping at the highest-address (smallest-offset)
  Ghidra-named local `0xLO`. When stock's `enter` frame actually extends past `0xLO` up to
  `fp_off` (typically `0x8` for `st rp,@-r15; enter N`) with NO other local declared in
  `[next_limit, 0xLO)`, a callee writing to the full stock object (e.g.
  `alloc_and_init_0x68_struct` writing 0x68 bytes into `auStack_70` when `frame_` stopped at
  `0x14`, i.e. 0x5c bytes) overflows `frame_` by 12 bytes and smashes saved `r14` / `rp`!

This checker compares every `frame_` struct (`/* stock frame offsets 0xHI..0xLO: ... */`)
against stock FWDC162B.BIN's prologue (`st rp,@-r15`, `stm0`/`stm1`, `enter N`). If
`LO > next_limit` (where `next_limit` is the highest other stack local offset in
`[fp_off, LO)` or `fp_off` itself, and no separate local starts at `LO`), the struct is
missing `LO - next_limit` bytes of tail padding and fails the gate.

Usage:
  python3 scripts/check_frame_tail_padding.py [--self-test] [--stock PATH]
"""
import glob
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CPU_SRC = os.path.join(ROOT, "cpu", "src")
DEFAULT_STOCK = "/home/memorai/k10d-re/FWDC162B.BIN"
BASE = 0x10000000

HDR_RE = re.compile(r"@ (0x[0-9a-fA-F]+)")
FRAME_CMT_RE = re.compile(r"stock frame offsets (0x[0-9a-fA-F]+)\.\.(0x[0-9a-fA-F]+)")
STACK_OFF_RE = re.compile(r"\b(?:_cfg_|local_|\w*Stack_)([0-9a-f]+)\b")


def stock_enter_info(rom, addr):
    """Return (fp_off, stock_bot, enter_n) if stock function uses `enter N`, else None."""
    off = addr - BASE
    if off < 0 or off + 24 > len(rom):
        return None
    hw = [struct.unpack(">H", rom[off + 2 * i:off + 2 * i + 2])[0] for i in range(10)]
    st_rp = False
    stm_before = 0
    for w in hw[:6]:
        if w == 0x1781:  # st rp,@-r15
            st_rp = True
        elif (w & 0xFF00) == 0x0F00:  # enter u8*4
            enter_n = (w & 0xFF) * 4
            fp_off = (4 if st_rp else 0) + stm_before + 4
            return (fp_off, fp_off + enter_n - 4, enter_n)
        elif (w & 0xFF00) in (0x8E00, 0x8F00):  # stm0 / stm1 before enter
            stm_before += bin(w & 0xFF).count("1") * 4
    return None


CFG_STRUCT_RE = re.compile(r"struct\s*\{([^}]+)\}\s*_cfg_([0-9a-fA-F]+)\s*;")
CHAR_ARR_RE = re.compile(r"\bchar\s+([A-Za-z0-9_]*Stack_([0-9a-fA-F]+))\s*\[\s*(\d+|0x[0-9a-fA-F]+)\s*\]")


def check_cfg_structs(src, rel, addr, fp_off):
    """Check `_cfg_HEX` structs for:
    (a) a standalone `char *Stack_HI[N]` abutting a char-typed `_cfg_(HI-N)` (split string buffer,
        e.g. build_exif_string_from_list `acStack_68[8]` + `_cfg_60` -> stack smash `0x3a30313a`).
    (b) a truncated `_cfg_HEX` struct with a large (>= 0x30 B) missing tail before the next stock
        local when passed by pointer to a callee (e.g. build_and_write_param_struct `_cfg_32c`
        missing 62 B before `init_0x2f4_byte_object`, or build_exif_string_from_list `_cfg_60`)."""
    hits = []
    if "_cfg_" not in src:
        return hits
    all_offs = sorted({int(m.group(1), 16) for m in STACK_OFF_RE.finditer(src)}, reverse=True)
    body_no_cfg = CFG_STRUCT_RE.sub("", src)
    standalone_chars = [
        (m.group(1), int(m.group(2), 16), int(m.group(3), 0))
        for m in CHAR_ARR_RE.finditer(body_no_cfg)
    ]
    for m in CFG_STRUCT_RE.finditer(src):
        sbody, cfg_off = m.group(1), int(m.group(2), 16)
        lines = [l.strip() for l in sbody.splitlines() if l.strip() and not l.strip().startswith("/*")]
        if not lines:
            continue
        # (a) split char[] + char-typed _cfg_
        if re.search(r"^\s*char\s+", lines[0]):
            for vname, hoff, cnt in standalone_chars:
                if hoff - cnt == cfg_off:
                    hits.append((rel, addr, hoff, cfg_off, cfg_off, fp_off, cnt))
        # (b) large missing tail gap on primitive-ended _cfg_
        last_l = lines[-1]
        if "tail_" in last_l or "pad_" in last_l:
            continue
        ml = re.search(r"Stack_([0-9a-fA-F]+)(?:\s*\[\s*(\d+|0x[0-9a-fA-F]+)\s*\])?", last_l)
        if not ml:
            continue
        lo = int(ml.group(1), 16)
        cnt = int(ml.group(2), 0) if ml.group(2) else 1
        if re.search(r"\b(uint32_t|int32_t|int|uint|uintptr_t)\b|\*", last_l):
            esz = 4
        elif re.search(r"\b(uint16_t|int16_t|ushort|short)\b", last_l):
            esz = 2
        elif re.search(r"\b(char|uint8_t|int8_t|byte)\b", last_l):
            esz = 1
        else:
            continue
        end_off = lo - cnt * esz
        in_offs = {int(x, 16) for x in re.findall(r"Stack_([0-9a-fA-F]+)", sbody)}
        out_offs = [o for o in all_offs if fp_off <= o < end_off and o not in in_offs]
        next_limit = max(out_offs) if out_offs else fp_off
        gap = end_off - next_limit
        if gap > 0 and re.search(rf"&\s*_cfg_{cfg_off:x}\.|_cfg_{cfg_off:x}\.[A-Za-z0-9_]+\s*[,)]", src):
            hits.append((rel, addr, cfg_off, end_off, next_limit, fp_off, gap))
    return hits


def check_source(src, rel, rom):
    m_hdr = HDR_RE.search(src)
    if not m_hdr:
        return []
    addr = int(m_hdr.group(1), 16)
    info = stock_enter_info(rom, addr)
    fp_off = info[0] if info else 8
    hits = check_cfg_structs(src, rel, addr, fp_off)
    m_fs = FRAME_CMT_RE.search(src)
    if not m_fs or not info:
        return hits
    hi, lo = int(m_fs.group(1), 16), int(m_fs.group(2), 16)
    if lo <= fp_off:
        return hits
    # If another separate local/struct starts RIGHT at `lo`, frame_ abuts it and cannot grow.
    if re.search(rf"\b(?:_cfg_|local_|\w*Stack_){lo:x}\b", src):
        return hits
    other_offs = {
        int(m.group(1), 16)
        for m in STACK_OFF_RE.finditer(src)
        if fp_off <= int(m.group(1), 16) < lo
    }
    next_limit = max(other_offs) if other_offs else fp_off
    gap = lo - next_limit
    if gap <= 0:
        return hits
    hits.append((rel, addr, hi, lo, next_limit, fp_off, gap))
    return hits


def run_self_test(rom):
    bad_fixture = """/* @k10d dispatch_event_if_pending @ 0x1047c650 */
uint32_t dispatch_event_if_pending(int param_1,uint16_t *param_2)
{
  /* stock frame offsets 0x70..0x14: these locals are one region in stock (frame_struct.py) */
  struct {
    uint16_t auStack_70[44];
    uint16_t uStack_18;
    uint16_t uStack_16;
  } frame_;
  return 0;
}
"""
    good_fixture = """/* @k10d dispatch_event_if_pending @ 0x1047c650 */
uint32_t dispatch_event_if_pending(int param_1,uint16_t *param_2)
{
  /* stock frame offsets 0x70..0x8: these locals are one region in stock (frame_struct.py) */
  struct {
    uint16_t auStack_70[44];
    uint16_t uStack_18;
    uint16_t uStack_16;
    uint8_t tail_[12];
  } frame_;
  return 0;
}
"""
    exif_bad = """/* @k10d build_exif_string_from_list @ 0x10479546 */
bool build_exif_string_from_list(int param_1, char *param_2) {
  struct {
    char cStack_60;
    char cStack_5f;
    char cStack_5e;
    uint8_t uStack_5d;
  } _cfg_60;
  char acStack_68[8];
  char *pcStack_14;
  format_ordered_numeric_fields(param_1, &_cfg_60.cStack_60);
  return 0;
}
"""
    exif_good = """/* @k10d build_exif_string_from_list @ 0x10479546 */
bool build_exif_string_from_list(int param_1, char *param_2) {
  struct {
    char acStack_68[8];
    char cStack_60;
    char cStack_5f;
    char cStack_5e;
    uint8_t uStack_5d;
    uint8_t tail_[72];
  } _cfg_68;
  char *pcStack_14;
  format_ordered_numeric_fields(param_1, &_cfg_68.cStack_60);
  return 0;
}
"""
    invert4_bad = """/* @k10d read_and_invert_four_bytes @ 0x105323b4 */
void read_and_invert_four_bytes(int param_1, int param_2) {
  struct {
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
  } _cfg_10;
  foo(&_cfg_10.bStack_10);
}
"""
    invert4_good = """/* @k10d read_and_invert_four_bytes @ 0x105323b4 */
void read_and_invert_four_bytes(int param_1, int param_2) {
  struct {
    byte bStack_10;
    byte bStack_f;
    byte bStack_e;
    byte bStack_d;
    uint8_t tail_[4];
  } _cfg_10;
  foo(&_cfg_10.bStack_10);
}
"""
    ok = True
    for label, fixture, expect_fail in [
        ("dispatch_event_if_pending BAD", bad_fixture, True),
        ("dispatch_event_if_pending GOOD", good_fixture, False),
        ("build_exif_string_from_list BAD", exif_bad, True),
        ("build_exif_string_from_list GOOD", exif_good, False),
        ("read_and_invert_four_bytes BAD", invert4_bad, True),
        ("read_and_invert_four_bytes GOOD", invert4_good, False),
    ]:
        h = check_source(fixture, label + ".c", rom)
        got = len(h) > 0
        if got == expect_fail:
            print(f"SELF-TEST PASS [{label}]: fail={got} ({len(h)} hit(s))")
        else:
            print(f"SELF-TEST FAIL [{label}]: expected fail={expect_fail}, got {h}")
            ok = False
    return ok


def main():
    stock_path = DEFAULT_STOCK
    if "--stock" in sys.argv:
        stock_path = sys.argv[sys.argv.index("--stock") + 1]
    rom = open(stock_path, "rb").read()
    if "--self-test" in sys.argv:
        if not run_self_test(rom):
            sys.exit(1)
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers as K
    files = sorted(glob.glob(os.path.join(CPU_SRC, "*", "*.c")))
    checked = 0
    hits = []
    for p in files:
        raw = open(p, errors="replace").read()
        if "stock frame offsets " not in raw and "_cfg_" not in raw:
            continue
        rel = os.path.relpath(p, ROOT)
        for fn in K.iter_c_functions(p):
            if "stock frame offsets " in fn.text or "_cfg_" in fn.text:
                checked += 1
                hits.extend(check_source(fn.text, f"{rel}:{fn.c_name}", rom))
    if hits:
        print(f"FAIL: {len(hits)} truncated frame_/_cfg_ struct(s) (missing tail padding up to stock fp/next local):")
        for rel, addr, hi, lo, nlim, fpo, gap in hits:
            print(f"  {rel} @ 0x{addr:08x}: 0x{hi:x}..0x{lo:x} missing 0x{gap:x} B tail (next_limit=0x{nlim:x}, fp_off=0x{fpo:x})")
        sys.exit(1)
    print(f"PASS: 0 truncated frame_/_cfg_ structs across {checked} frame_/_cfg_ function(s) ({len(files)} total files)")


if __name__ == "__main__":
    main()
