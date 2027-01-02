#!/usr/bin/env python3
"""
Pentax K10D NuCORE NDX-2240 Timing Generator (TG) 16-bit Sequencer
Bit-Exact Disassembler, Two-Pass Symbolic Assembler, and Static CCD Clock Verifier.

Stock ROM banks in FWDC162B.BIN (exact counts verified from FR30 disassembly of
apex_write_pattern_values_to_object @ 0x10412294 / 0x10412322 / 0x104123d6):
  - Bank A  (0x1000..0x116a): 363 words (0x16b) @ ROM 0x1059b76c
  - Bank B0 (0x1200..0x138e): 399 words (0x18f) @ ROM 0x1059b2b8 (field_0xc2 == 0)
  - Bank B1 (0x1200..0x1320): 289 words (0x121) @ ROM 0x1059ba42 (field_0xc2 != 0, Body #1)

Total stock microcode: 1,051 16-bit words (100% round-trip verified).
"""

from __future__ import annotations

import argparse
import os
import re
import struct
import sys
from typing import Dict, List, Optional, Set, Tuple

DEFAULT_ROM = "/home/memorai/k10d-re/FWDC162B.BIN"

STOCK_BANKS: Dict[str, Tuple[int, int, int]] = {
    # name: (rom_va, word_count, sram_base)
    "A":  (0x1059B76C, 363, 0x1000),
    "B0": (0x1059B2B8, 399, 0x1200),
    "B1": (0x1059BA42, 289, 0x1200),
}

# Friendly aliases for TG waveform / timing registers (OUT rXX, A)
REG_NAME_TO_ID: Dict[str, int] = {
    "v1_rise":  0x40, "v1_fall":  0x41,
    "v2_rise":  0x42, "v2_fall":  0x43,
    "v_period": 0x4C, "h_period": 0x4E,
    "v3_rise":  0x50, "v3_fall":  0x51,
    "v4_rise":  0x52, "v4_fall":  0x53,
    "v_ctrl":   0x5C, "v_span":   0x5F,
}
REG_ID_TO_COMMENT: Dict[int, str] = {
    0x40: "V1 rise",  0x41: "V1 fall",
    0x42: "V2 rise",  0x43: "V2 fall",
    0x4C: "V period", 0x4E: "H period",
    0x50: "V3 rise",  0x51: "V3 fall",
    0x52: "V4 rise",  0x53: "V4 fall",
    0x5C: "V ctrl",   0x5F: "V span/div",
}

CTL_MISC_WORDS: Set[int] = {0x0D2C, 0x0F32, 0x8E0C, 0x9003}


def parse_int(tok: str) -> int:
    tok = tok.strip()
    return int(tok, 0)


def target_of(word: int) -> Optional[Tuple[str, int]]:
    """Return (kind, addr9) if word encodes a 9-bit PC target."""
    hi = word & 0xFE00
    if hi == 0x0400:
        return ("JMP", word & 0x1FF)
    if hi == 0x0600:
        return ("CALL", word & 0x1FF)
    if hi == 0x2600:
        return ("WAIT_A", word & 0x1FF)
    if hi == 0x2800:
        return ("DJNZ", word & 0x1FF)
    if hi == 0x2A00:
        return ("BR_SYNC", word & 0x1FF)
    if hi == 0x2C00:
        return ("BR_LINE", word & 0x1FF)
    if hi == 0x2E00:
        return ("BR_END", word & 0x1FF)
    if 0x4000 <= word <= 0x4DFF:
        return ("BR_MODE", word & 0x1FF)
    return None


