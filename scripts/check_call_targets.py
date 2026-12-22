#!/usr/bin/env python3
"""check_call_targets.py -- HARD gate for binary-vs-stock direct call-target fidelity.

Catches wrong-call-target bugs (e.g. calling twai_sem_obj instead of
cls_105a2bf8_new in a constructor, or calling the wrong base/member destructor
in a cold destructor) that check_ptr_offsets / check_call_deref (which intersects
matched call targets) and QEMU (on cold paths) cannot detect.

Handles legitimate compiler transformations cleanly:
  1. GCC -Os same-TU inlining: if stock calls callee B (in the same TU) and
     candidate omits the direct call to B, B's own stock callees are unioned.
  2. GCC -fipa-icf same-TU identical-code tail-call folding: if candidate A
     tail-calls B in the same TU, B's stock callees are allowed.
  3. Local static helpers: candidate-only static helpers (not in stock symbol
     table) are recursively expanded (bounded to next symbol address); pure
     indirect-call static wrappers (e.g. vtable dispatch helpers) expand to empty.
  4. Libgcc / __trap_* SYSTRAP wrappers: excluded as compiler/ABI plumbing.

Modes:
  --files F1 [F2 ...]   Check all functions in the given C file(s).
  --git-changed [BASE]  Check all added/modified .c files under cpu/src/ vs BASE
                        (default HEAD~1; also includes unstaged/staged edits).
  --self-test           Run built-in bidirectional regression tests (modeled on
                        AsyncListenerSlot 002cb5cf8 BAD vs 97130afde GOOD +
                        same-TU -Os inlining + consolidated multi-func
                        #include-line-0 enumeration via k10d_headers).
"""
import argparse
import bisect
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
DEFAULT_STOCK = os.environ.get("FW131", "/home/memorai/k10d-re/FWDC162B.BIN")
LIBGCC_NAMES = {
    "__mulsi3", "__divsi3", "__udivsi3", "__modsi3", "__umodsi3",
    "__addsf3", "__subsf3", "__mulsf3", "__divsf3", "__adddf3", "__subdf3",
    "__muldf3", "__divdf3", "__floatsisf", "__floatsidf", "__fixsfsi",
    "__fixdfsi", "__extendsfdf2", "__truncdfsf2", "__cmpsf2", "__cmpdf2",
    "__eqsf2", "__nesf2", "__gtsf2", "__gesf2", "__ltsf2", "__lesf2",
    "__eqdf2", "__nedf2", "__gtdf2", "__gedf2", "__ltdf2", "__ledf2",
    "__ashldi3", "__ashrdi3", "__lshrdi3", "__muldi3", "__divdi3", "__udivdi3",
    "memcpy", "memset", "memmove", "memcmp", "strcpy", "strncpy", "strcmp",
    "strncmp", "strlen", "sprintf", "vsprintf", "snprintf", "vsnprintf",
    "k10d_sprintf", "format_value_into_buffer", "memcpy_bytes",
    # GNU soft-int/soft-float runtime helpers (FR30 has no unsigned-% insn;
    # GCC emits soft_uint_modulo etc. for % / / operations; stock Softune did
    # these with different sequences). These are codegen plumbing, not real
    # call targets. Absent from stock_functions.tsv + lib911_in_stock.tsv.
    "soft_uint_modulo", "soft_int_modulo", "soft_uint_divide", "soft_int_divide",
    "soft_mulsi3", "soft_divsi3", "soft_udivsi3", "soft_modsi3", "soft_umodsi3",
}


# GNU soft-int/soft-float runtime helpers (FR30 has no unsigned-% or FPU insns;
# GCC/softfloat_bridge.c emit soft_uint_modulo, soft_double_divide, soft_float_add,
# etc. for integer % / and IEEE-754 operations while stock Softune calls lib911
# routines already excluded symmetrically via lib911_stock_vas). Always dual-gated
# on `name not in name_to_stock` so any real stock function stays checkable.
_SOFT_HELPER_RE = re.compile(
    r"^(soft_(uint|int)_(modulo|divide)"
    r"|soft_u?(mod|div|mul)si3"
    r"|soft_(float|double)_(add|add_core|subtract|multiply|divide|compare|compare4|to_int|to_uint|to_float|to_double)"
    r"|soft_(int|uint)_to_(float|double)"
    r"|__float(un)?si(sf|df)"
    r"|__fix(uns)?(s|d)f(si|di)"
    r"|__(u?div|u?mod)(si|di)3)$"
)


def _is_soft_runtime_helper(name: str, name_to_stock: dict) -> bool:
    """Dual-gate: True iff `name` matches GNU soft-int/soft-float runtime helper
    family AND is absent from stock symbol tables (`name_to_stock`)."""
    return (name not in name_to_stock) and bool(_SOFT_HELPER_RE.match(name))


def _is_fr30_prologue(hi: int, lo: int) -> bool:
    """Return True if FR30 16-bit opcode (hi, lo) starts a standard function frame prologue:
    enter #u10 (0x0F), stm0/stm1 (0x8E/0x8F), or st rp, @-r15 (0x17 0x81)."""
    return (hi in (0x0F, 0x8E, 0x8F)) or (hi == 0x17 and lo == 0x81)


def _is_closed_tsv_end(data: bytes, sva: int, tsv_end: int, base: int = 0x10000000) -> bool:
    """Return True iff [sva, tsv_end] is a genuinely closed FR30 function body:
    ends with `ret` (0x97 0x20) or `ret:d` + 2B delay slot (0x9F 0x20 ..), AND
    contains no forward branch (0xE0..0xFF) jumping past tsv_end. Guards against
    Ghidra mid-function TSV truncations (e.g. svc_superimpose_all_on_test @
    0x1046ffca..0x1046fffd which falls through, or nv_settings_mgr_save_modules
    @ 0x10483a46..0x10483be7 which continues past a loop jmp:d)."""
    tsv_nxt = tsv_end + 1
    off = sva - base
    eoff = tsv_nxt - base
    if off < 0 or eoff <= off or eoff > len(data):
        return False
    ends_ret = (eoff - off >= 2 and data[eoff - 2] == 0x97 and data[eoff - 1] == 0x20)
    ends_retd = (eoff - off >= 4 and data[eoff - 4] == 0x9F and data[eoff - 3] == 0x20)
    if not (ends_ret or ends_retd):
        return False
    p = off
    while p + 2 <= eoff:
        hi, lo = data[p], data[p + 1]
        if hi == 0x9F and (lo & 0xF0) == 0x80 and p + 6 <= eoff:
            p += 6
        elif hi == 0x9B and p + 4 <= eoff:
            p += 4
        else:
            if hi >= 0xE0:
                disp = lo - 256 if (lo & 0x80) else lo
                tgt = (base + p + 2) + disp * 2
                if tgt >= tsv_nxt:
                    return False
            p += 2
    return True


def _extents_bounded(addrs: dict, boundary_vas: list, tsv_end_map: dict = None,
                     stock_bytes: bytes = None, base: int = 0x10000000) -> dict:
    """Compute each function's initial byte extent up to the next known stock
    symbol address in boundary_vas (C functions, cpu/gen/*.asm ISR stubs,
    lib911, and non-ghost stock_functions.tsv entries -- not C-only), and also
    capped by the function's own stock_functions.tsv inclusive end_va + 1 when
    verified closed by _is_closed_tsv_end (prevents overrunning past `ret` into
    uncatalogued orphan/switch bytes between functions without truncating
    mid-function TSV splits, while still composing with _extend_stock_extent)."""
    out = {}
    for n, v in addrs.items():
        idx = bisect.bisect_right(boundary_vas, v)
        nxt = boundary_vas[idx] if idx < len(boundary_vas) else v + 0x800
        if tsv_end_map and v in tsv_end_map:
            tsv_end = tsv_end_map[v]
            tsv_nxt = tsv_end + 1
            if v < tsv_nxt < nxt:
                if stock_bytes is None or _is_closed_tsv_end(stock_bytes, v, tsv_end, base=base):
                    nxt = tsv_nxt
        out[n] = min(nxt - v, 0x8000)
    return out


def _is_push_run_split(stock_bytes: bytes, s: int, real_vas: set, base: int = 0x10000000) -> bool:
    """True when a real C/asm function starts at r, s - 8 <= r < s, and every halfword in [r, s) is a
    register push (`st Ri,@-r15` 0x17 0x0i, `stm0` 0x8E, `stm1` 0x8F): the catalog entry at s is the
    same function seen after its pushes, e.g. 0x1053ab02 `st r8,@-r15` -> 0x1053ab04, and 0x1053ed6c
    `stm0; stm1` -> 0x1053ed70.  Bounding r's extent at s would cut it to 2-4 bytes and hide every
    stock callee."""
    for r in range(s - 2, s - 10, -2):
        if r not in real_vas:
            continue
        ok = True
        for q in range(r, s, 2):
            o = q - base
            if not (0 <= o and o + 2 <= len(stock_bytes)):
                ok = False; break
            hi, lo = stock_bytes[o], stock_bytes[o + 1]
            if not ((hi == 0x17 and lo < 0x10) or hi in (0x8E, 0x8F)):
                ok = False; break
        if ok:
            return True
    return False


def _filter_tsv_interior_ghosts(tsv_ranges: list, real_vas: set, stock_bytes: bytes,
                                base: int = 0x10000000) -> set:
    """Return stock_functions.tsv start VAs excluding Ghidra split-prologue and
    mid-instruction interior ghosts:
    (a) entries strictly inside an enclosing TSV function's [start, end] range,
        absent from C/cpu-gen-asm/lib911 real_vas, and not starting with an FR30
        function prologue -- e.g. 0x10470978 inside svc_lens_cpu_fw_update;
    (b) Softune sret-prologue splits where a real C/asm function at (s - 2)
        begins with 2-byte `st r4, @-r15` (0x17 0x04) falling directly into
        `st rp, @-r15` at `s` (absent from real_vas) -- e.g. 0x10520d1a/0x10520d1c
        (copy_stack_bytes_via_helper) and 18 other sret functions in stock."""
    kept = set()
    max_end = -1
    for s, e in sorted(tsv_ranges, key=lambda r: (r[0], -r[1])):
        is_ghost = False
        if s not in real_vas:
            off = s - base
            if s <= max_end:
                if 0 <= off + 2 <= len(stock_bytes) and not _is_fr30_prologue(stock_bytes[off], stock_bytes[off + 1]):
                    is_ghost = True
            if not is_ghost:
                is_ghost = _is_push_run_split(stock_bytes, s, real_vas, base)
        if not is_ghost:
            kept.add(s)
        if e > max_end:
            max_end = e
    return kept


def _build_cand_back(cand_at: dict, name_to_stock: dict) -> dict:
    """Map candidate symbol addresses back to their stock VA.

    Also strips the linker's `__abi_body` suffix emitted for ABI-pinned jump
    stubs (e.g. `_copy_564_bytes_to_sram__abi_body` jumped to by
    `_abi_stub_100080f4`) so calls resolved through the stub map back to the
    stock ABI VA instead of falling into unknown candidate-only helpers.
    """
    back = {}
    for nm, cva in cand_at.items():
        sva = name_to_stock.get(nm)
        if sva is None and nm.endswith("__abi_body"):
            sva = name_to_stock.get(nm[:-10])
        if sva is None:
            mm = re.match(r"(?:FUN|thunk_FUN|isr_stub)_([0-9a-fA-F]{8})$", nm)
            if mm:
                sva = int(mm.group(1), 16)
        if sva is not None:
            back[cva] = sva
    return back


