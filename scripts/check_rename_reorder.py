#!/usr/bin/env python3
"""check_rename_reorder.py -- Mechanical proof that a main-CPU image diff on a
rename-only slice is strictly name-sorted linker slot reordering (+ checksum).

On the K10D GNU in-place main-CPU build, renaming functions can reorder linker
veneer / small-stub slots (which are assigned in name-sorted order), changing
the image MD5 by a few bytes even when compiled code is 100% identical.

This tool mechanically proves (or refutes) rename-only equivalence:
  1. Parses @k10d anchors + C function definition names in touched `cpu/src/**/*.c`
     files at `--base` and `--head` using canonical `k10d_headers.extract_c_def_name`
     (no fixed-line truncation).
  2. Accounts for EVERY symbol in `--base-map` and `--head-map`: any symbol whose
     mapped name disappears, appears unmapped, or moves without a valid anchor
     rename is reported and FAILS (never silently skipped).
  3. Validates moved-block sizes: uses exact ELF `st_size` when `--base-elf` /
     `--head-elf` are supplied, or strictly checks `.map` slot gaps (refusing
     mismatched sizes unless the extra bytes are <= 4 B of alignment padding).
  4. Detects and REFUSES PC-relative FR `call`/`call:d`/`b<cc>` hazards:
     - external PC-relative calls/branches targeting a moved symbol
     - PC-relative calls/branches inside a moved block targeting an external address
     (internal position-independent branches within the same moved block are fine).
  5. Predicts the head image by moving each moved block intact and rewriting
     2-byte-aligned 32-bit big-endian absolute references, then compares byte-for-byte
     against `--head-bin`.
  6. PASS requires residual differing bytes to lie STRICTLY within the 4-byte
     main-ROM checksum (`0xFC..0xFF`). Any other differing byte FAILS and prints
     the unexplained offset, ROM VA, base/pred/head bytes, and containing symbol.

Usage:
  python3 scripts/check_rename_reorder.py \\
      --repo <dir> --base <sha> --head <sha> \\
      --base-bin <base.BIN> --base-map <base.map> \\
      --head-bin <head.BIN> --head-map <head.map> \\
      [--base-elf <base_inplace.elf>] [--head-elf <head_inplace.elf>]
  python3 scripts/check_rename_reorder.py --self-test
"""
import argparse
import bisect
import os
import re
import struct
import subprocess
import sys

_SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
if _SCRIPT_DIR not in sys.path:
    sys.path.insert(0, _SCRIPT_DIR)
import k10d_headers as kh  # noqa: E402

ROM_BASE = 0x10000000
MAIN_CHECKSUM_OFFSETS = frozenset({0xFC, 0xFD, 0xFE, 0xFF})
MAX_MAP_GAP_BYTES = 65536
PAD_BYTES = frozenset({0x00, 0xFF})

MAP_SYM_RE = re.compile(r"^\s*([0-9A-Fa-f]{8})\S*\s+Addr\.\s+\S+\s+(_\w+)\s*$")


# ---------------------------------------------------------------- map / ELF / anchor parsers

def parse_map_file(path: str) -> dict:
    """Parse Softune/etr `.map` into `{sym_name: va}`."""
    syms = {}
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = MAP_SYM_RE.match(line)
            if m:
                syms[m.group(2)] = int(m.group(1), 16)
    return syms


def parse_elf_sizes(elf_path: str, nm_path: str = None) -> dict:
    """Extract `{sym_name: st_size}` from ELF using `fr30-elf-nm -S`."""
    tc = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
    nm = nm_path or os.path.join(tc, "bin", "fr30-elf-nm")
    out = subprocess.check_output([nm, "-S", "-n", elf_path], text=True)
    sizes = {}
    for line in out.splitlines():
        parts = line.split()
        if len(parts) != 4:
            continue
        addr_s, size_s, typ, sym = parts
        if typ not in ("T", "t", "W", "w"):
            continue
        if sym.startswith(".") or not addr_s.startswith("10"):
            continue
        if not sym.startswith("_"):
            sym = "_" + sym
        sizes[sym] = int(size_s, 16)
    return sizes