def disasm_word(pc: int, w: int, labels: Dict[int, str], annotate: bool = True) -> str:
    def lbl(addr: int) -> str:
        return labels.get(addr, f"0x{addr:03x}")

    if w == 0x0000:
        return "NOP"
    if w == 0x0010:
        return "HALT"
    if w == 0x0018:
        return "OP_0018"
    if w == 0x0020:
        return "RET"
    if 0x0008 <= w <= 0x000F:
        idx = w - 8
        c = f"  ; SPI 0x{0x1402 + idx:04x}" if annotate else ""
        return f"LD_EXT ext[{idx}]{c}"
    if 0x0040 <= w <= 0x005F:
        note = REG_ID_TO_COMMENT.get(w)
        c = f"  ; {note}" if (annotate and note) else ""
        return f"OUT r{w:02x}, A{c}"
    if 0x0080 <= w <= 0x00FF:
        return f"WAIT {w - 0x80}"
    if w == 0x0243:
        return "MOV C0, A"
    if w == 0x02A3:
        return "MOV PORT_A, A"
    if w == 0x02B3:
        return "MOV PORT_B, A"
    if (w & 0xFF0F) == 0x0303:
        return f"MOV cfg[{(w >> 4) & 0xF}], A"
    if (w & 0xFE00) == 0x0400:
        return f"JMP {lbl(w & 0x1FF)}"
    if (w & 0xFE00) == 0x0600:
        return f"CALL {lbl(w & 0x1FF)}"
    if (w & 0xFF00) == 0x0900:
        imm = w & 0xFF
        c = f"  ; {imm}" if annotate else ""
        return f"LD_C0 0x{imm:02x}{c}"
    if (w & 0xFF00) == 0x0A00:
        return f"EVT 0x{w & 0xFF:02x}"
    if (w & 0xFF00) == 0x0B00:
        return f"CTL_B 0x{w & 0xFF:02x}"
    if (w & 0xFF00) == 0x0C00:
        return f"CTL_C 0x{w & 0xFF:02x}"
    if w in CTL_MISC_WORDS:
        return f"CTL_MISC 0x{w:04x}"
    if (w & 0xFF00) == 0x1400:
        return f"PIN_OP14 0x{w & 0xFF:02x}, A"
    if (w & 0xFF00) == 0x1500:
        return f"PIN_OP15 0x{w & 0xFF:02x}"
    if (w & 0xFF00) == 0x1800:
        return f"PIN_SET 0x{w & 0xFF:02x}, A"
    if (w & 0xFF00) == 0x1900:
        return f"PULSE 0x{w & 0xFF:02x}"
    if (w & 0xFF00) == 0x1C00:
        return f"PIN_CLR 0x{w & 0xFF:02x}, A"
    if (w & 0xFE00) == 0x2600:
        t = w & 0x1FF
        return "WAIT_A" if t == pc else f"WAIT_A {lbl(t)}"
    if (w & 0xFE00) == 0x2800:
        return f"DJNZ {lbl(w & 0x1FF)}"
    if (w & 0xFE00) == 0x2A00:
        return f"BR_SYNC {lbl(w & 0x1FF)}"
    if (w & 0xFE00) == 0x2C00:
        return f"BR_LINE {lbl(w & 0x1FF)}"
    if (w & 0xFE00) == 0x2E00:
        return f"BR_END {lbl(w & 0x1FF)}"
    if 0x4000 <= w <= 0x4DFF:
        sel = w >> 9
        return f"BR_MODE 0x{sel:02x}, {lbl(w & 0x1FF)}"
    if (w & 0xF000) == 0xB000:
        imm = w & 0xFFF
        c = f"  ; {imm}" if annotate else ""
        return f"LDI 0x{imm:03x}{c}"
    if w == 0xC200:
        return "WAIT_SYNC_C2"
    if w == 0xC400:
        return "WAIT_SYNC_C4"
    return f".word 0x{w:04x}"


