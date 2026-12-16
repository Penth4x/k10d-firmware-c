#!/usr/bin/env python3
"""gen_rodata_fnptrs.py — relocate un-relocated function pointers in harvested rodata.

See scripts/find_rodata_fnptrs.py for the problem. The overlay keeps original rodata byte-identical
except recognised vtables; dispatch/state tables Ghidra didn't tag as vtables keep ORIGINAL code
addresses, so packed code calling through them runs un-relocated original code and derails.

This emits cpu/gen/rodata_fnptrs.asm: one tiny CONST section per un-relocated function-pointer word,
placing the PACKED symbol at that exact rodata address (LOCATE=<addr>). Only the fn-ptr words change
(no table-boundary guessing); the linker resolves each symbol to its packed address and overlay_fr.py
overlays the S-records. Stock calls these functions at their original addresses; relocating makes the
candidate call the identical recompiled (packed) functions, so behaviour matches stock.

IMPORTANT — do NOT relocate blindly. A blanket relocation of every rodata word equal to a function
origVA REGRESSES boot: some words are DATA that merely happens to equal a function address (keys,
constants, non-call tables), and relocating them corrupts early boot (seen crashing
initialize_seven_subobject_container). So relocation is gated on CONFIRMED_TABLES — address ranges of
dispatch tables proven reached-and-derailing by the emulator (FRN_NO_REBOOT trace). Add a range only
after a trace shows packed code calling an original fn-ptr from it. The finder
(scripts/find_rodata_fnptrs.py) lists all candidates; this generator relocates only the confirmed set.

cpu/build.sh step [2] globs cpu/gen/*.asm, so the file is picked up with no further wiring.
Idempotent: regenerate any time. Run from the repo root.
"""
# Confirmed reached-and-derailing dispatch tables (half-open [lo,hi) byte ranges). Add entries only
# after an emulator trace proves packed code dispatches through an original fn-ptr in the range.
CONFIRMED_TABLES = [
    (0x105a7e24, 0x105a7f64),   # cpucom / ui_task5 ({value,handler}) table -> ui_task5_body etc. (blocker #4)
    # d327: FRN_INPLACE proved packed code dispatches these ORIGINAL vtable fn-ptr words. They are
    # GENUINE Cfront vtable .fn slots (verified: clean {adj,fn} layout, every .fn is a 0x1052xxxx
    # code addr). Relocating them first LOOKED like a regression (derail INSIDE initialize_seven_
    # subobject_container) — but that only EXPOSED a B-9 scaling bug in the now-reached packed
    # fill_struct_from_lookup_table (`&field_0x108 + iVar4` scaled the byte step x4 -> object
    # overrun). With that fixed, these relocate cleanly. (The original jump was accidentally-correct.)
    (0x105f923c, 0x105f9240),   # cls_105f91c0 vtbl slot -> store_value_to_pointer_10527820
    (0x105f924c, 0x105f9250),   # cls_105f91c0 vtbl slot -> fill_struct_from_lookup_table (10527828)
    (0x105f92cc, 0x105f92d0),   # cls_105f9250 vtbl slot -> store_value_to_pointer_10527aee
    (0x105f92dc, 0x105f92e0),   # cls_105f9250 vtbl slot -> fill_struct_from_lookup_table (10527828)
    (0x10564ef4, 0x10564ef8),   # dispatch table -> dispatch_object_teardown_103a5702
    # d-12-12: the kernel's startup (FUN_1000ed0a, t0) loads this word and calls it -- trace: LD32 rom:0x10011cb4 =
    # &validate_and_store_task_params, then CALL 0x1000d100 (stock's copy) on every boot (first_boot, capture,
    # user_update: the only kernel entry into original code left)
    (0x10011cb4, 0x10011cb8),   # kernel startup table -> validate_and_store_task_params (0x1000d100)
    # d-12-12: the kernel service table, {function, negative service code} x 47. The dispatcher (FUN_1000d2cc)
    # calls through it -- trace (user_update, ic 306M): CALL call_kernel_service_at_0x1000d3ce (0x1000fe60, from
    # 0x10011e94), stock's copy. The code words are not function addresses and are left alone.
    (0x10011df4, 0x10011f6c),   # kernel service table
    # d350 (task #24): live RTOS jump/fn-ptr tables & missed Cfront vtable slots.
    # test_task_state_bit.asm loads 0x10011d84 and jumps through it (13 entries -> caseD_* labels);
    # dispatch_kernel_service_100119d8.c calls through PTR_FUN_10011db8 (15 entries -> return_*).
    # Without relocating them, in-place builds jump straight into erased flash.
    (0x10011d84, 0x10011db8),   # test_task_state_bit jump table (13 entries)
    (0x10011db8, 0x10011df4),   # dispatch_kernel_service_100119d8 table PTR_FUN_10011db8 (15 entries)
    (0x105626ac, 0x105626b0),   # cls_10562400 vtable 0x10562698 slot +0x14 -> FUN_103915d2
    (0x105d54f4, 0x105d54f8),   # cls_105d54e0 vtable 0x105d54e0 slot +0x14 -> cls_105d54e0_advance_offsets (0x1050b102)
]
import os, re, struct, glob, bisect, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FW   = open("/home/memorai/k10d-re/FWDC162B.BIN","rb").read()
BASE = 0x10000000
CODE_LO, CODE_HI = 0x10008000, 0x10622400
def r32(a): return struct.unpack(">I", FW[a-BASE:a-BASE+4])[0]

va2name = {}
hdr = re.compile(r'@k10d\s+(\w+)\s+@\s+0x([0-9a-fA-F]{8})')
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import k10d_headers
for _n, _va, _p in k10d_headers.all_entries(asm=False):
    va2name[_va] = _n