def extract_c_defs_by_va(text: str) -> dict:
    """Parse `{orig_va: '_' + c_def_name}` from a single C source text using canonical k10d_headers."""
    out = {}
    matches = list(kh.C_DECL_HDR.finditer(text))
    for i, m in enumerate(matches):
        orig_name = m.group(1)
        va = int(m.group(2), 16)
        start = m.start()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(text)
        slice_txt = text[start:end]
        cname = kh.extract_c_def_name(slice_txt, orig_name=orig_name)
        if cname:
            out[va] = "_" + cname
    return out


def build_rename_map_from_texts(base_texts: dict, head_texts: dict) -> dict:
    """Build `{base_sym: head_sym}` across touched C file texts by matching @k10d orig_va."""
    base_va = {}
    for path in sorted(base_texts):
        base_va.update(extract_c_defs_by_va(base_texts[path]))
    head_va = {}
    for path in sorted(head_texts):
        head_va.update(extract_c_defs_by_va(head_texts[path]))
    return {
        base_va[va]: head_va[va]
        for va in sorted(base_va)
        if va in head_va and base_va[va] != head_va[va]
    }


def _git_show(repo: str, ref: str, path: str) -> str:
    r = subprocess.run(
        ["git", "-C", repo, "show", f"{ref}:{path}"],
        capture_output=True, text=True, errors="replace",
    )
    return r.stdout if r.returncode == 0 else ""


def _touched_c_files(repo: str, base: str, head: str) -> list:
    r = subprocess.run(
        ["git", "-C", repo, "diff", "--name-only", base, head, "--", "cpu/src"],
        capture_output=True, text=True,
    )
    if r.returncode != 0:
        raise RuntimeError(f"git diff failed: {r.stderr.strip()}")
    return sorted(p for p in r.stdout.splitlines() if p.endswith(".c"))


def build_rename_map_from_git(repo: str, base: str, head: str) -> dict:
    files = _touched_c_files(repo, base, head)
    base_texts = {p: _git_show(repo, base, p) for p in files}
    head_texts = {p: _git_show(repo, head, p) for p in files}
    return build_rename_map_from_texts(base_texts, head_texts)


# ---------------------------------------------------------------- FR instruction & symbol helpers

def _build_addr_index(sym_map: dict):
    """Build sorted unique address list and `{addr: [sym_names]}`."""
    by_addr = {}
    for name, addr in sym_map.items():
        by_addr.setdefault(addr, []).append(name)
    for names in by_addr.values():
        names.sort()
    addrs = sorted(by_addr)
    return addrs, by_addr


def _containing_symbol(va: int, addrs: list, by_addr: dict) -> str:
    i = bisect.bisect_right(addrs, va) - 1
    if i < 0:
        return f"<before first sym @ 0x{va:08x}>"
    base_va = addrs[i]
    off = va - base_va
    names = "/".join(by_addr[base_va])
    return f"{names}+0x{off:x}" if off else names


def _slot_gap(va: int, addrs: list, img_end_va: int) -> int:
    i = bisect.bisect_right(addrs, va)
    nxt = addrs[i] if i < len(addrs) else img_end_va
    return max(0, nxt - va)


def _decode_fr_pcrel(img: bytes, start_va: int, end_va: int, rom_base: int = ROM_BASE):
    """Walk FR instructions in `[start_va, end_va)` and yield `(pc_va, mnemonic, target_va)`
    for every PC-relative `call`/`call:d` or `b<cc>`/`b<cc>:d` instruction.
    Skips 6-byte `ldi:32` and 4-byte `ldi:20` immediates so data words aren't misread as opcodes.
    """
    pc = start_va
    img_len = len(img)
    while pc + 2 <= end_va:
        off = pc - rom_base
        if off < 0 or off + 2 > img_len:
            break
        w = struct.unpack_from(">H", img, off)[0]
        t12 = (w >> 4) & 0xFFF
        hi8 = (w >> 8) & 0xFF
        hi4 = (w >> 12) & 0xF
        if t12 == 0x9F8:
            pc += 6  # ldi:32 #imm32, Ri
            continue
        if hi8 == 0x9B:
            pc += 4  # ldi:20 #imm20, Ri
            continue
        if (w >> 11) in (0x1A, 0x1B):
            d = w & 0x7FF
            if d & 0x400:
                d -= 0x800
            mnem = "call:d" if (w >> 11) == 0x1B else "call"
            yield (pc, mnem, pc + 2 + d * 2)
        elif hi4 in (0xE, 0xF):
            # FR conditional/unconditional short branch (disp9 = sign_ext8(w & 0xff) * 2)
            # Exclude 0xE1/0xF1 (bno / bno:d, i.e., never-taken NOP encoding)
            if hi8 not in (0xE1, 0xF1):
                d = w & 0xFF
                if d & 0x80:
                    d -= 0x100
                mnem = f"b{hi8:02x}"
                yield (pc, mnem, pc + 2 + d * 2)
        pc += 2