def disasm_bank(
    words: List[int],
    bank_name: str = "B1",
    sram_base: int = 0x1200,
    custom_labels: Optional[Dict[int, str]] = None,
    annotate: bool = True,
) -> str:
    # Collect all non-self branch/call targets as symbolic labels
    targets: Set[int] = set()
    call_targets: Set[int] = set()
    for pc, w in enumerate(words):
        t = target_of(w)
        if t is None:
            continue
        kind, addr = t
        if kind == "WAIT_A" and addr == pc:
            continue
        if 0 <= addr < len(words):
            targets.add(addr)
            if kind == "CALL":
                call_targets.add(addr)

    labels: Dict[int, str] = {}
    for addr in sorted(targets):
        if custom_labels and addr in custom_labels:
            labels[addr] = custom_labels[addr]
        elif addr in call_targets:
            labels[addr] = f"sub_{addr:03x}"
        else:
            labels[addr] = f"L_{addr:03x}"
    if custom_labels:
        for addr, name in custom_labels.items():
            if 0 <= addr < len(words):
                labels[addr] = name

    lines: List[str] = [
        f"; NuCORE NDX-2240 TG Microcode - Bank {bank_name} "
        f"({len(words)} words, SRAM 0x{sram_base:04x}..0x{sram_base + len(words) - 1:04x})",
        f".bank {bank_name}",
        "",
    ]
    for pc, w in enumerate(words):
        if pc in labels:
            lines.append(f"{labels[pc]}:")
        ins = disasm_word(pc, w, labels, annotate=annotate)
        if annotate:
            lines.append(f"    {ins:<34s} ; 0x{pc:03x}: {w:04x}")
        else:
            lines.append(f"    {ins}")
    lines.append("")
    return "\n".join(lines)


def _strip_comment(line: str) -> str:
    for sep in (";", "#", "//"):
        idx = line.find(sep)
        if idx >= 0:
            line = line[:idx]
    return line.strip()