def _extend_stock_extent(data: bytes, sva: int, init_len: int, sorted_vas: list,
                         base: int = 0x10000000) -> int:
    """Extend a stock function's scan extent past Ghidra-mis-split interior epilogues.

    Large FR30 switch functions (e.g. dispatch_settings_ui_command @ 0x104d0870) exceed
    the +/-256B `bra` range, so Softune FCC emits `ldi:32 #epilogue, rN; jmp/jmp:d @rN`
    to jump to shared case epilogues later in the same function. Ghidra sometimes splits
    those tiny non-prologue epilogues into separate stub entries in stock_at, truncating
    the enclosing function's extent. If [sva, end) contains `ldi:32 #imm, rN` followed
    immediately by `jmp @rN` (0x97 0x0N) or `jmp:d @rN` (0x9F 0x0N) targeting a
    non-prologue address in [end, sva+0x8000), extend end to the next stock VA past imm.
    Never swallows targets starting with a real FR30 function prologue.
    """
    end = sva + init_len
    cap = sva + 0x8000
    # Unconditional jump/branch thunks & switch-case return arms at sva+0
    # (e.g. 0x104d0b6c `ldi:32; jmp @r12` [8B], 0x104d0e50 `ldi:32; jmp:d @r12; ldi:8` [10B],
    # 0x104d0f8e `bra:d epilogue; ldi:8` [4B] inside dispatch_settings_ui_command):
    # control leaves unconditionally at the end of the thunk (plus delay slot) and
    # NEVER falls through into adjacent switch cases. For bra/bra:d, only cap when
    # the branch target lies outside [sva, end) so an entry branch into the function's
    # own body is never truncated.
    off0 = sva - base
    if 0 <= off0 and off0 + 2 <= len(data):
        hi0, lo0 = data[off0], data[off0 + 1]
        if hi0 == 0x9F and (lo0 & 0xF0) == 0x80 and off0 + 8 <= len(data):
            reg0 = lo0 & 0x0F
            if data[off0 + 6] == 0x97 and data[off0 + 7] == reg0:
                return 8
            if data[off0 + 6] == 0x9F and data[off0 + 7] == reg0 and off0 + 10 <= len(data):
                return 10
        if hi0 in (0xE0, 0xF0):
            disp = lo0 if lo0 < 128 else lo0 - 256
            btgt = sva + 2 + disp * 2
            if btgt < sva or btgt >= end:
                return 4 if hi0 == 0xF0 else 2
    while True:
        off = sva - base
        eoff = min(end - base, len(data))
        if off < 0 or off >= len(data):
            break
        max_tgt = end
        terminated = False
        bcc_to_end = False
        p = off
        while p + 2 <= eoff:
            hi, lo = data[p], data[p + 1]
            if hi == 0x9F and (lo & 0xF0) == 0x80 and p + 6 <= eoff:
                reg = lo & 0x0F
                if p + 8 <= eoff:
                    nhi, nlo = data[p + 6], data[p + 7]
                    if nhi in (0x97, 0x9F) and nlo == reg:
                        imm = struct.unpack(">I", data[p + 2:p + 6])[0]
                        if end <= imm < cap and (imm & 1) == 0:
                            toff = imm - base
                            if 0 <= toff + 2 <= len(data) and not _is_fr30_prologue(data[toff], data[toff + 1]):
                                idx = bisect.bisect_right(sorted_vas, imm)
                                nxt = sorted_vas[idx] if idx < len(sorted_vas) else min(imm + 0x20, cap)
                                if nxt > max_tgt:
                                    max_tgt = min(nxt, cap)
                terminated = False
                p += 6
            elif hi == 0x9B and p + 4 <= eoff:
                terminated = False
                p += 4
            elif (hi == 0x97 and (lo == 0x20 or (lo & 0xF0) == 0x00)) or (hi == 0x9F and lo == 0x91) or hi == 0xE0:
                terminated = True
                p += 2
            elif (hi == 0x9F and (lo == 0x20 or (lo & 0xF0) == 0x00)) or hi == 0xF0:
                terminated = True
                p += 4
            elif 0xE1 <= hi <= 0xEF:
                disp = lo if lo < 128 else lo - 256
                if (base + p + 2) + disp * 2 == end:
                    bcc_to_end = True
                terminated = False
                p += 2
            elif 0xF1 <= hi <= 0xFF:
                disp = lo if lo < 128 else lo - 256
                if (base + p + 2) + disp * 2 == end:
                    bcc_to_end = True
                terminated = False
                p += 4
            elif (hi & 0xF8) == 0xD8 or (hi == 0x9F and (lo & 0xF0) == 0x10):
                terminated = False
                p += 4
            elif (hi == 0x9F and lo == 0xA0) or (hi == 0x00 and lo == 0x00):
                p += 2
            else:
                terminated = False
                p += 2
        # Extend across a Ghidra-split non-prologue continuation when [sva, end)
        # either falls straight through without an unconditional terminator (and
        # without ending in 0x0000 padding) — e.g. REALOS multi-entry asm
        # 0x1000e59c/e644/e758 — or has a conditional branch directly targeting
        # `end` (e.g. 0x1000f6b4/fc60 if/else splits).
        ended_in_zero_pad = (eoff - off >= 2 and data[eoff - 2] == 0x00 and data[eoff - 1] == 0x00)
        if ((not terminated and not ended_in_zero_pad) or bcc_to_end) and end < cap:
            toff = end - base
            if (0 <= toff + 2 <= len(data)
                    and not (data[toff] == 0x00 and data[toff + 1] == 0x00)
                    and not _is_fr30_prologue(data[toff], data[toff + 1])):
                idx = bisect.bisect_right(sorted_vas, end)
                if idx < len(sorted_vas):
                    nxt = sorted_vas[idx]
                    if nxt > max_tgt:
                        max_tgt = min(nxt, cap)
        if max_tgt <= end:
            break
        end = max_tgt
    return end - sva


def _is_bare_ret_epilogue(data: bytes, va: int, base: int = 0x10000000) -> bool:
    """Return True iff `va` in `data` begins with `ret` (0x97 0x20) or `ret:d`
    (0x9F 0x20) — a shared return epilogue (e.g. 0x10011a1e `ret`, 0x1000ff50
    `ret:d; mov r0,r4`) targeted by compiler-emitted `bra`/`bra:d`/`jmp`/`jmp:d`."""
    off = va - base
    if off < 0 or off + 2 > len(data):
        return False
    return (data[off] in (0x97, 0x9F)) and data[off + 1] == 0x20


def _is_uncond_branch_site(data: bytes, pc: int, base: int = 0x10000000) -> bool:
    """Return True iff the instruction at `pc` in `data` is an unconditional
    branch/jump (`bra` 0xE0, `bra:d` 0xF0, `jmp @rN` 0x97 0x0r, `jmp:d @rN`
    0x9F 0x0r) rather than a real `call`/`call:d`."""
    off = pc - base
    if off < 0 or off + 2 > len(data):
        return False
    hi, lo = data[off], data[off + 1]
    if hi in (0xE0, 0xF0):
        return True
    return (hi in (0x97, 0x9F)) and (lo & 0xF0) == 0x00


def _is_shared_epilogue(data: bytes, va: int, base: int = 0x10000000) -> bool:
    """Return True iff `va` in `data` is a non-prologue shared frame-teardown
    epilogue (e.g. 0x104d105a: `bra:d +10; ldi:8 0,r8` -> `mov r8,r4; addsp 16;
    ldm1; leave; ld @r15+,rp; ret`), which cannot be called standalone."""
    off = va - base
    if off < 0 or off + 2 > len(data):
        return False
    if _is_fr30_prologue(data[off], data[off + 1]):
        return False
    # Any stack push at entry (`st Ri,@-r15`, 0x17 0x0i, e.g. sret leaf 0x1045c290):
    # a shared frame-teardown epilogue never pushes registers onto the stack.
    if data[off] == 0x17 and (data[off + 1] & 0xF0) == 0x00:
        return False
    # Follow one optional unconditional bra/bra:d (0xE0 / 0xF0)
    hi, lo = data[off], data[off + 1]
    if hi in (0xE0, 0xF0):
        disp = lo if lo < 128 else lo - 256
        off = off + 2 + disp * 2
        if off < 0 or off + 2 > len(data):
            return False
        if _is_fr30_prologue(data[off], data[off + 1]):
            return False
        if data[off] == 0x17 and (data[off + 1] & 0xF0) == 0x00:
            return False
    # Scan up to 16 bytes for frame-teardown ops (`leave` 0x9F 0x90 or `ldm0/1` 0x8C/0x8D),
    # stepping properly over all multi-halfword FR30 opcodes (verified exhaustively against
    # fr30-elf-objdump: 6B ldi:32 0x9F 0x8r, 4B ldi:20 0x9B, 4B copop/copld/copst/copsv 0x9F 0xC0..0xFF).
    scan_end = min(off + 16, len(data))
    q = off
    while q + 2 <= scan_end:
        qh, ql = data[q], data[q + 1]
        if qh == 0x9F and (ql & 0xF0) == 0x80:
            q += 6
            continue
        if qh == 0x9B or (qh == 0x9F and ql >= 0xC0):
            q += 4
            continue
        if (qh == 0x9F and ql == 0x90) or qh in (0x8C, 0x8D):
            return True
        if qh == 0x97 and ql == 0x20:
            break
        q += 2
    return False


def _unresolved_call_regs(data: bytes, sites: list, base: int = 0x10000000) -> set:
    """Return the set of FR30 register numbers (0..15) targeted by genuinely
    unresolved (tgt is None) indirect `call/call:d/jmp/jmp:d @rN` sites.
    Skips a call/jmp immediately preceded by `ldi:32 #non_rom_imm, rN` (e.g.
    RAM-flasher call `ldi:32 0x80000292, r4; call @r4`), whose target is
    already statically known to lie outside ROM."""
    regs = set()
    for ipc, tgt, _, _ in sites:
        if tgt is not None:
            continue
        off = ipc - base
        if 0 <= off and off + 2 <= len(data):
            hi, lo = data[off], data[off + 1]
            if hi in (0x97, 0x9F) and (lo & 0xF0) in (0x00, 0x10):
                reg = lo & 0x0F
                if off >= 6 and data[off - 6] == 0x9F and data[off - 5] == (0x80 | reg):
                    imm = struct.unpack(">I", data[off - 4:off])[0]
                    if not (0x10000000 <= imm < 0x10840000):
                        continue
                regs.add(reg)
    return regs