def _is_pure_padding(data: bytes) -> bool:
    if not data:
        return True
    if all(b in PAD_BYTES for b in data):
        return True
    # Also allow 2-byte FR NOP (0x9FA0) repeated
    if len(data) % 2 == 0 and all(data[i:i + 2] == b"\x9f\xa0" for i in range(0, len(data), 2)):
        return True
    return False


# ---------------------------------------------------------------- core checker

def check_rename_reorder(
    base_img: bytes,
    head_img: bytes,
    base_map: dict,
    head_map: dict,
    renames: dict,
    base_sizes: dict = None,
    head_sizes: dict = None,
    rom_base: int = ROM_BASE,
    checksum_offsets: frozenset = MAIN_CHECKSUM_OFFSETS,
) -> dict:
    """Mechanically verify whether `base_img -> head_img` is strictly explained by
    renaming + linker slot reordering (+ checksum bytes).

    Returns a rich result dict with `passed: bool` and detailed diagnostics.
    """
    res = {
        "passed": False,
        "renames_count": len(renames),
        "moved_count": 0,
        "refs_rewritten": 0,
        "unmapped_base": [],
        "unmapped_head": [],
        "size_errors": [],
        "overlap_errors": [],
        "pcrel_hazards": [],
        "checksum_diffs": [],
        "unexplained_diffs": [],
        "moved_details": [],
        "image_size_mismatch": False,
    }

    if len(base_img) != len(head_img):
        res["image_size_mismatch"] = True
        return res

    img_end_va = rom_base + len(base_img)
    base_addrs, base_by_addr = _build_addr_index(base_map)
    head_addrs, head_by_addr = _build_addr_index(head_map)

    # 1. Full symbol-set accounting (Caveat #3: NEVER silently skip unmapped symbols)
    rev_renames = {}
    for b_sym, h_sym in renames.items():
        rev_renames[h_sym] = b_sym

    mapped_head_seen = set()
    moved_by_base_va = {}  # base_va -> (head_va, base_sym, head_sym)

    for b_sym in sorted(base_map):
        b_va = base_map[b_sym]
        expected_h = renames.get(b_sym, b_sym)
        if expected_h not in head_map:
            res["unmapped_base"].append((b_sym, b_va, expected_h))
            continue
        mapped_head_seen.add(expected_h)
        h_va = head_map[expected_h]
        if h_va != b_va:
            if b_va in moved_by_base_va:
                prev_h, prev_b_sym, prev_h_sym = moved_by_base_va[b_va]
                if prev_h != h_va:
                    res["overlap_errors"].append(
                        f"Alias split at base 0x{b_va:08x}: {prev_b_sym}->{prev_h_sym}@0x{prev_h:08x} "
                        f"vs {b_sym}->{expected_h}@0x{h_va:08x}"
                    )
            else:
                moved_by_base_va[b_va] = (h_va, b_sym, expected_h)

    for h_sym in sorted(head_map):
        if h_sym not in mapped_head_seen:
            res["unmapped_head"].append((h_sym, head_map[h_sym]))

    if res["unmapped_base"] or res["unmapped_head"] or res["overlap_errors"]:
        return res

    # Fast path: zero moved symbols -> compare directly (only checksum allowed if identical? No,
    # if 0 moved symbols, every non-checksum diff is unexplained!).
    moves = []  # list of (base_va, head_va, size, base_sym, head_sym, size_src)
    for b_va in sorted(moved_by_base_va):
        h_va, b_sym, h_sym = moved_by_base_va[b_va]
        # 2. Validate & tighten block size (Caveat #2)
        if base_sizes is not None and head_sizes is not None and b_sym in base_sizes and h_sym in head_sizes:
            b_sz = base_sizes[b_sym]
            h_sz = head_sizes[h_sym]
            if b_sz != h_sz or b_sz <= 0:
                res["size_errors"].append(
                    f"ELF size mismatch for {b_sym}->{h_sym}: base={b_sz} B vs head={h_sz} B"
                )
                continue
            size = b_sz
            size_src = "elf"
        else:
            b_gap = _slot_gap(b_va, base_addrs, img_end_va)
            h_gap = _slot_gap(h_va, head_addrs, img_end_va)
            if b_gap <= 0 or h_gap <= 0 or b_gap > MAX_MAP_GAP_BYTES or h_gap > MAX_MAP_GAP_BYTES:
                res["size_errors"].append(
                    f"Suspicious map gap for {b_sym}->{h_sym}: base_gap={b_gap} B, head_gap={h_gap} B "
                    f"(pass --base-elf/--head-elf for exact sizes)"
                )
                continue
            if b_gap == h_gap:
                size = b_gap
                size_src = "map"
            else:
                diff_sz = abs(b_gap - h_gap)
                min_sz = min(b_gap, h_gap)
                if b_gap > h_gap:
                    tail = base_img[(b_va - rom_base) + min_sz:(b_va - rom_base) + b_gap]
                else:
                    tail = head_img[(h_va - rom_base) + min_sz:(h_va - rom_base) + h_gap]
                if diff_sz <= 4 and _is_pure_padding(tail):
                    size = min_sz
                    size_src = f"map-trimmed({b_gap}/{h_gap})"
                else:
                    res["size_errors"].append(
                        f"Map slot gap mismatch for {b_sym}->{h_sym}: base_gap={b_gap} B vs "
                        f"head_gap={h_gap} B (extra tail not <=4B alignment pad: {tail[:8].hex()})"
                    )
                    continue
        moves.append((b_va, h_va, size, b_sym, h_sym, size_src))

    if res["size_errors"]:
        return res

    res["moved_count"] = len(moves)
    res["moved_details"] = moves

    # Check destination overlaps
    dest_spans = sorted((h_va, h_va + sz, b_sym, h_sym) for _, h_va, sz, b_sym, h_sym, _ in moves)
    for idx in range(len(dest_spans) - 1):
        s0, e0, b0, h0 = dest_spans[idx]
        s1, e1, b1, h1 = dest_spans[idx + 1]
        if e0 > s1:
            res["overlap_errors"].append(
                f"Moved destination overlap: {h0}[0x{s0:08x}..0x{e0:08x}) overlaps "
                f"{h1}[0x{s1:08x}..0x{e1:08x})"
            )
    if res["overlap_errors"]:
        return res

    # 3. PC-relative FR call / branch hazard check (Caveat #1)
    moved_base_vas = {b_va: (h_va, sz, b_sym, h_sym) for b_va, h_va, sz, b_sym, h_sym, _ in moves}
    # (a) Inside each moved block: refuse any PC-relative call/branch escaping the block
    #     (unless target moved by the exact same delta!)
    for b_va, h_va, sz, b_sym, h_sym, _ in moves:
        delta = h_va - b_va
        for pc, mnem, tgt in _decode_fr_pcrel(base_img, b_va, b_va + sz, rom_base):
            if b_va <= tgt < b_va + sz:
                continue  # position-independent internal branch
            tgt_info = moved_base_vas.get(tgt)
            if tgt_info is not None and (tgt_info[0] - tgt) == delta:
                continue  # co-moved by exact same delta
            res["pcrel_hazards"].append(
                f"PC-relative {mnem} inside moved {b_sym} @ 0x{pc:08x} -> external 0x{tgt:08x} "
                f"({_containing_symbol(tgt, base_addrs, base_by_addr)})"
            )

    # (b) External callers within +/-2048 B of any moved symbol's base VA (FR call disp12 max = +/-2048 B)
    scanned_sym_vas = set()
    for b_va, h_va, sz, b_sym, h_sym, _ in moves:
        lo = max(rom_base, b_va - 2048)
        hi = min(img_end_va, b_va + 2048)
        i_lo = max(0, bisect.bisect_right(base_addrs, lo) - 1)
        i_hi = bisect.bisect_right(base_addrs, hi)
        for idx in range(i_lo, i_hi):
            s_va = base_addrs[idx]
            if s_va in scanned_sym_vas or s_va in moved_base_vas:
                continue
            scanned_sym_vas.add(s_va)
            s_end = min(base_addrs[idx + 1] if idx + 1 < len(base_addrs) else img_end_va, hi + 4)
            if s_end - s_va > MAX_MAP_GAP_BYTES:
                s_end = s_va + 2048
            for pc, mnem, tgt in _decode_fr_pcrel(base_img, s_va, s_end, rom_base):
                if tgt in moved_base_vas:
                    _, _, t_bsym, t_hsym = moved_base_vas[tgt]
                    res["pcrel_hazards"].append(
                        f"External PC-relative {mnem} in {_containing_symbol(pc, base_addrs, base_by_addr)} "
                        f"@ 0x{pc:08x} -> moved {t_bsym}->{t_hsym} (0x{tgt:08x})"
                    )

    if res["pcrel_hazards"]:
        return res

    # 4. Predict head image: copy moved blocks intact, then rewrite 32-bit BE absolute refs
    pred = bytearray(base_img)
    for b_va, h_va, sz, _, _, _ in moves:
        b_off = b_va - rom_base
        h_off = h_va - rom_base
        pred[h_off:h_off + sz] = base_img[b_off:b_off + sz]

    # Single-pass rewrite over snapshot of pred so moved blocks containing absolute pointers
    # to other moved symbols are rewritten cleanly without double-rewriting.
    rewrites = {struct.pack(">I", b_va): struct.pack(">I", h_va) for b_va, h_va, _, _, _, _ in moves}
    if rewrites:
        snap = bytes(pred)
        i = 0
        limit = len(snap) - 3
        nref = 0
        while i < limit:
            w = snap[i:i + 4]
            rep = rewrites.get(w)
            if rep is not None:
                pred[i:i + 4] = rep
                nref += 1
                i += 4
                continue
            i += 2
        res["refs_rewritten"] = nref

    # 5. Byte-for-byte residual comparison (Caveat #4)
    for off in range(len(head_img)):
        if pred[off] != head_img[off]:
            if off in checksum_offsets:
                res["checksum_diffs"].append((off, pred[off], head_img[off]))
            else:
                va = rom_base + off
                sym = _containing_symbol(va, head_addrs, head_by_addr)
                res["unexplained_diffs"].append((off, va, pred[off], head_img[off], sym))

    res["passed"] = (len(res["unexplained_diffs"]) == 0)
    return res