def assemble(text: str) -> Tuple[List[int], Dict[str, int], str]:
    """Two-pass assembler. Returns (words, labels_by_name, bank_name)."""
    bank_name = "B1"
    # Pass 1: parse labels and instruction tuples
    labels: Dict[str, int] = {}
    parsed: List[Tuple[int, int, str]] = []  # (line_no, pc, stmt)
    pc = 0

    for line_no, raw in enumerate(text.splitlines(), 1):
        s = _strip_comment(raw)
        if not s:
            continue
        # Handle one or more leading labels on the same line
        while True:
            m = re.match(r"^([A-Za-z_][A-Za-z0-9_]*)\s*:(.*)$", s)
            if not m:
                break
            lname = m.group(1)
            if lname in labels:
                raise ValueError(f"line {line_no}: duplicate label '{lname}'")
            labels[lname] = pc
            s = m.group(2).strip()
            if not s:
                break
        if not s:
            continue
        if s.lower().startswith(".bank "):
            bank_name = s.split(None, 1)[1].strip()
            continue
        if s.lower().startswith(".org "):
            new_pc = parse_int(s.split(None, 1)[1])
            if new_pc < pc or new_pc > 512:
                raise ValueError(f"line {line_no}: invalid .org 0x{new_pc:x} (current pc=0x{pc:x})")
            while pc < new_pc:
                parsed.append((line_no, pc, "NOP"))
                pc += 1
            continue
        if s.lower().startswith(".equ ") or s.lower().startswith(".const "):
            parts = s.split(None, 2)
            if len(parts) != 3:
                raise ValueError(f"line {line_no}: expected '.equ NAME VALUE'")
            name = parts[1].rstrip(",")
            val = parse_int(parts[2])
            labels[name] = val
            continue
        parsed.append((line_no, pc, s))
        pc += 1

    if pc > 512:
        raise ValueError(f"program too large: {pc} words (max 512 for one 0x200-word bank)")

    def resolve_addr9(tok: str, line_no: int) -> int:
        tok = tok.strip()
        if tok in labels:
            val = labels[tok]
        else:
            try:
                val = parse_int(tok)
            except ValueError as exc:
                raise ValueError(f"line {line_no}: unknown label/address '{tok}'") from exc
        if not (0 <= val <= 0x1FF):
            raise ValueError(f"line {line_no}: target 0x{val:x} out of 9-bit range 0..0x1ff")
        return val

    def resolve_imm(tok: str, lo: int, hi: int, line_no: int) -> int:
        tok = tok.strip()
        if tok in labels:
            val = labels[tok]
        else:
            val = parse_int(tok)
        if not (lo <= val <= hi):
            raise ValueError(f"line {line_no}: immediate {val} out of range [{lo}..{hi}]")
        return val

    # Pass 2: encode every instruction
    words: List[int] = []
    for line_no, cur_pc, stmt in parsed:
        parts = stmt.split(None, 1)
        op = parts[0].upper()
        arg = parts[1].strip() if len(parts) > 1 else ""

        if op == ".WORD":
            w = resolve_imm(arg, 0, 0xFFFF, line_no)
        elif op == "NOP":
            w = 0x0000
        elif op == "HALT":
            w = 0x0010
        elif op == "OP_0018":
            w = 0x0018
        elif op == "RET":
            w = 0x0020
        elif op == "WAIT_SYNC_C2":
            w = 0xC200
        elif op == "WAIT_SYNC_C4":
            w = 0xC400
        elif op == "LD_EXT":
            m = re.match(r"^ext\[(\d+)\]$", arg, re.IGNORECASE)
            if m:
                idx = int(m.group(1))
                if not (0 <= idx <= 7):
                    raise ValueError(f"line {line_no}: ext[{idx}] out of 0..7")
                w = 0x0008 + idx
            else:
                w = resolve_imm(arg, 1, 0x1F, line_no)
        elif op == "OUT":
            args = [a.strip() for a in arg.split(",")]
            if len(args) != 2 or args[1].upper() != "A":
                raise ValueError(f"line {line_no}: expected 'OUT rXX, A'")
            r = args[0].lower()
            if r in REG_NAME_TO_ID:
                rid = REG_NAME_TO_ID[r]
            elif r.startswith("r"):
                rid = int(r[1:], 16)
            else:
                rid = parse_int(r)
            if not (0x40 <= rid <= 0x5F):
                raise ValueError(f"line {line_no}: OUT reg 0x{rid:x} out of 0x40..0x5f")
            w = rid
        elif op == "WAIT":
            n = resolve_imm(arg, 0, 127, line_no)
            w = 0x0080 + n
        elif op == "MOV":
            args = [a.strip() for a in arg.split(",")]
            if len(args) != 2 or args[1].upper() != "A":
                raise ValueError(f"line {line_no}: expected 'MOV <dst>, A'")
            dst = args[0].upper()
            if dst == "C0":
                w = 0x0243
            elif dst == "PORT_A":
                w = 0x02A3
            elif dst == "PORT_B":
                w = 0x02B3
            else:
                m = re.match(r"^CFG\[(\d+)\]$", dst)
                if not m:
                    raise ValueError(f"line {line_no}: unknown MOV destination '{args[0]}'")
                idx = int(m.group(1))
                if not (0 <= idx <= 15):
                    raise ValueError(f"line {line_no}: cfg[{idx}] out of 0..15")
                w = 0x0303 | (idx << 4)
        elif op == "JMP":
            w = 0x0400 | resolve_addr9(arg, line_no)
        elif op == "CALL":
            w = 0x0600 | resolve_addr9(arg, line_no)
        elif op == "LD_C0":
            w = 0x0900 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "EVT":
            w = 0x0A00 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "CTL_B":
            w = 0x0B00 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "CTL_C":
            w = 0x0C00 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "CTL_MISC":
            w = resolve_imm(arg, 0, 0xFFFF, line_no)
            if w not in CTL_MISC_WORDS:
                raise ValueError(f"line {line_no}: unexpected CTL_MISC 0x{w:04x}; use .word")
        elif op in ("PIN_OP14", "PIN_SET", "PIN_CLR"):
            args = [a.strip() for a in arg.split(",")]
            if len(args) != 2 or args[1].upper() != "A":
                raise ValueError(f"line {line_no}: expected '{op} 0xXX, A'")
            port = resolve_imm(args[0], 0, 0xFF, line_no)
            prefix = {"PIN_OP14": 0x1400, "PIN_SET": 0x1800, "PIN_CLR": 0x1C00}[op]
            w = prefix | port
        elif op == "PIN_OP15":
            w = 0x1500 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "PULSE":
            w = 0x1900 | resolve_imm(arg, 0, 0xFF, line_no)
        elif op == "WAIT_A":
            target = cur_pc if not arg else resolve_addr9(arg, line_no)
            w = 0x2600 | target
        elif op == "DJNZ":
            w = 0x2800 | resolve_addr9(arg, line_no)
        elif op == "BR_SYNC":
            w = 0x2A00 | resolve_addr9(arg, line_no)
        elif op == "BR_LINE":
            w = 0x2C00 | resolve_addr9(arg, line_no)
        elif op == "BR_END":
            w = 0x2E00 | resolve_addr9(arg, line_no)
        elif op == "BR_MODE":
            args = [a.strip() for a in arg.split(",")]
            if len(args) != 2:
                raise ValueError(f"line {line_no}: expected 'BR_MODE 0xSEL, target'")
            sel = resolve_imm(args[0], 0x20, 0x26, line_no)
            target = resolve_addr9(args[1], line_no)
            w = (sel << 9) | target
        elif op == "LDI":
            w = 0xB000 | resolve_imm(arg, 0, 0xFFF, line_no)
        else:
            raise ValueError(f"line {line_no}: unknown mnemonic '{op}' in '{stmt}'")

        words.append(w)

    return words, labels, bank_name