def _scan_ldi32_fn_refs(data: bytes, start: int, length: int, known_vas: set,
                        base: int = 0x10000000, call_regs=None):
    """Scan FR30 instruction stream in [start, start+length) for ldi:32 #fn_va, rN
    and PC-relative call/call:d to known function entry addresses. Resolves GCC -Os
    cross-jumped `call @r1` and switch-hoisted `ldi:32` before `jmp @r2` that a
    per-basic-block tracker leaves as tgt=None.

    When `call_regs` (register numbers used by unresolved indirect call/jmp sites)
    is given, close it backward through `mov rS, rD` (0x8B) within the function
    so data constants loaded into non-call registers (e.g. flash-sector addresses
    0x10008000 / 0x10010000 in r1/r4 passed to a sector-scan helper) are not
    misclassified as function calls."""
    off = start - base
    if off < 0 or off >= len(data):
        return set()
    end = min(off + length, len(data))
    allowed_regs = None
    if call_regs is not None:
        allowed_regs = set(call_regs)
        mov_edges = []
        ld_dsts = set()
        p = off
        while p + 2 <= end:
            hi, lo = data[p], data[p + 1]
            if hi == 0x9F and (lo & 0xF0) == 0x80 and p + 6 <= end:
                p += 6
            elif hi == 0x9B and p + 4 <= end:
                p += 4
            else:
                if hi == 0x8B:
                    mov_edges.append(((lo >> 4) & 0x0F, lo & 0x0F))
                elif hi in (0x00, 0x03, 0x04) or (0x20 <= hi <= 0x2F) or (hi == 0x07 and (lo & 0xF0) == 0x00):
                    ld_dsts.add(lo & 0x0F)
                p += 2
        changed = True
        while changed:
            changed = False
            for src, dst in mov_edges:
                if dst in allowed_regs and src not in allowed_regs:
                    allowed_regs.add(src)
                    changed = True
        # Spilled-pointer guard: if any register feeding an unresolved call/jmp
        # is loaded from memory (e.g. stack spill `ld @(r14,-k), rY`), fall back
        # to scanning all ldi:32 #fn_va in the function so a spilled wrong callee
        # can never slip past register scoping.
        if allowed_regs & ld_dsts:
            allowed_regs = None
    out = set()
    p = off
    while p + 2 <= end:
        hi, lo = data[p], data[p + 1]
        if hi == 0x9F and (lo & 0xF0) == 0x80 and p + 6 <= end:
            reg = lo & 0x0F
            imm = struct.unpack(">I", data[p + 2:p + 6])[0]
            if (allowed_regs is None or reg in allowed_regs) and imm in known_vas and not (start <= imm < start + length):
                # Skip intra-function `ldi:32 #epilogue, rN; jmp/jmp:d @rN` to a
                # non-prologue shared frame-teardown epilogue (never a real call).
                is_epilogue_jmp = False
                if p + 8 <= end and data[p + 6] in (0x97, 0x9F) and data[p + 7] == reg:
                    if _is_shared_epilogue(data, imm, base=base) or _is_bare_ret_epilogue(data, imm, base=base):
                        is_epilogue_jmp = True
                if not is_epilogue_jmp:
                    out.add(imm)
            p += 6
        elif hi == 0x9B and p + 4 <= end:
            p += 4
        else:
            if (hi & 0xF0) == 0xD0:
                disp = ((hi & 0x07) << 8) | lo
                if disp & 0x400:
                    disp -= 0x800
                tgt = (base + p + 2) + disp * 2
                if tgt in known_vas and not (start <= tgt < start + length):
                    out.add(tgt)
            p += 2
    return out


def _expand_tu_callees(va, sva_to_target, s_direct, tu_vas, seen=None):
    """Transitively expand direct stock callees within the same TU."""
    if seen is None:
        seen = set()
    if va in seen:
        return set()
    seen.add(va)
    nm = sva_to_target.get(va)
    if not nm:
        return {va}
    out = set()
    for sub in s_direct.get(nm, set()):
        if sub in tu_vas:
            out.add(sub)
            out |= _expand_tu_callees(sub, sva_to_target, s_direct, tu_vas, seen)
        else:
            out.add(sub)
    return out


def _compare_targets(targets, stock_at, tu_stock_vas, s_direct, c_direct):
    """Pure comparison core (separated so --self-test can exercise it directly
    with exact stock-VA fixtures as well as end-to-end binary scans)."""
    sva_to_target = {stock_at[n][0]: n for n in targets if n in stock_at}
    findings = []
    for n in targets:
        sd = set(s_direct.get(n, set()))
        cd = set(c_direct.get(n, set()))
        tu_vas = tu_stock_vas.get(n, set())

        # 1a. Full same-TU -Os inlining: stock callee B in same TU omitted in cand.
        # B's own callees become ALLOWED (may appear if inlined, or be DCE'd if
        # GCC constant-propagated a non-NULL arg like irq_table_new(0x8001ded4)).
        req_sd = set(sd)
        allowed_sd = set(sd)
        for inl_va in (sd - cd) & tu_vas:
            req_sd.discard(inl_va)
            allowed_sd |= _expand_tu_callees(inl_va, sva_to_target, s_direct, tu_vas)

        # 1b. Partial same-TU -Os inlining: stock callee B called BOTH out-of-line
        # AND inlined at another call site (e.g. constant-arg specialization like
        # factory_test_host_set_osd_mode(self, 1) + inlined (self, 0)). B stays
        # strictly required in req_sd, while B's stock callees become ALLOWED.
        for part_va in (sd & cd) & tu_vas:
            allowed_sd |= _expand_tu_callees(part_va, sva_to_target, s_direct, tu_vas)

        # 2. Same-TU -fipa-icf folding: cand tail-calls sibling B in same TU
        # whose transitive external callees are all allowed for A.
        exp_cd = set(cd)
        for icf_va in (cd - allowed_sd) & tu_vas:
            icf_ext = _expand_tu_callees(icf_va, sva_to_target, s_direct, tu_vas) - tu_vas
            if icf_ext <= allowed_sd:
                exp_cd.discard(icf_va)
                exp_cd |= icf_ext

        extra = sorted(exp_cd - allowed_sd)
        missing = sorted(req_sd - exp_cd)
        if extra or missing:
            findings.append((n, stock_at[n][0], extra, missing))
    return findings


def _trap_stock_vas(cand_at: dict, name_to_stock: dict) -> set:
    """Return stock VAs for syscall_traps.asm __trap_<X> thunks so both stock
    (INT #0x40 ldi:32 #<X>, r12) and candidate (call ___trap_<X>) exclude them
    symmetrically."""
    out = set()
    for nm in cand_at:
        if nm.startswith("__trap_"):
            base = nm[7:]
            if base in name_to_stock:
                out.add(name_to_stock[base])
    return out


def _pre_existing(findings, cand_bytes: bytes, base_bytes: bytes, cand_at: dict, c_len: dict,
                  base: int = 0x10000000) -> set:
    """Names of findings whose function is byte-identical in the baseline in-place image at the same
    address: identical code makes identical calls, so the mismatch was there before this change.
    In-place images pin functions at their stock VA; a function that moved or changed size is never
    excused."""
    out = set()
    for n, _sva, _extra, _missing in findings:
        va, ln = cand_at.get(n), c_len.get(n)
        if va is None or not ln:
            continue
        o = va - base
        if 0 <= o and o + ln <= min(len(cand_bytes), len(base_bytes)) and cand_bytes[o:o + ln] == base_bytes[o:o + ln]:
            out.add(n)
    return out


def _git_changed_c_files(repo: Path, base: str):
    """Return sorted list of existing cpu/src/**/*.c files changed vs base or dirty."""
    changed = set()
    cmds = [
        ["git", "diff", "--name-only", "--diff-filter=AM", f"{base}..HEAD", "--", "cpu/src/"],
        ["git", "diff", "--name-only", "--diff-filter=AM", "--", "cpu/src/"],
        ["git", "diff", "--cached", "--name-only", "--diff-filter=AM", "--", "cpu/src/"],
        ["git", "ls-files", "--others", "--exclude-standard", "--", "cpu/src/"],
    ]
    for cmd in cmds:
        r = subprocess.run(cmd, cwd=str(repo), capture_output=True, text=True)
        if r.returncode == 0:
            for ln in r.stdout.splitlines():
                ln = ln.strip()
                if ln.endswith(".c") and (repo / ln).is_file():
                    changed.add(ln)
    return sorted(changed)