def format_report(res: dict) -> str:
    lines = []
    status = "PASS" if res["passed"] else "FAIL"
    lines.append(
        f"check_rename_reorder: {status} "
        f"(renames={res['renames_count']}, moved={res['moved_count']}, "
        f"abs_refs_rewritten={res['refs_rewritten']}, "
        f"checksum_diffs={len(res['checksum_diffs'])}, "
        f"unexplained_diffs={len(res['unexplained_diffs'])})"
    )
    if res["image_size_mismatch"]:
        lines.append("  ERROR: base and head image sizes differ")
    if res["unmapped_base"]:
        lines.append(f"  ERROR: {len(res['unmapped_base'])} base symbol(s) missing from head map (never silently skipped):")
        for b_sym, b_va, exp_h in res["unmapped_base"][:20]:
            lines.append(f"    base {b_sym} @ 0x{b_va:08x} (expected head {exp_h})")
    if res["unmapped_head"]:
        lines.append(f"  ERROR: {len(res['unmapped_head'])} head symbol(s) unmapped from base (never silently skipped):")
        for h_sym, h_va in res["unmapped_head"][:20]:
            lines.append(f"    head {h_sym} @ 0x{h_va:08x}")
    for err in res["size_errors"]:
        lines.append(f"  ERROR (size): {err}")
    for err in res["overlap_errors"]:
        lines.append(f"  ERROR (overlap): {err}")
    for haz in res["pcrel_hazards"][:20]:
        lines.append(f"  ERROR (pc-relative): {haz}")
    if res["moved_details"]:
        for b_va, h_va, sz, b_sym, h_sym, src in res["moved_details"][:20]:
            lines.append(f"  moved: {b_sym} (0x{b_va:08x}) -> {h_sym} (0x{h_va:08x}) [{sz} B, {src}]")
        if len(res["moved_details"]) > 20:
            lines.append(f"  ... and {len(res['moved_details']) - 20} more moved symbols")
    if res["unexplained_diffs"]:
        lines.append(f"  ERROR: {len(res['unexplained_diffs'])} unexplained residual byte(s) outside checksum:")
        for off, va, pb, hb, sym in res["unexplained_diffs"][:40]:
            lines.append(f"    off=0x{off:06x} (VA 0x{va:08x}): pred=0x{pb:02x} head=0x{hb:02x}  in {sym}")
        if len(res["unexplained_diffs"]) > 40:
            lines.append(f"    ... and {len(res['unexplained_diffs']) - 40} more unexplained bytes")
    return "\n".join(lines)