def verify_safety(words: List[int], bank_name: str = "B1") -> Tuple[List[str], List[str], Dict[str, object]]:
    """
    Static CCD clock & control-flow safety verifier.
    Returns (errors, warnings, summary_dict).
    """
    errors: List[str] = []
    warnings: List[str] = []
    n = len(words)

    if n == 0:
        errors.append("empty program")
        return errors, warnings, {}
    if n > 512:
        errors.append(f"program length {n} exceeds 512-word bank SRAM limit")

    call_targets: Set[int] = set()
    halts = 0
    rets = 0

    # Track LDI -> OUT waveform edge blocks (V1..V4 rise/fall & V-period r4c)
    last_a: Optional[int] = None
    v_regs: Dict[int, int] = {}
    v_blocks_checked = 0
    h_periods: List[Tuple[int, int]] = []
    c0_loads: List[Tuple[int, int]] = []

    for pc, w in enumerate(words):
        t = target_of(w)
        if t is not None:
            kind, addr = t
            if addr >= n:
                errors.append(f"0x{pc:03x}: {kind} target 0x{addr:03x} out of program bounds (len=0x{n:03x})")
            if kind == "WAIT_A" and addr != pc:
                errors.append(f"0x{pc:03x}: WAIT_A target 0x{addr:03x} != self PC 0x{pc:03x}")
            if kind == "CALL":
                call_targets.add(addr)

        if w == 0x0010:
            halts += 1
        elif w == 0x0020:
            rets += 1

        if (w & 0xF000) == 0xB000:
            last_a = w & 0xFFF
        elif 0x0040 <= w <= 0x005F:
            if last_a is not None:
                if w in (0x40, 0x41, 0x42, 0x43, 0x50, 0x51, 0x52, 0x53, 0x4C):
                    v_regs[w] = last_a
                    if w == 0x4C:
                        # Validate completed V1..V4 waveform setup block!
                        period = last_a
                        if period < 100:
                            errors.append(f"0x{pc:03x}: V-period r4c={period} < 100 clocks (unsafe CCD V-slew!)")
                        elif period < 156:
                            warnings.append(f"0x{pc:03x}: V-period r4c={period} < 156 (faster than stock B0 fast-flush)")
                        for name, r_rise, r_fall in (
                            ("V1", 0x40, 0x41),
                            ("V2", 0x42, 0x43),
                            ("V3", 0x50, 0x51),
                            ("V4", 0x52, 0x53),
                        ):
                            if r_rise in v_regs and r_fall in v_regs:
                                rise, fall = v_regs[r_rise], v_regs[r_fall]
                                if not (0 <= rise < fall < period):
                                    errors.append(
                                        f"0x{pc:03x}: {name} edges ({rise}..{fall}) invalid for period {period}"
                                    )
                                elif (fall - rise) < 39:
                                    warnings.append(
                                        f"0x{pc:03x}: {name} pulse width {fall - rise} < 39 (narrower than stock B0 min)"
                                    )
                        v_blocks_checked += 1
                        v_regs.clear()
                elif w == 0x4E:
                    h_periods.append((pc, last_a))
                    if last_a < 128:
                        warnings.append(f"0x{pc:03x}: very short H-period r4e={last_a}")
        elif w == 0x0243 and last_a is not None:
            c0_loads.append((pc, last_a))
        elif (w & 0xFF00) == 0x0900:
            c0_loads.append((pc, w & 0xFF))
        elif w not in (0x0000,):
            # Any non-LDI/non-NOP instruction invalidates simple last_a tracking
            if not (0x0040 <= w <= 0x005F):
                last_a = None

    # Verify every CALL target can reach a RET before hitting end of bank
    for ct in sorted(call_targets):
        found_ret = False
        for p in range(ct, n):
            if words[p] == 0x0020:
                found_ret = True
                break
        if not found_ret:
            errors.append(f"CALL target 0x{ct:03x} has no following RET (0x0020)")

    is_bank_b = bank_name.upper().startswith("B")
    if is_bank_b and halts == 0:
        errors.append("Bank B program has no HALT (0x0010) instruction")

    summary = {
        "bank": bank_name,
        "words": n,
        "halts": halts,
        "rets": rets,
        "call_targets": [f"0x{c:03x}" for c in sorted(call_targets)],
        "v_waveform_blocks": v_blocks_checked,
        "h_periods": [(f"0x{p:03x}", v) for p, v in h_periods],
        "c0_loads": [(f"0x{p:03x}", v) for p, v in c0_loads],
    }
    return errors, warnings, summary