# ALSO map HARVESTED functions — their body is in cpu/gen/<name>.asm, which now carries the SAME
# @k10d header as the C files (added when the valueless .c.handasm were deleted). Their packed symbol
# still links, so a fn-ptr/vector that targets a harvested function's origVA can be relocated to it
# (e.g. the TBR vector-table entries pointing at rtos_dispatch_entry / the ISR stubs). Without this
# gen could only relocate pointers to COMPILED functions, leaving the whole harvested kernel/ISR set
# dispatched through raw original addresses.
for _n, _va, _p in k10d_headers.all_entries(c=False):
    va2name.setdefault(_va, _n)

# ranges already covered by vtables.asm (don't double-emit)
vt = []; cur = None
for line in open(ROOT+"/cpu/gen/vtables.asm", encoding="latin-1"):
    m = re.search(r'\.SECTION\s+VT_([0-9a-fA-F]+),\s*CONST,\s*LOCATE=0x([0-9a-fA-F]+)', line)
    if m:
        if cur: vt.append(cur)
        cur = [int(m.group(2),16), int(m.group(2),16)]
    elif cur is not None and re.search(r'\.DATA\.L', line):
        cur[1] += 4
if cur: vt.append(cur)
vt.sort(); vlo = [v[0] for v in vt]
def in_vt(a):
    i = bisect.bisect_right(vlo, a) - 1
    return i >= 0 and vt[i][0] <= a < vt[i][1]

# confirmed individual fn-ptr addresses (from scripts/find_called_fnptrs.py: read-then-executed in a
# trace => a real called fn-ptr, zero data false positives). Union with CONFIRMED_TABLES ranges.
addrs = set()
for (tlo, thi) in CONFIRMED_TABLES:
    addrs.update(range(tlo & ~3, thi, 4))
CONF = os.path.join(ROOT, "scripts", "confirmed_fnptrs.txt")
if os.path.exists(CONF):
    addrs.update(int(x, 16) for x in open(CONF).read().split() if x.strip())

out = ["; rodata function-pointer relocations (generated by scripts/gen_rodata_fnptrs.py).",
       "; One CONST word per un-relocated fn-ptr in a CONFIRMED dispatch table / confirmed-called",
       "; address: places the PACKED symbol at the original rodata address so packed code dispatching",
       "; through the table reaches the recompiled function. Gated on CONFIRMED_TABLES +",
       "; scripts/confirmed_fnptrs.txt (emulator-proven) — NOT blanket (that regresses boot)."]
# A relocation target must be a genuine DATA function-pointer word, NOT an instruction immediate.
# Code and rodata interleave in this XIP image, so an address being in the rodata range is not enough:
# the immediate operand of an `ldi:32 #fnaddr,rN` (opcode 9f 8x at a-2) reads as a fn-ptr word and is
# "read-then-executed" (ldi loads it; the following `call @rN` jumps to it), so the finder can mis-list
# it. Relocating one is doubly wrong: (1) it rewrites executable code, and (2) a real fn-ptr word is
# 4-byte aligned while an immediate often is not — a .DATA.L at a non-aligned LOCATE is bumped by the
# assembler to the next word boundary, stamping the packed address 2 bytes too high and clobbering the
# adjacent instruction (this corrupted the `call @r12` in parse_float_string_to_fixed @0x10546f26 ->
# null-object cascade -> crash at 0x10491cda). Original code calling original code already matches
# stock, so these need no relocation. Skip them (misaligned, or preceded by an ldi:32 opcode).
def is_instr_immediate(a):
    if a & 3:                                   # a real fn-ptr table word is always 4-byte aligned
        return True
    o = a - BASE
    return o >= 2 and FW[o-2] == 0x9f and 0x80 <= FW[o-1] <= 0x9f   # ldi:32 immediate operand
n = 0; skipped = []
for a in sorted(addrs):
    if is_instr_immediate(a):
        skipped.append(a); continue
    v = r32(a)
    if CODE_LO <= v < CODE_HI and v in va2name and not in_vt(a):
        out.append(f"\t.SECTION\tFP_{a:08x}, CONST, LOCATE=0x{a:08x}")
        out.append(f"\t.DATA.L\t_{va2name[v]}")
        n += 1
# NOT redirected, on purpose: the flash programmer stock copies into RAM (copy_rodata_to_sram_10008114:
# 0x10008388..+0x137e -> 0x8000067c) calls a kernel service by literal address (0x100083b0: ldi:32 #0x1000fe60,r12;
# int #0x40). 0x1000fe60 is in flash sector 0 (0x10000000-0x1000FFFF), which the updater never erases (its erase
# loop starts at 0x10010000), so the call is safe while the rest of flash is rewritten. Pointing it at the
# recompiled copy (0x108xxxxx) would call code the update is overwriting. It stops being stock code only when the
# recompiled kernel itself lives in sector 0.
if skipped:
    print(f"  skipped {len(skipped)} instruction-immediate (non-rodata) addrs: "
          + " ".join(f"0x{a:08x}" for a in skipped))
out.append("\t.END")
# Write only if changed — an unconditional rewrite bumps the mtime every build, forcing the gen
# obj to reassemble and the whole link to re-run even when nothing changed (defeats make's no-op).
_dst = ROOT+"/cpu/gen/rodata_fnptrs.asm"; _new = "\n".join(out)+"\n"
try: _old = open(_dst, encoding="utf-8", errors="replace").read()   # the SAME encoding it is written in:
except OSError: _old = None                                            # latin-1 here never matched (an em-dash in the header)
if _old != _new:
    open(_dst, "w", encoding="utf-8").write(_new); print(f"wrote cpu/gen/rodata_fnptrs.asm: {n} function-pointer relocations")
else:
    print(f"cpu/gen/rodata_fnptrs.asm unchanged ({n} relocations)")