def run_self_test(repo: Path):
    """Bidirectional known-answer regression suite:
    1. Multi-func consolidated .c file (#include on line 0, funcs #2..N) enumerated
       via k10d_headers.iter_c_functions() (guards against 1-func-per-file regression).
    2. BAD fixture modeled on AsyncListenerSlot 002cb5cf8 (new calls twai_sem_obj
       instead of cls_105a2bf8_new; cold delete calls cls_1059e298_delete instead
       of cls_105a2bf8_delete) -> MUST flag BOTH mismatches (2 findings).
    3. GOOD fixture modeled on AsyncListenerSlot 97130afde -> MUST pass (0 findings).
    4. Same-TU -Os inlining fixture (ServiceRegistry register inlining
       entry_set_service) -> MUST pass (0 findings, zero false positives).
    """
    sys.path.insert(0, str(repo / "scripts"))
    import k10d_headers

    # 1. Consolidated multi-func #include-line-0 enumeration check
    sample_c = (
        '#include "async_listener_slot.h"\n'
        '#include "funcs.h"\n\n'
        '/* @k10d cls_1059e288_new @ 0x104271f0\n * @end */\n'
        'void *async_listener_slot_new(void *self) { return self; }\n\n'
        '/* @k10d cls_1059e288_delete @ 0x10427236\n * @end */\n'
        'void async_listener_slot_delete(void *self, unsigned flags) { (void)self; (void)flags; }\n'
    )
    with tempfile.TemporaryDirectory(prefix="cct_selftest_") as td:
        p = Path(td) / "async_listener_slot.c"
        p.write_text(sample_c)
        fns = [(fn.c_name, fn.rom_va) for fn in k10d_headers.iter_c_functions(str(p))]
        assert fns == [
            ("async_listener_slot_new", 0x104271F0),
            ("async_listener_slot_delete", 0x10427236),
        ], f"multi-func enumeration failed: {fns}"

    # 2. BAD fixture (002cb5cf8: wrong ctor callee + wrong cold dtor callee)
    stock_at = {
        "async_listener_slot_new": (0x104271F0, "cpu/src/common/async_listener_slot.c"),
        "async_listener_slot_delete": (0x10427236, "cpu/src/common/async_listener_slot.c"),
    }
    tu_vas = {
        "async_listener_slot_new": {0x104271F0, 0x10427236},
        "async_listener_slot_delete": {0x104271F0, 0x10427236},
    }
    s_direct = {
        "async_listener_slot_new": {0x10459E10, 0x10459E94},     # heap_alloc, cls_105a2bf8_new
        "async_listener_slot_delete": {0x10459EBA, 0x10459E30},  # cls_105a2bf8_delete, heap_free
    }
    c_direct_bad = {
        "async_listener_slot_new": {0x10459E10, 0x10459F06},     # BUG: twai_sem_obj!
        "async_listener_slot_delete": {0x10427386, 0x10459E30},  # BUG: cls_1059e298_delete!
    }
    bad_findings = _compare_targets(
        ["async_listener_slot_new", "async_listener_slot_delete"],
        stock_at, tu_vas, s_direct, c_direct_bad,
    )
    assert len(bad_findings) == 2, f"BAD fixture expected 2 findings, got {bad_findings}"
    assert bad_findings[0][0] == "async_listener_slot_new" and bad_findings[0][2] == [0x10459F06] and bad_findings[0][3] == [0x10459E94]
    assert bad_findings[1][0] == "async_listener_slot_delete" and bad_findings[1][2] == [0x10427386] and bad_findings[1][3] == [0x10459EBA]

    # 3. GOOD fixture (97130afde: stock-faithful ctor + cold dtor)
    good_findings = _compare_targets(
        ["async_listener_slot_new", "async_listener_slot_delete"],
        stock_at, tu_vas, s_direct, s_direct,
    )
    assert len(good_findings) == 0, f"GOOD fixture expected 0 findings, got {good_findings}"

    # 4. Same-TU -Os inlining control (ServiceRegistry::register inlines entry_set_service)
    sr_stock_at = {
        "service_registry_register": (0x104277D4, "cpu/src/common/service_registry.c"),
        "service_registry_entry_set_service": (0x10427814, "cpu/src/common/service_registry.c"),
    }
    sr_tu = {k: {0x104277D4, 0x10427814} for k in sr_stock_at}
    sr_sd = {
        "service_registry_register": {0x10427814},
        "service_registry_entry_set_service": set(),
    }
    sr_cd = {
        "service_registry_register": set(),  # entry_set_service inlined
        "service_registry_entry_set_service": set(),
    }
    inl_findings = _compare_targets(list(sr_stock_at), sr_stock_at, sr_tu, sr_sd, sr_cd)
    assert len(inl_findings) == 0, f"INLINE fixture expected 0 findings, got {inl_findings}"

    # 5. Symmetric __trap_* exclusion (execute_capture_sequence INT #0x40 class)
    trap_cand = {
        "__trap_set_timer_channel_value": 0x10427500,
        "__trap_get_entry_status_word": 0x10427550,
    }
    trap_n2s = {
        "set_timer_channel_value": 0x1000DFC8,
        "get_entry_status_word": 0x1000E924,
    }
    tvas = _trap_stock_vas(trap_cand, trap_n2s)
    assert tvas == {0x1000DFC8, 0x1000E924}, f"__trap_* symmetry failed: {tvas}"
    # Filtered stock set excludes trap VAs symmetrically while real callee mismatches still fail
    sym_stock_at = {"execute_capture_sequence": (0x1041BD7E, "cpu/src/097_display_spi_state/execute_capture_sequence.c")}
    sym_tu = {"execute_capture_sequence": {0x1041BD7E}}
    sym_sd_raw = {0x1000DFC8, 0x1000E924, 0x1041DA14}
    sym_sd = {"execute_capture_sequence": sym_sd_raw - tvas}
    assert _compare_targets(["execute_capture_sequence"], sym_stock_at, sym_tu, sym_sd, {"execute_capture_sequence": {0x1041DA14}}) == []
    assert len(_compare_targets(["execute_capture_sequence"], sym_stock_at, sym_tu, sym_sd, {"execute_capture_sequence": {0x1041DA6C}})) == 1

    # 6. Partial same-TU -Os inlining (factory_test_host_test_35_o300_sdled class)
    #    + scoped BAD controls (unrelated extra & missing non-TU callee still FAIL)
    pi_stock_at = {
        "test_35": (0x1047276A, "cpu/src/service_menu/factory_test_host.c"),
        "set_osd_mode": (0x10471452, "cpu/src/service_menu/factory_test_host.c"),
    }
    pi_tu = {k: {0x1047276A, 0x10471452} for k in pi_stock_at}
    pi_sd = {
        "test_35": {0x10471452, 0x10471496},              # set_osd_mode, draw_text
        "set_osd_mode": {0x1048F70C, 0x1048F9D8},         # clear_fb, get_layer_a_fb
    }
    # GOOD: set_osd_mode called out-of-line AND partially inlined (const arg 0 -> clear_fb + get_layer_a_fb)
    pi_cd_good = {
        "test_35": {0x10471452, 0x10471496, 0x1048F70C, 0x1048F9D8},
        "set_osd_mode": {0x1048F70C, 0x1048F9D8},
    }
    assert _compare_targets(list(pi_stock_at), pi_stock_at, pi_tu, pi_sd, pi_cd_good) == []
    # BAD control 1: unrelated EXTRA call NOT reachable from set_osd_mode MUST FAIL
    pi_cd_bad_extra = {
        "test_35": {0x10471452, 0x10471496, 0x10499998},
        "set_osd_mode": {0x1048F70C, 0x1048F9D8},
    }
    pi_f1 = _compare_targets(list(pi_stock_at), pi_stock_at, pi_tu, pi_sd, pi_cd_bad_extra)
    assert len(pi_f1) == 1 and pi_f1[0][2] == [0x10499998], f"partial-inline BAD extra failed: {pi_f1}"
    # BAD control 2: MISSING non-TU call draw_text MUST FAIL
    pi_cd_bad_miss = {
        "test_35": {0x10471452, 0x1048F70C},
        "set_osd_mode": {0x1048F70C, 0x1048F9D8},
    }
    pi_f2 = _compare_targets(list(pi_stock_at), pi_stock_at, pi_tu, pi_sd, pi_cd_bad_miss)
    assert len(pi_f2) == 1 and pi_f2[0][3] == [0x10471496], f"partial-inline BAD miss failed: {pi_f2}"

    # 7. Ghidra mid-function switch-epilogue split (_extend_stock_extent)
    #    GOOD: ldi:32 #0x10000166, r12; jmp:d @r12 targeting non-prologue addsp -> extends past stub to 0x10000170
    #    GUARD: same jump targeting real FR30 prologue (st rp,@-r15 / enter / stm1) -> MUST NOT extend
    rom = bytearray(0x200)
    # At 0x10000010: ldi:32 0x10000166, r12 (9F 8C 10 00 01 66); jmp:d @r12 (9F 0C)
    rom[0x10:0x18] = bytes([0x9F, 0x8C, 0x10, 0x00, 0x01, 0x66, 0x9F, 0x0C])
    rom[0x166:0x168] = bytes([0xA3, 0x04])  # addsp (non-prologue interior epilogue)
    svas = [0x10000000, 0x10000080, 0x10000164, 0x10000170]
    ext_good = _extend_stock_extent(bytes(rom), 0x10000000, 0x80, svas, base=0x10000000)
    assert ext_good == 0x170, f"switch-split GOOD extent expected 0x170, got 0x{ext_good:x}"
    for prol_name, prol_bytes in [("st_rp", (0x17, 0x81)), ("enter", (0x0F, 0x10)), ("stm1", (0x8F, 0x01))]:
        rom_g = bytearray(rom)
        rom_g[0x166:0x168] = bytes(prol_bytes)
        ext_guard = _extend_stock_extent(bytes(rom_g), 0x10000000, 0x80, svas, base=0x10000000)
        assert ext_guard == 0x80, f"switch-split GUARD ({prol_name}) swallowed next fn: 0x{ext_guard:x}"

    # 8. Non-C (.asm ISR stub) stock boundary guard (modeled on osd_blitter_delete @ 0x10490df6
    #    followed immediately by cpu/gen/isr_stub_10490e46.asm @ 0x10490e46 before next C fn 0x10491510):
    #    C-only extents overrun into the ISR stub and falsely leak irq_dispatch_{prologue,single};
    #    bounding by all stock VAs (incl .asm/TSV) stops cleanly at 0x10490e46 (0x50 B).
    asm_rom = bytearray(0x100)
    # In C fn [0x00, 0x50): ldi:32 0x1042792a (object_base_delete), r12
    asm_rom[0x30:0x36] = bytes([0x9F, 0x8C, 0x10, 0x42, 0x79, 0x2A])
    # In .asm ISR stub [0x50, 0x78): ldi:32 0x10427f2a + ldi:32 0x10427f5c
    asm_rom[0x5A:0x60] = bytes([0x9F, 0x8C, 0x10, 0x42, 0x7F, 0x2A])
    asm_rom[0x62:0x68] = bytes([0x9F, 0x8C, 0x10, 0x42, 0x7F, 0x5C])
    known_asm_targets = {0x1042792A, 0x10427F2A, 0x10427F5C}
    c_only_map = {"osd_blitter_delete": 0x10490DF6, "osd_idle_task_noop": 0x10490EF6}
    # Without .asm boundary, extent overruns and leaks both ISR dispatch targets:
    bad_ext = _extents_bounded(c_only_map, [0x10490DF6, 0x10490EF6])["osd_blitter_delete"]
    assert bad_ext == 0x100
    leaked = _scan_ldi32_fn_refs(bytes(asm_rom), 0x10490DF6, bad_ext, known_asm_targets, base=0x10490DF6)
    assert leaked == {0x1042792A, 0x10427F2A, 0x10427F5C}, f"expected leak control, got {leaked}"
    # With .asm boundary 0x10490e46 included, extent is exact 0x50 and leaks 0 ISR targets:
    good_ext = _extents_bounded(c_only_map, [0x10490DF6, 0x10490E46, 0x10490EF6])["osd_blitter_delete"]
    assert good_ext == 0x50, f"asm-boundary extent expected 0x50, got 0x{good_ext:x}"
    clean_refs = _scan_ldi32_fn_refs(bytes(asm_rom), 0x10490DF6, good_ext, known_asm_targets, base=0x10490DF6)
    assert clean_refs == {0x1042792A}, f"asm-boundary leaked ISR targets: {clean_refs}"

    # 9. GNU soft-int runtime helper exclusion (dual-gate via shared _is_soft_runtime_helper)
    #    POSITIVE: candidate EXTRA soft_uint_modulo, absent from name_to_stock -> EXCLUDED
    #    GUARD: if a soft-family-named symbol IS in name_to_stock -> NOT excluded (stays checkable)
    #    NEGATIVE: a real non-soft EXTRA -> NOT excluded
    assert _is_soft_runtime_helper("soft_uint_modulo", {}), "soft_uint_modulo should be excluded when absent from stock"
    assert _is_soft_runtime_helper("soft_umodsi3", {}), "soft_umodsi3 should be excluded when absent from stock"
    assert _is_soft_runtime_helper("__udivsi3", {}), "__udivsi3 should be excluded when absent from stock"
    assert not _is_soft_runtime_helper("soft_uint_modulo", {"soft_uint_modulo": 0x10544C28}), "dual-gate GUARD failed for stock-present soft_uint_modulo"
    assert not _is_soft_runtime_helper("twai_sem_obj", {}), "twai_sem_obj should NOT match family regex"
    assert not _is_soft_runtime_helper("my_real_function", {}), "my_real_function should NOT match family regex"
    assert not _is_soft_runtime_helper("soft_something_else", {}), "soft_something_else should NOT match family regex (narrow)"

    # 10. ABI jump-stub `__abi_body` mapping in _build_cand_back
    #     (modeled on nv_settings_mgr_start calling _copy_564_bytes_to_sram via
    #      _abi_stub_100080f4 -> 0x10003286 _copy_564_bytes_to_sram__abi_body):
    #     POSITIVE: known stock fn's __abi_body maps back to its stock VA (0x100080f4)
    #     NEGATIVE 1: unknown helper __abi_body stays unmapped (not fabricated)
    #     NEGATIVE 2: wrong stock fn's __abi_body maps to WRONG stock VA -> mismatch still FAILS
    abi_n2s = {
        "copy_564_bytes_to_sram": 0x100080F4,
        "wrong_abi_target": 0x10009000,
        "my_abi_helper": 0x10009100,
    }
    abi_cand = {
        "copy_564_bytes_to_sram__abi_body": 0x10003286,
        "unknown_local_helper__abi_body": 0x10003300,
        "wrong_abi_target__abi_body": 0x10003400,
        "my_abi_helper": 0x10003500,
    }
    abi_back = _build_cand_back(abi_cand, abi_n2s)
    assert abi_back.get(0x10003286) == 0x100080F4, f"__abi_body POSITIVE failed: {abi_back}"
    assert 0x10003300 not in abi_back, f"__abi_body unknown NEGATIVE failed: {abi_back}"
    assert abi_back.get(0x10003400) == 0x10009000, f"__abi_body wrong-target NEGATIVE failed: {abi_back}"
    assert abi_back.get(0x10003500) == 0x10009100, f"non-suffix 'abi' fn mangled: {abi_back}"
    abi_stock_at = {"nv_settings_mgr_start": (0x104834CC, "cpu/src/settings/nv_settings_mgr.c")}
    abi_tu = {"nv_settings_mgr_start": {0x104834CC}}
    abi_sd = {"nv_settings_mgr_start": {0x100080F4}}
    assert _compare_targets(["nv_settings_mgr_start"], abi_stock_at, abi_tu, abi_sd, {"nv_settings_mgr_start": {abi_back[0x10003286]}}) == []
    abi_miss = _compare_targets(["nv_settings_mgr_start"], abi_stock_at, abi_tu, abi_sd, {"nv_settings_mgr_start": set()})
    assert len(abi_miss) == 1 and abi_miss[0][3] == [0x100080F4], f"__abi_body real-missing control failed: {abi_miss}"
    abi_bad = _compare_targets(["nv_settings_mgr_start"], abi_stock_at, abi_tu, abi_sd, {"nv_settings_mgr_start": {abi_back[0x10003400]}})
    assert len(abi_bad) == 1 and abi_bad[0][2] == [0x10009000] and abi_bad[0][3] == [0x100080F4], f"__abi_body wrong-call control failed: {abi_bad}"

    # 11. Mid-instruction TSV-only Ghidra interior ghost filter
    #     (modeled on svc_lens_cpu_fw_update 0x10470808..0x104709dd containing bogus
    #      TSV entry 0x10470978..0x1047097b inside ldi:32 0x105a970c, r7):
    #     POSITIVE: TSV-only non-prologue interior ghost 0x10470978 is dropped -> extent reaches 0x104709de (0x1d6)
    #     GUARD 1: real C/asm/lib911 VA (in real_vas) is NEVER dropped even if overlapping
    #     GUARD 2: TSV entry starting with real FR30 prologue (st rp,@-r15) is NEVER dropped
    gh_rom = bytearray(0x200)
    # At +0x170 (0x10470978): immediate bytes 0x10 0x5A (NOT a prologue)
    gh_rom[0x170:0x172] = bytes([0x10, 0x5A])
    # At +0x180 (0x10470988): real FR30 prologue st rp,@-r15 (0x17 0x81)
    gh_rom[0x180:0x182] = bytes([0x17, 0x81])
    # At +0x1D6 (0x104709de): next real function
    gh_rom[0x1D6:0x1D8] = bytes([0x17, 0x81])
    gh_ranges = [
        (0x10470808, 0x104709DD),
        (0x10470978, 0x1047097B),  # ghost: TSV-only, non-prologue, strictly inside
        (0x104709DE, 0x104709F5),  # next real function
    ]
    gh_kept = _filter_tsv_interior_ghosts(gh_ranges, {0x10470808, 0x104709DE}, bytes(gh_rom), base=0x10470808)
    assert 0x10470978 not in gh_kept and 0x104709DE in gh_kept, f"ghost filter POSITIVE failed: {gh_kept}"
    gh_ext = _extents_bounded({"svc_lens_cpu_fw_update": 0x10470808}, sorted(gh_kept))["svc_lens_cpu_fw_update"]
    assert gh_ext == 0x1D6, f"ghost-filtered extent expected 0x1d6, got 0x{gh_ext:x}"
    # GUARD 1: if 0x10470978 IS in real_vas (e.g. a real .asm stub), MUST be kept
    gh_guard_real = _filter_tsv_interior_ghosts(gh_ranges, {0x10470808, 0x10470978, 0x104709DE}, bytes(gh_rom), base=0x10470808)
    assert 0x10470978 in gh_guard_real, f"ghost filter real_vas GUARD failed: {gh_guard_real}"
    # GUARD 2: if interior TSV entry starts with FR30 prologue (0x10470988), MUST be kept
    gh_ranges_prol = gh_ranges + [(0x10470988, 0x1047099F)]
    gh_guard_prol = _filter_tsv_interior_ghosts(gh_ranges_prol, {0x10470808, 0x104709DE}, bytes(gh_rom), base=0x10470808)
    assert 0x10470988 in gh_guard_prol and 0x10470978 not in gh_guard_prol, f"ghost filter prologue GUARD failed: {gh_guard_prol}"

    # 12. GNU soft-float runtime helpers (gnu-compat/runtime/ieee754_softfloat.c +
    #     softfloat_bridge.c; modeled on EvDisplayMapping calling soft_double_divide /
    #     soft_double_to_int / soft_float_add while stock calls lib911 excluded via lib911_stock_vas):
    #     POSITIVE: ieee754 soft-float helpers absent from name_to_stock -> EXCLUDED
    #     GUARD 1: any soft-float-named symbol PRESENT in name_to_stock -> NOT excluded
    #     GUARD 2: non-helper soft_* camera functions -> NOT excluded
    for sf_name in (
        "soft_double_add", "soft_double_subtract", "soft_double_multiply",
        "soft_double_divide", "soft_double_compare4", "soft_double_to_int",
        "soft_double_to_float", "soft_float_add", "soft_float_subtract",
        "soft_float_multiply", "soft_float_divide", "soft_float_to_double",
        "soft_float_to_int", "soft_int_to_double", "soft_uint_to_double",
        "soft_uint_to_float", "__floatunsidf",
    ):
        assert _is_soft_runtime_helper(sf_name, {}), f"soft-float POSITIVE failed: {sf_name}"
        assert not _is_soft_runtime_helper(sf_name, {sf_name: 0x10544000}), f"soft-float stock-present GUARD failed: {sf_name}"
    for non_sf in ("soft_double_custom_lens", "soft_focus_mode", "ev_lookup_or_compute_index"):
        assert not _is_soft_runtime_helper(non_sf, {}), f"soft-float narrow NEGATIVE failed: {non_sf}"

    # 13. Closed TSV end_va extent bound (modeled on compute_complement_of_helper_result
    #     0x1045b000..0x1045b00f ending with `ret` followed by uncatalogued orphan switch
    #     bytes 0x1045b010..0x1045b059 containing ldi:32 0x1045b060 before next catalogued
    #     fn 0x1045b05a):
    #     POSITIVE: closed TSV end_va 0x1045b00f (`ret` at +0x0e, no fwd branch) caps extent to 0x10 B -> 0 orphan calls
    #     CONTROL: without tsv_end_map, extent overruns to 0x5a B and leaks 0x1045b060
    #     GUARD 1 (fallthrough): mid-function TSV truncation ending in non-ret (svc_superimpose_all_on_test
    #              0x1046ffca..0x1046fffd ending with ldi:8) MUST NOT cap extent
    #     GUARD 2 (forward branch past ret): early-return `ret` jumped over by forward `beq` MUST NOT cap extent
    #     GUARD 3 (composition): closed TSV end_va + _extend_stock_extent still reaches switch epilogue 0x10000170
    te_rom = bytearray(0x80)
    # In fn [0x00, 0x10): calls 0x1045b0a0, ends with ret (97 20) at +0x0e
    te_rom[0x04:0x0A] = bytes([0x9F, 0x8C, 0x10, 0x45, 0xB0, 0xA0])
    te_rom[0x0E:0x10] = bytes([0x97, 0x20])
    # In uncatalogued orphan gap [0x10, 0x5a): references 0x1045b060
    te_rom[0x24:0x2A] = bytes([0x9F, 0x8C, 0x10, 0x45, 0xB0, 0x60])
    te_known = {0x1045B0A0, 0x1045B060}
    te_map = {"compute_complement_of_helper_result": 0x1045B000}
    te_bvas = [0x1045B000, 0x1045B05A]
    # Control without tsv_end_map: overruns to 0x5a and leaks 0x1045b060
    te_bad_ext = _extents_bounded(te_map, te_bvas)["compute_complement_of_helper_result"]
    assert te_bad_ext == 0x5A
    assert _scan_ldi32_fn_refs(bytes(te_rom), 0x1045B000, te_bad_ext, te_known, base=0x1045B000) == {0x1045B0A0, 0x1045B060}
    # Positive with tsv_end_map + stock_bytes: stops at 0x1045b00f + 1 (0x10 B) and leaks 0 orphan targets
    te_good_ext = _extents_bounded(te_map, te_bvas, {0x1045B000: 0x1045B00F}, bytes(te_rom), base=0x1045B000)["compute_complement_of_helper_result"]
    assert te_good_ext == 0x10, f"TSV end_va POSITIVE expected 0x10, got 0x{te_good_ext:x}"
    assert _scan_ldi32_fn_refs(bytes(te_rom), 0x1045B000, te_good_ext, te_known, base=0x1045B000) == {0x1045B0A0}
    # GUARD 1: non-ret fallthrough at tsv_end (ldi:8 0x3, r5 = c0 35) -> MUST NOT truncate
    te_fall_rom = bytearray(te_rom)
    te_fall_rom[0x0E:0x10] = bytes([0xC0, 0x35])
    te_fall_ext = _extents_bounded(te_map, te_bvas, {0x1045B000: 0x1045B00F}, bytes(te_fall_rom), base=0x1045B000)["compute_complement_of_helper_result"]
    assert te_fall_ext == 0x5A, f"TSV end_va fallthrough GUARD truncated fn: 0x{te_fall_ext:x}"
    # GUARD 2: forward beq past early-return ret at +0x0e (beq +0x10 from +0x02 -> +0x14 >= +0x10) -> MUST NOT truncate
    te_fwd_rom = bytearray(te_rom)
    te_fwd_rom[0x02:0x04] = bytes([0xE2, 0x08])  # beq -> pc+2+16 = +0x14
    te_fwd_ext = _extents_bounded(te_map, te_bvas, {0x1045B000: 0x1045B00F}, bytes(te_fwd_rom), base=0x1045B000)["compute_complement_of_helper_result"]
    assert te_fwd_ext == 0x5A, f"TSV end_va forward-branch GUARD truncated fn: 0x{te_fwd_ext:x}"
    # GUARD 3: composition with _extend_stock_extent when closed with ret at +0x7e
    rom_ret = bytearray(rom)
    rom_ret[0x7E:0x80] = bytes([0x97, 0x20])
    te_comp_init = _extents_bounded({"sw": 0x10000000}, svas, {0x10000000: 0x1000007F}, bytes(rom_ret), base=0x10000000)["sw"]
    assert te_comp_init == 0x80
    assert _extend_stock_extent(bytes(rom_ret), 0x10000000, te_comp_init, svas, base=0x10000000) == 0x170

    # 14. Softune sret-prologue split ghost guard (st r4,@-r15 at s-2 followed by
    # Ghidra TSV entry at s absent from real_vas, e.g. 0x10520d1a/0x10520d1c).
    # Includes positive control proving an unfiltered ghost truncates extent to 2B
    # and silently MISSES a dropped call in the body, while the filter catches it.
    sret_rom = bytearray(0x60)
    sret_rom[0x00:0x02] = bytes([0x17, 0x04])  # st r4, @-r15
    sret_rom[0x02:0x04] = bytes([0x17, 0x81])  # st rp, @-r15
    sret_rom[0x04:0x06] = bytes([0x0F, 0x05])  # enter 0x14
    # ldi:32 0x1045c3dc, r12 (9f 8c 10 45 c3 dc) at +0x12
    sret_rom[0x12:0x18] = bytes([0x9F, 0x8C, 0x10, 0x45, 0xC3, 0xDC])
    sret_rom[0x50:0x52] = bytes([0x97, 0x20])  # ret
    sret_rom[0x52:0x54] = bytes([0x17, 0x81])  # next real fn: st rp, @-r15
    sret_ranges = [(0x10520D1A, 0x10520D1B), (0x10520D1C, 0x10520D6B), (0x10520D6C, 0x10520D79)]
    sret_kept = _filter_tsv_interior_ghosts(sret_ranges, {0x10520D1A, 0x10520D6C}, bytes(sret_rom), base=0x10520D1A)
    assert 0x10520D1C not in sret_kept and 0x10520D1A in sret_kept and 0x10520D6C in sret_kept, f"sret split ghost not filtered: {sret_kept}"
    # Missed-mismatch control: unfiltered boundaries truncate 0x10520D1A to 2B -> misses 0x1045c3dc
    unfilt_ext = _extents_bounded({"f": 0x10520D1A}, sorted({0x10520D1A, 0x10520D1C, 0x10520D6C}))["f"]
    filt_ext = _extents_bounded({"f": 0x10520D1A}, sorted(sret_kept))["f"]
    assert unfilt_ext == 2 and filt_ext == 0x52, f"sret extents unexpected: unfilt={unfilt_ext} filt={filt_ext}"
    valid_tgts = {0x1045C3DC}
    unfilt_calls = _scan_ldi32_fn_refs(bytes(sret_rom), 0x10520D1A, unfilt_ext, valid_tgts, base=0x10520D1A)
    filt_calls = _scan_ldi32_fn_refs(bytes(sret_rom), 0x10520D1A, filt_ext, valid_tgts, base=0x10520D1A)
    assert unfilt_calls == set(), f"unfiltered 2B scan should miss 0x1045c3dc: {unfilt_calls}"
    assert filt_calls == {0x1045C3DC}, f"filtered 0x52B scan must see 0x1045c3dc: {filt_calls}"
    sret_miss = _compare_targets(["f"], {"f": (0x10520D1A, "x.c")}, {"f": {0x10520D1A}}, {"f": filt_calls}, {"f": set()})
    assert len(sret_miss) == 1 and sret_miss[0][3] == [0x1045C3DC], f"filtered scan failed to catch dropped call: {sret_miss}"
    # Guard: if 0x10520D1C IS itself in real_vas (genuine entry), keep it!
    sret_real = _filter_tsv_interior_ghosts(sret_ranges, {0x10520D1A, 0x10520D1C, 0x10520D6C}, bytes(sret_rom), base=0x10520D1A)
    assert 0x10520D1C in sret_real, f"real entry wrongly filtered: {sret_real}"

    # 15. Unconditional 8-byte jump-thunk & shared frame-teardown epilogue guard
    #     (modeled on 0x104d0b6c `ldi:32 0x104d105a,r12; jmp @r12` inside
    #      dispatch_settings_ui_command): must cap extent at 8 bytes, ignore
    #     intra-function jmp to frame-teardown epilogue (`bra:d -> ldm1/leave/ret`),
    #     and STILL report genuine tail-calls to real prologue functions.
    th_rom = bytearray(0x90)
    # At +0x00 (0x104d0b6c): ldi:32 0x104d0bc0, r12; jmp @r12
    th_rom[0x00:0x08] = bytes([0x9F, 0x8C, 0x10, 0x4D, 0x0B, 0xC0, 0x97, 0x0C])
    # At +0x10 (unrelated next switch case): ldi:32 0x1046c7dc, r12; call @r12
    th_rom[0x10:0x18] = bytes([0x9F, 0x8C, 0x10, 0x46, 0xC7, 0xDC, 0x97, 0x1C])
    # At +0x54 (0x104d0bc0): bra:d +6 -> +0x5c (`ldm1; leave; ret`)
    th_rom[0x54:0x58] = bytes([0xF0, 0x03, 0xC0, 0x08])
    th_rom[0x5C:0x64] = bytes([0x8B, 0x84, 0x8D, 0x0F, 0x9F, 0x90, 0x97, 0x20])
    # At +0x70 (0x104d0bdc): real prologue function (`st rp,@-r15`)
    th_rom[0x70:0x74] = bytes([0x17, 0x81, 0x97, 0x20])
    # At +0x78 (0x104d0be4): genuine tail-call thunk `ldi:32 0x104d0bdc, r12; jmp @r12`
    th_rom[0x78:0x80] = bytes([0x9F, 0x8C, 0x10, 0x4D, 0x0B, 0xDC, 0x97, 0x0C])
    th_svas = [0x104D0B6C, 0x104D0BC0, 0x104D0BDC, 0x104D0BE4]
    th_ext = _extend_stock_extent(bytes(th_rom), 0x104D0B6C, 0x54, th_svas, base=0x104D0B6C)
    assert th_ext == 8, f"8B jump thunk extent expected 8, got 0x{th_ext:x}"
    assert _scan_ldi32_fn_refs(bytes(th_rom), 0x104D0B6C, th_ext, {0x1046C7DC, 0x104D0BC0}, base=0x104D0B6C) == set()
    # Negative control: genuine tail-call to real prologue fn 0x104d0bdc MUST still be reported
    assert _scan_ldi32_fn_refs(bytes(th_rom), 0x104D0BE4, 8, {0x104D0BDC}, base=0x104D0B6C) == {0x104D0BDC}

    # 16. Delayed 10B jump-thunk (`ldi:32; jmp:d; <slot>`, e.g. 0x104d0e50) and
    #     out-of-range 4B `bra:d` return-arm (e.g. 0x104d0f8e -> 0x104d1064) guards,
    #     plus negative controls: (a) `bra:d` targeting inside own body MUST NOT cap;
    #     (b) 10B `jmp:d` tail-call to real prologue fn MUST still report that target.
    dth_rom = bytearray(0x90)
    # +0x00 (0x104d0e50): ldi:32 0x104d0ec0, r12; jmp:d @r12; ldi:8 0x82, r8 (10B)
    dth_rom[0x00:0x0A] = bytes([0x9F, 0x8C, 0x10, 0x4D, 0x0E, 0xC0, 0x9F, 0x0C, 0xC8, 0x28])
    # +0x0A: unrelated switch case calling 0x1046c7dc
    dth_rom[0x0A:0x12] = bytes([0x9F, 0x8C, 0x10, 0x46, 0xC7, 0xDC, 0x97, 0x1C])
    # +0x20 (0x104d0e70): bra:d +0x4e -> 0x104d0ec0 (outside [0x20, 0x40)); ldi:8 0x83, r8 (4B)
    dth_rom[0x20:0x24] = bytes([0xF0, 0x27, 0xC8, 0x38])
    dth_rom[0x24:0x2C] = bytes([0x9F, 0x8C, 0x10, 0x46, 0xC7, 0xDC, 0x97, 0x1C])
    # +0x40 (0x104d0e90): bra:d +6 -> 0x104d0e98 (INSIDE own body [0x40, 0x60))
    dth_rom[0x40:0x44] = bytes([0xF0, 0x03, 0x9F, 0xA0])
    dth_rom[0x48:0x50] = bytes([0x9F, 0x8C, 0x10, 0x46, 0xC7, 0xDC, 0x97, 0x1C])
    # +0x60 (0x104d0eb0): real 10B tail-call `ldi:32 0x104d0ed0, r12; jmp:d @r12; ldi:8 1, r4`
    dth_rom[0x60:0x6A] = bytes([0x9F, 0x8C, 0x10, 0x4D, 0x0E, 0xD0, 0x9F, 0x0C, 0xC0, 0x14])
    # +0x70 (0x104d0ec0): shared epilogue (`mov r8,r4; ldm1; leave; ret`)
    dth_rom[0x70:0x78] = bytes([0x8B, 0x84, 0x8D, 0x0F, 0x9F, 0x90, 0x97, 0x20])
    # +0x80 (0x104d0ed0): real prologue fn (`st rp,@-r15; ret`)
    dth_rom[0x80:0x84] = bytes([0x17, 0x81, 0x97, 0x20])
    dth_svas = [0x104D0E50, 0x104D0E70, 0x104D0E90, 0x104D0EB0, 0x104D0EC0, 0x104D0ED0]
    assert _extend_stock_extent(bytes(dth_rom), 0x104D0E50, 0x20, dth_svas, base=0x104D0E50) == 10
    assert _scan_ldi32_fn_refs(bytes(dth_rom), 0x104D0E50, 10, {0x1046C7DC, 0x104D0EC0}, base=0x104D0E50) == set()
    assert _extend_stock_extent(bytes(dth_rom), 0x104D0E70, 0x20, dth_svas, base=0x104D0E50) == 4
    assert _scan_ldi32_fn_refs(bytes(dth_rom), 0x104D0E70, 4, {0x1046C7DC, 0x104D0EC0}, base=0x104D0E50) == set()
    # Negative control (a): intra-body bra:d MUST keep full 0x20 extent and still see 0x1046c7dc
    assert _extend_stock_extent(bytes(dth_rom), 0x104D0E90, 0x20, dth_svas, base=0x104D0E50) == 0x20
    assert _scan_ldi32_fn_refs(bytes(dth_rom), 0x104D0E90, 0x20, {0x1046C7DC}, base=0x104D0E50) == {0x1046C7DC}
    # Negative control (b): real 10B jmp:d tail-call to real prologue fn MUST still report 0x104d0ed0
    assert _extend_stock_extent(bytes(dth_rom), 0x104D0EB0, 0x10, dth_svas, base=0x104D0E50) == 10
    assert _scan_ldi32_fn_refs(bytes(dth_rom), 0x104D0EB0, 10, {0x104D0ED0}, base=0x104D0E50) == {0x104D0ED0}

    # 17. Shared bare `ret` / `ret:d` epilogue reached via `bra`/`bra:d`/`jmp`
    #     (modeled on RTOSKernelOps 0x10011a08 `bra:d 0x10011a1e; ldi:8 #0x10,r4`
    #     and 0x1000feb6 `bra:d 0x1000ff50; addn2 #-16,r0` -> `ret:d; mov r0,r4`):
    #     POSITIVE: bra/bra:d to bare `ret` or `ret:d` is a shared return epilogue.
    #     NEGATIVE 1: genuine `call @r12` (0x97 0x1C) to a bare-ret stub is NOT an
    #                 unconditional branch site -> stays strictly checked.
    #     NEGATIVE 2: `bra:d` to a real prologue function is NOT a bare-ret epilogue
    #                 -> genuine tail-call stays strictly checked.
    ret_rom = bytearray(0x40)
    ret_rom[0x00:0x04] = bytes([0xF0, 0x0E, 0xC1, 0x04])  # bra:d +0x1c -> +0x1e (`ret`); ldi:8 #0x10,r4
    ret_rom[0x08:0x0A] = bytes([0x97, 0x1C])              # call @r12 (real call site)
    ret_rom[0x10:0x14] = bytes([0xF0, 0x08, 0xA0, 0x00])  # bra:d -> +0x22 (`ret:d; mov r0,r4`)
    ret_rom[0x1E:0x20] = bytes([0x97, 0x20])              # ret
    ret_rom[0x22:0x26] = bytes([0x9F, 0x20, 0x8B, 0x04])  # ret:d; mov r0,r4
    ret_rom[0x30:0x34] = bytes([0x17, 0x81, 0x97, 0x20])  # st rp,@-r15; ret (real prologue fn)
    assert _is_uncond_branch_site(bytes(ret_rom), 0x10000000, base=0x10000000)
    assert _is_bare_ret_epilogue(bytes(ret_rom), 0x1000001E, base=0x10000000)
    assert _is_bare_ret_epilogue(bytes(ret_rom), 0x10000022, base=0x10000000)
    assert not _is_uncond_branch_site(bytes(ret_rom), 0x10000008, base=0x10000000), "real call @r12 wrongly marked branch"
    assert not _is_bare_ret_epilogue(bytes(ret_rom), 0x10000030, base=0x10000000), "real prologue fn wrongly marked bare ret"

    # 18. Fall-through & forward `bcc` into Ghidra-split non-prologue continuation
    #     (modeled on REALOS 0x1000e644 falling into 0x1000e64e and 0x1000fc60
    #     `bne 0x1000fc94` falling into 0x1000fcb8), plus negative controls:
    #     NEGATIVE 1: terminated (`ret` + 0x0000 pad) before non-prologue -> MUST NOT extend.
    #     NEGATIVE 2: fall-through into real FR30 prologue (`st rp,@-r15`) -> MUST NOT extend.
    ft_rom = bytearray(0x80)
    # +0x00..+0x0A: `st rp,@-r15; ldi:32 #0x1000d4e2,r12; call @r12` -> falls through into +0x0A
    ft_rom[0x00:0x0A] = bytes([0x17, 0x81, 0x9F, 0x8C, 0x10, 0x00, 0xD4, 0xE2, 0x97, 0x1C])
    # +0x0A..+0x16: continuation `ldi:32 #0x1000d320,r12; call @r12; ld @r15+,rp; ret`
    ft_rom[0x0A:0x16] = bytes([0x9F, 0x8C, 0x10, 0x00, 0xD3, 0x20, 0x97, 0x1C, 0x07, 0x81, 0x97, 0x20])
    # +0x16..+0x18: 0x0000 alignment pad, then +0x18 non-prologue unrelated block
    ft_rom[0x16:0x18] = bytes([0x00, 0x00])
    ft_rom[0x18:0x1C] = bytes([0xC0, 0x14, 0x97, 0x20])
    # +0x20..+0x28: `bne +0x06 (-> +0x28); bra:d +0x0c (-> +0x32); ldi:8 #0,r0`
    ft_rom[0x20:0x28] = bytes([0xE3, 0x03, 0xF0, 0x06, 0xC0, 0x00, 0x9F, 0xA0])
    # +0x28..+0x30: else block `ldi:8 #1,r0` falling into +0x30 merge tail `ret:d; nop`
    ft_rom[0x28:0x30] = bytes([0xC0, 0x10, 0xC0, 0x20, 0xC0, 0x30, 0xC0, 0x40])
    ft_rom[0x30:0x34] = bytes([0x9F, 0x20, 0x9F, 0xA0])
    # +0x40..+0x44: fall-through into real prologue at +0x44 (`st rp,@-r15; ret`)
    ft_rom[0x40:0x44] = bytes([0xC0, 0x14, 0xC0, 0x24])
    ft_rom[0x44:0x48] = bytes([0x17, 0x81, 0x97, 0x20])
    ft_svas = [0x10000000, 0x1000000A, 0x10000018, 0x10000020, 0x10000028, 0x10000030, 0x10000034, 0x10000040, 0x10000044, 0x10000048]
    # Fall-through extends 0x00..0x0A -> 0x18 (stops at ret+pad, does NOT swallow +0x18!)
    assert _extend_stock_extent(bytes(ft_rom), 0x10000000, 0x0A, ft_svas, base=0x10000000) == 0x18
    # bcc-to-end extends 0x20..0x28 -> 0x30 -> 0x34 (swallows else + merge tail, stops at ret:d!)
    assert _extend_stock_extent(bytes(ft_rom), 0x10000020, 0x08, ft_svas, base=0x10000000) == 0x14
    # Negative control 1: terminated block (+0x0A..+0x18 ends with ret+0x0000) MUST NOT swallow +0x18
    assert _extend_stock_extent(bytes(ft_rom), 0x1000000A, 0x0E, ft_svas, base=0x10000000) == 0x0E
    # Negative control 2: fall-through hitting real FR30 prologue (+0x44) MUST NOT swallow +0x44
    assert _extend_stock_extent(bytes(ft_rom), 0x10000040, 0x04, ft_svas, base=0x10000000) == 0x04

    # 19. Register-scoped ldi:32 fallback scan (modeled on sram_FUN_100f04fc):
    #     POSITIVE: flash-sector data constants `ldi:32 #0x10010000, r1` and
    #               `ldi:32 #0x10008000, r4` are NOT reported as calls when only
    #               `call:d @r8` is unresolved.
    #     NEGATIVE 1: `ldi:32 #0x104bcf70, r8` (direct call register) IS reported.
    #     NEGATIVE 2: `ldi:32 #0x104bd000, r9; mov r9, r8; call @r8` (mov-copied
    #                 into call register) IS reported.
    reg_rom = bytearray(0x40)
    # +0x00: ldi:32 0x10010000, r1 (data constant)
    reg_rom[0x00:0x06] = bytes([0x9F, 0x81, 0x10, 0x01, 0x00, 0x00])
    # +0x06: ldi:32 0x104bcf70, r8 (hoisted callee)
    reg_rom[0x06:0x0C] = bytes([0x9F, 0x88, 0x10, 0x4B, 0xCF, 0x70])
    # +0x0C: call:d @r8; mov r1, r4
    reg_rom[0x0C:0x10] = bytes([0x9F, 0x18, 0x8B, 0x14])
    # +0x10: ldi:32 0x10008000, r4 (data constant)
    reg_rom[0x10:0x16] = bytes([0x9F, 0x84, 0x10, 0x00, 0x80, 0x00])
    # +0x16: ldi:32 0x104bd000, r9; mov r9, r8; call @r8
    reg_rom[0x16:0x20] = bytes([0x9F, 0x89, 0x10, 0x4B, 0xD0, 0x00, 0x8B, 0x98, 0x97, 0x18])
    # +0x20: ldi:32 0x80000292, r4; call @r4 (known RAM-flasher call -> NOT unresolved!)
    reg_rom[0x20:0x28] = bytes([0x9F, 0x84, 0x80, 0x00, 0x02, 0x92, 0x97, 0x14])
    reg_sites = [
        (0x1044F9F2 + 0x0C, None, None, None),
        (0x1044F9F2 + 0x1E, None, None, None),
        (0x1044F9F2 + 0x26, None, None, None),
    ]
    uregs = _unresolved_call_regs(bytes(reg_rom), reg_sites, base=0x1044F9F2)
    assert uregs == {8}, f"expected unresolved call reg {{8}} (RAM call @r4 excluded), got {uregs}"
    # If ONLY the RAM call @r4 is present, uregs must be empty
    assert _unresolved_call_regs(bytes(reg_rom), [(0x1044F9F2 + 0x26, None, None, None)], base=0x1044F9F2) == set()
    found_refs = _scan_ldi32_fn_refs(
        bytes(reg_rom), 0x1044F9F2, 0x28,
        {0x10010000, 0x10008000, 0x104BCF70, 0x104BD000},
        base=0x1044F9F2, call_regs=uregs,
    )
    assert found_refs == {0x104BCF70, 0x104BD000}, f"register-scoped ldi32 scan failed: {[hex(x) for x in found_refs]}"

    # 20. Spilled-pointer fallback guard: if an unresolved call reg (r8) is loaded
    #     from memory (`ld @(r14,-8), r8`), register scoping widens back to all
    #     ldi:32 #fn_va in the function so a spilled wrong callee in r1 is caught.
    spill_rom = bytearray(0x20)
    # +0x00: ldi:32 0x104bd000, r1 (spilled callee loaded into r1)
    spill_rom[0x00:0x06] = bytes([0x9F, 0x81, 0x10, 0x4B, 0xD0, 0x00])
    # +0x06: st r1, @(r14,-8); ld @(r14,-8), r8; call @r8
    spill_rom[0x06:0x0C] = bytes([0x3F, 0xE1, 0x2F, 0xE8, 0x97, 0x18])
    spill_uregs = _unresolved_call_regs(bytes(spill_rom), [(0x1044F9F2 + 0x0A, None, None, None)], base=0x1044F9F2)
    assert spill_uregs == {8}
    spill_refs = _scan_ldi32_fn_refs(bytes(spill_rom), 0x1044F9F2, 0x0C, {0x104BD000}, base=0x1044F9F2, call_regs=spill_uregs)
    assert spill_refs == {0x104BD000}, f"spilled-pointer guard failed to catch 0x104bd000: {spill_refs}"

    # 21. Shared-epilogue decoder & call-site guard:
    #     (a) sret leaf prologue (`st r4,@-r15; enter 4; ...; leave; addsp 4; ret`, 0x1045c290)
    #         is NOT a shared epilogue;
    #     (b) `ldi:32 0x10428ca0, r12` (imm low halfword 0x8ca0, 0x10428b80) must step +6
    #         and NOT misparse immediate byte 0x8c as `ldm0`;
    #     (c) any `st Ri,@-r15` push entry (e.g. `st r5,@-r15` 0x17 0x05) is NOT a teardown;
    #     (d) 4-byte `copop` (0x9F 0xC0 0x8C 0xA0) steps +4 and does NOT misparse payload 0x8C as `ldm0`;
    #     (e) a real non-prologue shared epilogue (`ldm1; leave; ld @r15+,rp; ret`) still returns True.
    ep21 = bytearray(0x48)
    ep21[0x00:0x14] = bytes([
        0x17, 0x04, 0x0F, 0x01, 0xC0, 0x8D, 0xA5, 0xCD,
        0x00, 0x5C, 0x10, 0x4C, 0xE3, 0xFC, 0x9F, 0x90, 0xA3, 0x01, 0x97, 0x20,
    ])
    ep21[0x14:0x24] = bytes([
        0xA8, 0x07, 0xE3, 0x10, 0xA4, 0x06, 0xED, 0x04,
        0x9F, 0x8C, 0x10, 0x42, 0x8C, 0xA0, 0x9F, 0x0C,
    ])
    ep21[0x24:0x2C] = bytes([0x8D, 0x0F, 0x9F, 0x90, 0x07, 0x81, 0x97, 0x20])
    ep21[0x2C:0x34] = bytes([0x17, 0x05, 0x8C, 0x01, 0x97, 0x20, 0x00, 0x00])
    ep21[0x34:0x3C] = bytes([0x9F, 0xC0, 0x8C, 0xA0, 0x97, 0x20, 0x00, 0x00])
    assert not _is_shared_epilogue(bytes(ep21), 0x1045C290, base=0x1045C290), "sret leaf falsely flagged as shared epilogue"
    assert not _is_shared_epilogue(bytes(ep21), 0x1045C290 + 0x14, base=0x1045C290), "ldi:32 imm 0x8ca0 falsely flagged as ldm0"
    assert _is_shared_epilogue(bytes(ep21), 0x1045C290 + 0x24, base=0x1045C290), "real shared epilogue missed"
    assert not _is_shared_epilogue(bytes(ep21), 0x1045C290 + 0x2C, base=0x1045C290), "general st Ri,@-r15 push falsely flagged as shared epilogue"
    assert not _is_shared_epilogue(bytes(ep21), 0x1045C290 + 0x34, base=0x1045C290), "4-byte copop payload 0x8c falsely flagged as ldm0"

    # 22. Push-run catalog split: stock_functions.tsv lists the same function twice, once at the C
    #     entry and once after its register pushes (0x1053ab02 `st r8,@-r15` -> 0x1053ab04;
    #     0x1053ed6c `stm0; stm1` -> 0x1053ed70).  The later start must be a ghost, or the real
    #     function's extent is cut to 2-4 bytes and every stock callee disappears.  A push run
    #     longer than 8 bytes, or one containing a non-push, must not qualify.
    gh = bytearray(0x40)
    gh[0x00:0x06] = bytes([0x17, 0x08, 0x17, 0x81, 0x0F, 0x01])              # st r8; st rp; enter
    gh[0x10:0x18] = bytes([0x8E, 0x0D, 0x8F, 0xF0, 0x17, 0x81, 0x0F, 0xB0])  # stm0; stm1; st rp; enter
    gh[0x20:0x26] = bytes([0x17, 0x08, 0x9B, 0x00, 0x17, 0x81])              # st r8; <non-push>; st rp
    B = 0x1053AB02
    kept = _filter_tsv_interior_ghosts([(B, B + 0x9D), (B + 2, B + 0x9D), (B + 0x10, B + 0x1F), (B + 0x14, B + 0x1F),
                                        (B + 0x20, B + 0x2F), (B + 0x24, B + 0x2F)],
                                       {B, B + 0x10, B + 0x20}, bytes(gh), base=B)
    assert B + 2 not in kept and B + 0x14 not in kept, f"push-run split ghosts kept: {sorted(hex(x) for x in kept)}"
    assert B + 0x24 in kept, "a split after a non-push instruction must stay a boundary"

    # 23. Baseline mode: a finding is pre-existing only when its function's bytes are identical in the
    #     baseline image at the same address; one changed byte (or a missing function) keeps it a failure.
    cb = bytearray(0x40); cb[0x10:0x18] = b"\x9f\x81\x10\x4b\xd0\x00\x97\x10"
    bb = bytearray(cb); bb2 = bytearray(cb); bb2[0x14] ^= 1
    f23 = [("f", 0x10000010, [0x104BD000], [])]
    assert _pre_existing(f23, bytes(cb), bytes(bb), {"f": 0x10000010}, {"f": 8}) == {"f"}, "identical bytes not excused"
    assert _pre_existing(f23, bytes(cb), bytes(bb2), {"f": 0x10000010}, {"f": 8}) == set(), "changed code wrongly excused"
    assert _pre_existing(f23, bytes(cb), bytes(bb), {}, {"f": 8}) == set(), "unmapped function wrongly excused"

    print("check_call_targets --self-test: PASS (23/23: multi-func #include-line-0 enum + BAD 002cb5cf8 2/2 + GOOD 97130afde 0/2 + same-TU -Os inline + __trap_* symmetry + partial-inline w/ BAD controls + switch-epilogue extent w/ prologue guard + asm/ISR boundary guard + soft-int runtime helper dual-gate + __abi_body back-map + TSV interior-ghost boundary guard + soft-float runtime helper dual-gate + closed TSV end_va extent bound + sret-prologue split ghost guard w/ missed-mismatch control + 8B/10B jump-thunk & 4B out-of-range bra:d arm & shared-epilogue guards + bare-ret bra epilogue guard + non-terminated fall-through/bcc-to-end continuation guard + register-scoped ldi32 fallback guard + spilled-pointer ld widening guard + shared-epilogue push-entry/multi-word/call-site guard)")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=str(ROOT))
    ap.add_argument("--files", nargs="*", default=[])
    ap.add_argument("--git-changed", nargs="?", const="HEAD~1", default=None,
                    help="Check C files under cpu/src/ changed since BASE (default HEAD~1)")
    ap.add_argument("--cand", default=None)
    ap.add_argument("--map", default=None)
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--self-test", action="store_true")
    ap.add_argument("--baseline-cand", default=None,
                    help="in-place BIN of the commit this change is based on: a finding whose function bytes are "
                         "identical there is pre-existing (same codegen), reported but not failed")
    args = ap.parse_args()

    repo = Path(args.repo).resolve()
    if args.self_test:
        rc = run_self_test(repo)
        if rc != 0 or (not args.files and args.git_changed is None):
            return rc

    file_list = list(args.files)
    if args.git_changed is not None:
        file_list.extend(_git_changed_c_files(repo, args.git_changed))
    # Deduplicate while preserving order
    seen = set()
    file_list = [f for f in file_list if not (f in seen or seen.add(f))]
    if not file_list:
        print("PASS: check_call_targets: 0 changed C files to check")
        return 0

    cand = args.cand or str(repo / "gnu-out" / "candidate_inplace.BIN")
    cmap = args.map or str(repo / "gnu-out" / "candidate_inplace.map")

    sys.path.insert(0, str(repo / "scripts"))
    import k10d_headers
    import check_call_deref as ccd

    stock_at = {}
    for f in k10d_headers.all_c_files(str(repo / "cpu" / "src")):
        rel = os.path.relpath(f, str(repo))
        for fn in k10d_headers.iter_c_functions(f):
            if fn.rom_va:
                stock_at[fn.c_name] = (fn.rom_va, rel)

    name_to_stock = {n: v[0] for n, v in stock_at.items()}
    real_stock_vas = {v[0] for v in stock_at.values()}
    for nm, va, _p in k10d_headers.all_entries():
        name_to_stock.setdefault(nm, va)
        real_stock_vas.add(va)
    lib911_stock_vas = set()
    tsv_stock_ranges = []
    tsv_end_map = {}
    for tsv, col_va, col_nm, strip_us in [
        (repo / "scripts/data/lib911_in_stock.tsv", 0, 1, True),
        (repo / "scripts/data/stock_functions.tsv", 0, 3, False),
    ]:
        if tsv.exists():
            is_lib911 = tsv.name == "lib911_in_stock.tsv"
            for line in tsv.read_text(errors="replace").splitlines():
                if line.startswith("#") or "\t" not in line:
                    continue
                parts = line.split("\t")
                if len(parts) > max(col_va, col_nm) and parts[col_nm].strip():
                    va_i = int(parts[col_va], 16)
                    if is_lib911:
                        lib911_stock_vas.add(va_i)
                    else:
                        end_i = int(parts[2], 16) if len(parts) > 2 else va_i
                        tsv_stock_ranges.append((va_i, end_i))
                        if end_i >= va_i:
                            tsv_end_map[va_i] = max(tsv_end_map.get(va_i, end_i), end_i)
                    nm = parts[col_nm].strip()
                    if strip_us:
                        if not nm.startswith("_") or nm.startswith("__"):
                            continue
                        nm = nm[1:]
                    name_to_stock.setdefault(nm, va_i)
    real_stock_vas |= lib911_stock_vas

    # Also treat any Softune lib911 / compiler runtime VA as excluded on both sides.
    runtime_stock_vas = set(lib911_stock_vas)
    for nm in LIBGCC_NAMES:
        if nm in name_to_stock:
            runtime_stock_vas.add(name_to_stock[nm])

    stock_to_name = {}
    for nm, va in name_to_stock.items():
        stock_to_name.setdefault(va, nm)

    cand_at = {}
    for line in Path(cmap).read_text(errors="replace").splitlines():
        m = re.match(r"\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+@?_(\w+)$", line)
        if m:
            cand_at[m.group(2)] = int(m.group(1), 16)
    global_cand_vas = set(cand_at.values())
    # Exclude syscall_traps.asm __trap_<X> target VAs symmetrically on stock side
    # (candidate side already excludes __trap_* in libgcc_vas).
    runtime_stock_vas |= _trap_stock_vas(cand_at, name_to_stock)

    back = _build_cand_back(cand_at, name_to_stock)

    targets = []
    tu_stock_vas = {}
    for f in file_list:
        p = Path(f) if os.path.isabs(f) else (repo / f)
        if not p.is_file():
            continue
        tu_fns = [fn.c_name for fn in k10d_headers.iter_c_functions(str(p))]
        tu_vas = {stock_at[n][0] for n in tu_fns if n in stock_at}
        for n in tu_fns:
            if n in stock_at and n in cand_at:
                targets.append(n)
                tu_stock_vas[n] = tu_vas

    if not targets:
        print(f"PASS: check_call_targets: 0 matched ROM functions across {len(file_list)} file(s)")
        return 0

    def extents(addrs):
        srt = sorted(set(addrs.values()))
        nxt = {x: y for x, y in zip(srt, srt[1:])}
        return {n: min(nxt.get(v, v + 0x800) - v, 0x8000) for n, v in addrs.items()}

    stock_bytes = Path(args.stock).read_bytes()
    tsv_boundary_vas = _filter_tsv_interior_ghosts(tsv_stock_ranges, real_stock_vas, stock_bytes)
    sorted_stock_vas = sorted(real_stock_vas | tsv_boundary_vas)
    s_len = _extents_bounded({n: v[0] for n, v in stock_at.items()}, sorted_stock_vas, tsv_end_map, stock_bytes)
    for n in targets:
        s_len[n] = _extend_stock_extent(stock_bytes, stock_at[n][0], s_len[n], sorted_stock_vas)

    # Prefer exact ELF symbol sizes from sibling inplace.elf when present (avoids
    # overrunning past the last function of a .ip_* section into .rodata/vtables).
    elf_sizes = {}
    cand_elf = Path(cand).parent / "inplace.elf"
    nm_bin = "/home/memorai/fr30-toolchain/bin/fr30-elf-nm"
    if cand_elf.is_file() and os.path.isfile(nm_bin):
        r = subprocess.run([nm_bin, "-S", str(cand_elf)], capture_output=True, text=True)
        if r.returncode == 0:
            for ln in r.stdout.splitlines():
                parts = ln.split()
                if len(parts) >= 4 and parts[2] in ("T", "t") and parts[3].startswith("_"):
                    try:
                        sz = int(parts[1], 16)
                        if sz > 0:
                            elf_sizes[parts[3][1:]] = min(sz, 0x8000)
                    except ValueError:
                        pass
    c_len_fallback = extents(cand_at)
    c_len = {n: elf_sizes.get(n, c_len_fallback[n]) for n in targets}

    S = ccd._run_parallel(args.stock, [(n, stock_at[n][0], s_len[n]) for n in targets])
    C = ccd._run_parallel(cand, [(n, cand_at[n], c_len[n]) for n in targets])

    cand_bytes = Path(cand).read_bytes()
    known_stock_vas = set(stock_to_name.keys())
    known_cand_vas = set(cand_at.values())

    s_direct = {}
    c_raw = {}
    for n in targets:
        sd = set()
        for ipc, tgt, _, _ in S[n]:
            if tgt is None:
                continue
            if _is_uncond_branch_site(stock_bytes, ipc) and (
                _is_bare_ret_epilogue(stock_bytes, tgt) or _is_shared_epilogue(stock_bytes, tgt)
            ):
                continue
            sd.add(tgt)
        s_uregs = _unresolved_call_regs(stock_bytes, S[n])
        if s_uregs:
            sd |= _scan_ldi32_fn_refs(stock_bytes, stock_at[n][0], s_len[n], known_stock_vas, call_regs=s_uregs)
        s_direct[n] = {
            v for v in sd
            if v not in runtime_stock_vas
        }

        cd = {tgt for _, tgt, _, _ in C[n] if tgt is not None}
        c_uregs = _unresolved_call_regs(cand_bytes, C[n])
        if c_uregs:
            cd |= _scan_ldi32_fn_refs(cand_bytes, cand_at[n], c_len[n], known_cand_vas, call_regs=c_uregs)
        c_raw[n] = cd

    libgcc_vas = {cva for k, cva in cand_at.items() if k in LIBGCC_NAMES or k.startswith("__trap_") or k.startswith("__") and any(k.endswith(s) for s in ("sf3", "df3", "sf2", "df2", "si3", "di3", "sfsi", "dfsi", "sisf", "sidf"))}
    for k, cva in cand_at.items():
        if _is_soft_runtime_helper(k, name_to_stock):
            libgcc_vas.add(cva)
    unknown_cvas = sorted({cva for s in c_raw.values() for cva in s if cva not in back and cva not in libgcc_vas})
    helper_map = {}
    if unknown_cvas:
        all_cand_addrs = sorted(global_cand_vas | set(unknown_cvas))
        nxt_cand = {x: y for x, y in zip(all_cand_addrs, all_cand_addrs[1:])}
        H = ccd._run_parallel(cand, [(f"__h_{v:x}", v, min(nxt_cand.get(v, v + 0x40) - v, 0x200)) for v in unknown_cvas])
        for v in unknown_cvas:
            h_callees = {back.get(tgt, tgt) for _, tgt, _, _ in H[f"__h_{v:x}"] if tgt is not None and tgt not in libgcc_vas}
            h_callees = {x for x in h_callees if x not in runtime_stock_vas}
            # Candidate-only helper (not in stock symbol map `back`):
            # expand to its direct stock callees (empty if pure indirect vcall wrapper).
            helper_map[v] = h_callees

    c_direct = {}
    for n in targets:
        out = set()
        for cva in c_raw[n]:
            if cva in libgcc_vas:
                continue
            if cva in back:
                if back[cva] not in runtime_stock_vas:
                    out.add(back[cva])
            elif cva in helper_map:
                out |= helper_map[cva]
            else:
                out.add(cva)
        c_direct[n] = out

    findings = _compare_targets(targets, stock_at, tu_stock_vas, s_direct, c_direct)
    pre_existing = set()
    if args.baseline_cand:
        pre_existing = _pre_existing(findings, cand_bytes, Path(args.baseline_cand).read_bytes(), cand_at, c_len)
    for n, sva, extra, missing in findings:
        tag = "PRE-EXISTING " if n in pre_existing else ""
        print(f"{tag}MISMATCH {n} (stock 0x{sva:08x}):")
        if extra:
            print("  EXTRA   in cand:", [f"0x{v:08x}({stock_to_name.get(v, '?')})" for v in extra])
        if missing:
            print("  MISSING in cand:", [f"0x{v:08x}({stock_to_name.get(v, '?')})" for v in missing])

    new = [f for f in findings if f[0] not in pre_existing]
    if not new:
        note = f"; {len(pre_existing)} pre-existing (byte-identical to baseline)" if pre_existing else ""
        print(f"PASS: check_call_targets: 0 call-target mismatches introduced across {len(targets)} function(s) "
              f"({len(file_list)} file(s)){note}")
        return 0
    print(f"FAIL: check_call_targets: {len(new)} function(s) with call-target mismatches"
          + (f" (+{len(pre_existing)} pre-existing)" if pre_existing else ""))
    return 1


if __name__ == "__main__":
    sys.exit(main())