def load_stock_bank(rom_path: str, bank_name: str) -> Tuple[List[int], int]:
    key = bank_name.upper()
    if key not in STOCK_BANKS:
        raise ValueError(f"unknown bank '{bank_name}' (choose from {list(STOCK_BANKS.keys())})")
    rom_va, count, sram_base = STOCK_BANKS[key]
    off = rom_va - 0x10000000
    with open(rom_path, "rb") as f:
        f.seek(off)
        raw = f.read(count * 2)
    if len(raw) != count * 2:
        raise RuntimeError(f"short read from {rom_path} at 0x{off:x}")
    words = list(struct.unpack(f">{count}H", raw))
    return words, sram_base


def emit_c_header(words: List[int], sym_name: str, bank_name: str, out_path: str) -> None:
    guard = re.sub(r"[^A-Za-z0-9_]", "_", os.path.basename(out_path)).upper()
    lines = [
        f"/* Auto-generated by scripts/nucore_tg_asm.py — Bank {bank_name} ({len(words)} words) */",
        f"#ifndef {guard}",
        f"#define {guard}",
        "#include <stdint.h>",
        f"#define {sym_name.upper()}_WORDS {len(words)}U",
        f"static const uint16_t {sym_name}[{len(words)}] = {{",
    ]
    for i in range(0, len(words), 8):
        chunk = ", ".join(f"0x{w:04x}U" for w in words[i:i + 8])
        lines.append(f"    {chunk},")
    lines.append("};")
    lines.append(f"#endif /* {guard} */")
    lines.append("")
    with open(out_path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))