# ---------------------------------------------------------------- self-tests

def _run_self_tests() -> int:
    """7 synthetic tests covering all 4 verification caveats + canonical anchor parsing."""
    base_va = 0x10000000

    def make_blank(sz=0x400):
        return bytearray(b"\x00" * sz)

    def set_cksum(buf):
        buf[0xFC:0x100] = struct.pack(">I", (-sum(buf[i] for i in range(len(buf)) if i not in MAIN_CHECKSUM_OFFSETS)) & 0xFFFFFFFF)

    # Test 1: Pure rename + 2 swapped 4-byte functions + absolute vtable & ldi:32 refs + checksum -> PASS
    b1 = make_blank()
    # Two stubs at 0x10000200 (fn_a: ldi:8 #1, r4; ret = 0xC014 0x9720) and 0x10000204 (fn_b: ldi:8 #2, r4; ret)
    b1[0x200:0x204] = b"\xc0\x14\x97\x20"
    b1[0x204:0x208] = b"\xc0\x24\x97\x20"
    # Vtable at 0x10000300 with absolute pointers to both
    b1[0x300:0x308] = struct.pack(">II", 0x10000200, 0x10000204)
    # Caller at 0x10000180 with ldi:32 #0x10000200, r12; call @r12
    b1[0x180:0x188] = b"\x9f\x8c" + struct.pack(">I", 0x10000200) + b"\x97\x1c"
    set_cksum(b1)

    h1 = bytearray(b1)
    # Swap the two stubs because _fn_a was renamed to _fn_z_renamed
    h1[0x200:0x204] = b"\xc0\x24\x97\x20"
    h1[0x204:0x208] = b"\xc0\x14\x97\x20"
    h1[0x300:0x308] = struct.pack(">II", 0x10000204, 0x10000200)
    h1[0x180:0x188] = b"\x9f\x8c" + struct.pack(">I", 0x10000204) + b"\x97\x1c"
    h1[0xFC:0x100] = b"\x12\x34\x56\x78"  # checksum updated

    m_base = {"_caller": 0x10000180, "_fn_a": 0x10000200, "_fn_b": 0x10000204, "_end_mark": 0x10000208}
    m_head = {"_caller": 0x10000180, "_fn_b": 0x10000200, "_fn_z_renamed": 0x10000204, "_end_mark": 0x10000208}
    ren1 = {"_fn_a": "_fn_z_renamed"}
    r1 = check_rename_reorder(bytes(b1), bytes(h1), m_base, m_head, ren1)
    assert r1["passed"] and r1["moved_count"] == 2 and r1["refs_rewritten"] == 3 and len(r1["checksum_diffs"]) > 0, r1

    # Test 2: Real code change (1 byte mutated in _fn_z_renamed) -> FAIL with containing symbol
    h2 = bytearray(h1)
    h2[0x205] ^= 0x10  # real immediate/opcode bug inside _fn_z_renamed
    r2 = check_rename_reorder(bytes(b1), bytes(h2), m_base, m_head, ren1)
    assert not r2["passed"] and len(r2["unexplained_diffs"]) == 1, r2
    assert r2["unexplained_diffs"][0][0] == 0x205 and "_fn_z_renamed" in r2["unexplained_diffs"][0][4], r2

    # Test 3: External PC-relative `call` to a moved symbol -> FAIL (refuse!)
    b3 = bytearray(b1)
    # At 0x10000190: PC-relative call to 0x10000200 -> disp = (0x200 - 0x192) / 2 = 0x37 -> opcode 0xD037
    b3[0x190:0x192] = struct.pack(">H", 0xD000 | 0x37)
    h3 = bytearray(h1)
    h3[0x190:0x192] = struct.pack(">H", 0xD000 | 0x39)  # PC-rel call updated to 0x204
    r3 = check_rename_reorder(bytes(b3), bytes(h3), m_base, m_head, ren1)
    assert not r3["passed"] and len(r3["pcrel_hazards"]) == 1 and "External PC-relative call" in r3["pcrel_hazards"][0], r3

    # Test 4: PC-relative `call` INSIDE a moved block targeting an external symbol -> FAIL (refuse!)
    b4 = make_blank()
    # _fn_a at 0x200 calls _caller at 0x180 via PC-rel call: disp = (0x180 - 0x202) / 2 = -0x41 -> 0x7BF -> 0xD7BF
    b4[0x200:0x204] = struct.pack(">H", 0xD000 | ((-0x41) & 0x7FF)) + b"\x97\x20"
    b4[0x204:0x208] = b"\xc0\x24\x97\x20"
    h4 = bytearray(b4)
    h4[0x200:0x204] = b"\xc0\x24\x97\x20"
    h4[0x204:0x208] = struct.pack(">H", 0xD000 | ((-0x43) & 0x7FF)) + b"\x97\x20"
    r4 = check_rename_reorder(bytes(b4), bytes(h4), m_base, m_head, ren1)
    assert not r4["passed"] and len(r4["pcrel_hazards"]) == 1 and "inside moved _fn_a" in r4["pcrel_hazards"][0], r4

    # Test 5: Unmapped moved symbol (anchor rename missing) -> FAIL (never silently skip!)
    r5 = check_rename_reorder(bytes(b1), bytes(h1), m_base, m_head, {})  # empty renames!
    assert not r5["passed"] and len(r5["unmapped_base"]) == 1 and len(r5["unmapped_head"]) == 1, r5

    # Test 6: Slot size mismatch (head slot grew by 8 bytes of real code) -> FAIL
    m_head6 = {"_caller": 0x10000180, "_fn_b": 0x10000200, "_fn_z_renamed": 0x10000204, "_end_mark": 0x10000210}
    h6 = bytearray(h1)
    h6[0x208:0x210] = b"\xc0\x34\x97\x20\xc0\x44\x97\x20"
    r6 = check_rename_reorder(bytes(b1), bytes(h6), m_base, m_head6, ren1)
    assert not r6["passed"] and len(r6["size_errors"]) >= 1 and any("_fn_a->_fn_z_renamed" in e for e in r6["size_errors"]), r6

    # Test 7: Position-independent internal `bra` inside moved block + absolute ref inside moved block
    #         to another moved symbol + multi-line (>20 line) @k10d docblock anchor parser -> PASS!
    b7 = make_blank()
    # _fn_a at 0x200 (12 B): bra +2 (0xE001 -> 0x204); nop (0x9FA0); ldi:32 #0x1000020c, r12; ret
    b7[0x200:0x20C] = b"\xe0\x01\x9f\xa0\x9f\x8c" + struct.pack(">I", 0x1000020C) + b"\x97\x20"
    # _fn_b at 0x20C (12 B): ldi:32 #0x10000200, r12; nop; nop; ret
    b7[0x20C:0x218] = b"\x9f\x8c" + struct.pack(">I", 0x10000200) + b"\x9f\xa0\x9f\xa0\x97\x20"
    h7 = bytearray(b7)
    # Swap _fn_a (now _fn_z at 0x20C) and _fn_b (at 0x200), updating internal ldi:32 pointers!
    h7[0x200:0x20C] = b"\x9f\x8c" + struct.pack(">I", 0x1000020C) + b"\x9f\xa0\x9f\xa0\x97\x20"
    h7[0x20C:0x218] = b"\xe0\x01\x9f\xa0\x9f\x8c" + struct.pack(">I", 0x10000200) + b"\x97\x20"
    m_base7 = {"_fn_a": 0x10000200, "_fn_b": 0x1000020C, "_end_mark": 0x10000218}
    m_head7 = {"_fn_b": 0x10000200, "_fn_z": 0x1000020C, "_end_mark": 0x10000218}
    # Verify canonical long-docblock (>20 lines) anchor parser finds the rename!
    long_doc = "\n".join(f" * line {k}" for k in range(25))
    c_base = f"/* @k10d FUN_10000200 @ 0x10000200\n{long_doc}\n * @end */\nint fn_a(void) {{ return 1; }}\n"
    c_head = f"/* @k10d FUN_10000200 @ 0x10000200\n{long_doc}\n * @end */\nint fn_z(void) {{ return 1; }}\n"
    ren7 = build_rename_map_from_texts({"cpu/src/x.c": c_base}, {"cpu/src/x.c": c_head})
    assert ren7 == {"_fn_a": "_fn_z"}, ren7
    r7 = check_rename_reorder(bytes(b7), bytes(h7), m_base7, m_head7, ren7)
    assert r7["passed"] and r7["moved_count"] == 2 and r7["refs_rewritten"] == 2, r7

    print("check_rename_reorder: self-test PASS (7/7 cases)")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--self-test", action="store_true", help="Run built-in synthetic unit tests")
    ap.add_argument("--repo", default=".", help="Git repository root for @k10d rename extraction")
    ap.add_argument("--base", help="Base git ref/SHA")
    ap.add_argument("--head", help="Head git ref/SHA")
    ap.add_argument("--base-bin", help="Base main-CPU candidate_inplace.BIN")
    ap.add_argument("--base-map", help="Base candidate_inplace.map")
    ap.add_argument("--head-bin", help="Head main-CPU candidate_inplace.BIN")
    ap.add_argument("--head-map", help="Head candidate_inplace.map")
    ap.add_argument("--base-elf", default=None, help="Optional base inplace.elf for exact st_size")
    ap.add_argument("--head-elf", default=None, help="Optional head inplace.elf for exact st_size")
    ap.add_argument("--nm", default=None, help="Optional path to fr30-elf-nm")
    args = ap.parse_args()

    if args.self_test:
        sys.exit(_run_self_tests())

    missing = [
        flag for flag, val in (
            ("--base", args.base), ("--head", args.head),
            ("--base-bin", args.base_bin), ("--base-map", args.base_map),
            ("--head-bin", args.head_bin), ("--head-map", args.head_map),
        ) if not val
    ]
    if missing:
        ap.error(f"Missing required arguments: {', '.join(missing)}")

    renames = build_rename_map_from_git(args.repo, args.base, args.head)
    base_map = parse_map_file(args.base_map)
    head_map = parse_map_file(args.head_map)
    base_img = open(args.base_bin, "rb").read()
    head_img = open(args.head_bin, "rb").read()
    base_sizes = parse_elf_sizes(args.base_elf, args.nm) if args.base_elf else None
    head_sizes = parse_elf_sizes(args.head_elf, args.nm) if args.head_elf else None

    res = check_rename_reorder(
        base_img, head_img, base_map, head_map, renames,
        base_sizes=base_sizes, head_sizes=head_sizes,
    )
    print(format_report(res))
    sys.exit(0 if res["passed"] else 1)


if __name__ == "__main__":
    main()