def cmd_self_test(rom_path: str) -> int:
    total_words = 0
    for name in ("A", "B0", "B1"):
        orig, sram_base = load_stock_bank(rom_path, name)
        src = disasm_bank(orig, bank_name=name, sram_base=sram_base)
        rebuilt, _, rbank = assemble(src)
        if rebuilt != orig:
            diffs = [(i, orig[i], rebuilt[i]) for i in range(min(len(orig), len(rebuilt))) if orig[i] != rebuilt[i]]
            print(f"FAIL Bank {name}: len {len(orig)} vs {len(rebuilt)}, first diffs: {diffs[:8]}", file=sys.stderr)
            return 1
        errs, warns, summary = verify_safety(rebuilt, bank_name=rbank)
        if errs:
            print(f"FAIL Bank {name} safety: {errs}", file=sys.stderr)
            return 1
        total_words += len(orig)
        print(
            f"PASS Bank {name:2s}: {len(orig):3d}/{len(orig):3d} words bit-exact round-trip | "
            f"V-blocks={summary['v_waveform_blocks']} calls={len(summary['call_targets'])} "
            f"halts={summary['halts']} warns={len(warns)}"
        )
    print(f"ALL STOCK BANKS VERIFIED: {total_words}/{total_words} words 100% bit-exact.")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="NuCORE NDX-2240 TG 16-bit disassembler/assembler")
    sub = ap.add_subparsers(dest="cmd", required=True)

    p_st = sub.add_parser("self-test", help="Round-trip test all 3 stock ROM banks (1,051 words)")
    p_st.add_argument("--rom", default=DEFAULT_ROM)

    p_dis = sub.add_parser("disasm", help="Disassemble a stock ROM bank or raw big-endian .bin")
    p_dis.add_argument("--rom", default=DEFAULT_ROM)
    p_dis.add_argument("--bank", default="B1", help="Stock bank: A, B0, or B1")
    p_dis.add_argument("--bin", dest="bin_path", default=None, help="Raw big-endian 16-bit word binary")
    p_dis.add_argument("--no-annotate", action="store_true")
    p_dis.add_argument("-o", "--output", default=None)

    p_asm = sub.add_parser("asm", help="Assemble a .tg source file to big-endian .bin and/or C header")
    p_asm.add_argument("source", help="Input .tg assembly file")
    p_asm.add_argument("-o", "--output", default=None, help="Output big-endian 16-bit .bin file")
    p_asm.add_argument("--c-header", default=None, help="Optional C header output")
    p_asm.add_argument("--c-sym", default="g_tg_microcode", help="C array symbol name")
    p_asm.add_argument("--verify", action="store_true", help="Run static CCD clock safety checker")
    p_asm.add_argument("--hex", action="store_true", help="Print hex word dump")

    args = ap.parse_args()

    if args.cmd == "self-test":
        return cmd_self_test(args.rom)

    if args.cmd == "disasm":
        if args.bin_path:
            raw = open(args.bin_path, "rb").read()
            if len(raw) % 2 != 0:
                print("ERROR: binary size must be a multiple of 2 bytes", file=sys.stderr)
                return 1
            words = list(struct.unpack(f">{len(raw) // 2}H", raw))
            sram_base = 0x1000 if args.bank.upper() == "A" else 0x1200
        else:
            words, sram_base = load_stock_bank(args.rom, args.bank)
        text = disasm_bank(words, bank_name=args.bank.upper(), sram_base=sram_base, annotate=not args.no_annotate)
        if args.output:
            with open(args.output, "w", encoding="utf-8") as f:
                f.write(text)
            print(f"Wrote {len(words)} words disassembly -> {args.output}")
        else:
            sys.stdout.write(text)
        return 0

    if args.cmd == "asm":
        src = open(args.source, "r", encoding="utf-8").read()
        words, _, bank_name = assemble(src)
        errs, warns, summary = verify_safety(words, bank_name=bank_name)
        for wmsg in warns:
            print(f"WARN: {wmsg}", file=sys.stderr)
        if args.verify and errs:
            for emsg in errs:
                print(f"SAFETY ERROR: {emsg}", file=sys.stderr)
            return 1
        if args.output:
            raw = struct.pack(f">{len(words)}H", *words)
            with open(args.output, "wb") as f:
                f.write(raw)
        if args.c_header:
            emit_c_header(words, args.c_sym, bank_name, args.c_header)
        if args.hex:
            for i in range(0, len(words), 8):
                print(f"0x{i:03x}: " + " ".join(f"{w:04x}" for w in words[i:i + 8]))
        print(
            f"OK {args.source}: bank={bank_name} words={len(words)} "
            f"V-blocks={summary['v_waveform_blocks']} halts={summary['halts']} "
            f"errors={len(errs)} warns={len(warns)}"
        )
        return 0

    return 1


if __name__ == "__main__":
    sys.exit(main())
