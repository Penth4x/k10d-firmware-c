#!/usr/bin/env python3
"""check_access_widths_gate.py -- HARD gate guard for binary-vs-stock access-width mismatches.

Zero-allowlist check on stock FWDC162B.BIN vs compiled candidate ELF (resolving __abi_body
and exact symbol sizes via nm -S, with basic-block-local imm + rel offset tracking):
  1. [SOURCE_SPLIT_32BIT_FIELD] No `<< 16) | (uint16_t)` split-field 32-bit reads over
     narrower uint8_t struct members (e.g., dispatch_mode_change_event_103a6390,
     cls_105a023c_new).
  2. [BINARY_MMIO_RAM_ABS_WIDTH] Zero width mismatches on non-ROM absolute addresses
     (MMIO / on-chip I/O / SDRAM).
  3. [BINARY_WIDER_ST_OVERWRITE] No non-RTOS function (without dynamic mul-scaled bases)
     may emit a disjoint wider store at offset O covering bytes [O, O+W_cand) that stock
     never wrote (catches big-endian overwrites like dispatch_event_by_id_104130aa +0x14fc,
     init_object_with_two_ids_1039ff4c +0x4, register_menu_item_state +0xc,
     set_flag_and_dispatch_state +0xc).
  4. [BINARY_WIDER_LD_MISMATCH] No non-RTOS function may emit a disjoint wider load at
     offset O where stock only read a single narrow field (not GCC multi-byte load-merging
     of >=2 adjacent bytes in [O, O+W_cand)), nor replace stock's unaligned-safe two-halfword
     lduh pair (O and O+2 -> 32-bit ld) with a 4-byte ld.
  5. [BINARY_NARROWER_FIELD_LD] No non-RTOS function may emit a disjoint narrower 1-byte
     load at offset O >= 0x10 where stock only does a 2-byte lduh (catches big-endian
     high-byte truncation like compute_and_dispatch_pixel_offset +0x14/+0x26).
  6. [SOURCE_STACK_BE_WIDEN] No local 32-bit array element `arr[i] = narrow_fn(...)`
     may store an 8-bit/16-bit funcs.h return value into a 32-bit stack array slot
     (on big-endian FR30, 32-bit st puts the narrow value at +3/+2 instead of +0,
     corrupting callees that read a struct byte/halfword at +0 — e.g. cpucom_poll_driver).
  7. [BINARY_STACK_RECORD_BE_WIDEN] No non-RTOS function where stock writes a call
     return value r4 via `stb/sth r4,@(r14,-N)` into a stack record passed to a callee
     may emit zero `stb`/`sth` instructions while emitting 32-bit `st` into the stack.
  8. [BINARY_INDIRECT_MMIO_WIDTH] Every indirect-MMIO accessor (functions writing the
     0x00000300 bus-sync register, i.e., SDHC indirect MMIO driver) must preserve exact
     stock load/store instruction widths (prevents GCC -Os narrowing 32->16 or 16->8 on
     non-volatile SDHC register pointers like layout_ready_chk2,
     set_high_byte_of_struct_field, check_bit_8_of_nested_pointer).
  9. [BINARY_ROM_ABS_WIDER_LD] No non-RTOS function may emit a wider load on a ROM
     absolute address (0x10000000..0x11000000) than stock (with r14-spill tracking,
     catching uint32_t declarations of 16-bit/8-bit ROM constants like
     draw_viewfinder_crosshair _DAT_10567626/_DAT_10567628 and send_buffer_in_chunks
     uRam105a72fe).
 10. [BINARY_MISALIGNED_ABS_ACCESS] No non-RTOS function may emit a misaligned
     absolute load/store (addr % width != 0) on FR30 (where hardware silently masks
     low address bits — e.g. draw_viewfinder_crosshair @0x10567626,
     quantize_exposure_value @0x105a47fa..480e, send_buffer_in_chunks @0x105a72fe).
 11. [SOURCE_MISALIGNED_SCALAR_EXTERN] No value-accessed scalar extern in globals.h
     (DAT_/_DAT_/uRam/iRam/sRam/bRam/cRam) may have addr % sizeof(type) != 0.

Exit 0 on PASS, 1 on any violation or missing required input.
"""
import argparse
import collections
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

BR_RE = re.compile(r"^(b(?:ra|eq|ne|c|nc|n|p|v|nv|lt|ge|le|gt|ls|hi))(:d)?[:\s]+0x([0-9a-fA-F]+)")
LDI = re.compile(r"^ldi:(?:8|20|32)\s+#(-?0x[0-9a-fA-F]+|-?\d+),(r\d+)$")
MOV = re.compile(r"^mov\s+(r\d+),(r\d+)$")
ADD_IMM = re.compile(r"^(?:add|addn|add2)\s+#(-?0x[0-9a-fA-F]+|-?\d+),(r\d+)$")
ADD_REG = re.compile(r"^(?:add|addn)\s+(r\d+),(r\d+)$")
LD_IDX = re.compile(r"^(ld|lduh|ldub)\s+@\(r13,(r\d+)\),(r\d+)$")
ST_IDX = re.compile(r"^(st|sth|stb)\s+(r\d+),@\(r13,(r\d+)\)$")
LD_REG = re.compile(r"^(ld|lduh|ldub)\s+@(r\d+),(r\d+)$")
ST_REG = re.compile(r"^(st|sth|stb)\s+(r\d+),@(r\d+)$")
DMOV = re.compile(r"^(dmov|dmovh|dmovb)\s+(?:@(0x[0-9a-fA-F]+),r13|r13,@(0x[0-9a-fA-F]+))$")
ST_R14 = re.compile(r"^st\s+(r\d+),@\(r14,(-?\d+)\)$")
LD_R14 = re.compile(r"^ld\s+@\(r14,(-?\d+)\),(r\d+)$")
STB_R14_R4 = re.compile(r"^stb\s+r4,@\(r14,(-?\d+)\)$")
STH_R14_R4 = re.compile(r"^sth\s+r4,@\(r14,(-?\d+)\)$")
R14_ARG = re.compile(r"^(?:addn|add|mov)\s+r14,(r[4567])$")
ST_STACK = re.compile(r"^st\s+r\d+,@\(r1[45],")
NARROW_RET_DECL = re.compile(
    r"^\s*(?:extern\s+)?(?:(?:unsigned|signed)\s+)?"
    r"(?:uint8_t|int8_t|byte|uchar|char|uint16_t|int16_t|ushort|short|bool|_Bool)\s+"
    r"([A-Za-z_]\w*)\s*\(",
    re.M,
)
LOCAL_32BIT_ARR = re.compile(
    r"\b(?:uint32_t|int32_t|u32|s32|uint|int|unsigned\s+int|long|unsigned\s+long)\s+"
    r"([A-Za-z_]\w*)\s*\[\s*\d+\s*\]"
)
W = {"ld": 4, "st": 4, "dmov": 4, "lduh": 2, "sth": 2, "dmovh": 2, "ldub": 1, "stb": 1, "dmovb": 1}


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


def scan_widths(buf: bytes, va: int):
    frdis.FW = buf
    frdis.BASE = va
    insns = []
    targets = set()
    has_mul = False
    pc = va
    end = va + len(buf)
    while pc + 2 <= end:
        try:
            t, step = frdis.dis1(pc)
        except Exception:
            break
        if step <= 0:
            step = 2
        if pc + step > end:
            break
        t = re.sub(r" <[^>]*>", "", t).strip()
        if t.startswith(("mul ", "mulu ", "mulh ", "muluh ")):
            has_mul = True
        bm = BR_RE.match(t)
        if bm:
            targets.add(int(bm.group(3), 16))
        insns.append((pc, t))
        pc += step

    val = {}
    spills = {}
    out = collections.defaultdict(set)
    post_delay_action = None  # 'clear' | 'clobber_call' | None
    for cur_pc, t in insns:
        if cur_pc in targets and post_delay_action is None:
            val.clear()
        op = t.split()[0].split(":")[0]
        is_delayed = ":d" in t.split()[0]
        if op == "call":
            if is_delayed:
                post_delay_action = "clobber_call"
            else:
                for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                    val.pop(r, None)
            continue
        if op in (
            "bra", "beq", "bne", "bc", "bnc", "bn", "bp", "bv", "bnv",
            "blt", "bge", "ble", "bgt", "bls", "bhi", "jmp", "ret", "reti",
        ):
            if op in ("bra", "jmp", "ret", "reti"):
                if is_delayed:
                    post_delay_action = "clear"
                else:
                    val.clear()
            continue

        def record(d_dir, w, base, idx_imm=None):
            vb = val.get(base)
            if base == "r15" or (base == "r14" and not (vb and vb[0] == "imm")):
                return
            if idx_imm is not None:
                if vb and vb[0] == "imm" and vb[1] >= 0x1000:
                    out[(d_dir, ("abs", (vb[1] + idx_imm) & 0xFFFFFFFF))].add(w)
                elif vb and vb[0] == "rel" and vb[1] not in ("r14", "r15") and (vb[2] + idx_imm) > 0:
                    out[(d_dir, ("off", vb[2] + idx_imm))].add(w)
                elif idx_imm > 0:
                    out[(d_dir, ("off", idx_imm))].add(w)
            else:
                if vb and vb[0] == "imm" and vb[1] >= 0x1000:
                    out[(d_dir, ("abs", vb[1]))].add(w)
                elif vb and vb[0] == "rel" and vb[1] not in ("r14", "r15") and vb[2] > 0:
                    out[(d_dir, ("off", vb[2]))].add(w)

        m = ST_R14.match(t)
        if m:
            r, off = m.group(1), int(m.group(2))
            if r in val and val[r][0] == "imm":
                spills[off] = val[r]
            else:
                spills.pop(off, None)
        elif (m := LD_R14.match(t)):
            off, r = int(m.group(1)), m.group(2)
            if off in spills:
                val[r] = spills[off]
            else:
                val.pop(r, None)
        elif (m := LDI.match(t)):
            val[m.group(2)] = ("imm", int(m.group(1), 0))
        elif (m := MOV.match(t)):
            s, d = m.group(1), m.group(2)
            val[d] = val[s] if s in val else ("rel", s, 0)
        elif (m := ADD_IMM.match(t)):
            k, r = int(m.group(1), 0), m.group(2)
            if r in val:
                val[r] = (
                    ("imm", (val[r][1] + k) & 0xFFFFFFFF)
                    if val[r][0] == "imm"
                    else ("rel", val[r][1], val[r][2] + k)
                )
            elif r not in ("r14", "r15"):
                val[r] = ("rel", r, k)
        elif (m := ADD_REG.match(t)):
            s, d = m.group(1), m.group(2)
            vs, vd = val.get(s), val.get(d)
            if vd and vd[0] == "imm" and (not vs or vs[0] == "rel") and s not in ("r14", "r15"):
                val[d] = ("rel", vs[1] if vs else s, (vs[2] if vs else 0) + vd[1])
            elif vs and vs[0] == "imm" and (not vd or vd[0] == "rel") and d not in ("r14", "r15"):
                val[d] = ("rel", vd[1] if vd else d, (vd[2] if vd else 0) + vs[1])
            else:
                val.pop(d, None)
        elif (m := LD_IDX.match(t)):
            v13 = val.get("r13")
            if v13 and v13[0] == "imm":
                record("ld", W[m.group(1)], m.group(2), v13[1])
            val.pop(m.group(3), None)
        elif (m := ST_IDX.match(t)):
            v13 = val.get("r13")
            if v13 and v13[0] == "imm":
                record("st", W[m.group(1)], m.group(3), v13[1])
        elif (m := LD_REG.match(t)):
            record("ld", W[m.group(1)], m.group(2), None)
            val.pop(m.group(3), None)
        elif (m := ST_REG.match(t)):
            record("st", W[m.group(1)], m.group(3), None)
        elif (m := DMOV.match(t)):
            w = W[m.group(1)]
            if m.group(2):
                out[("ld", ("abs", int(m.group(2), 16)))].add(w)
                val.pop("r13", None)
            else:
                out[("st", ("abs", int(m.group(3), 16)))].add(w)
        elif "," in t:
            val.pop(t.rsplit(",", 1)[1].strip(), None)

        if post_delay_action == "clear":
            val.clear()
            post_delay_action = None
        elif post_delay_action == "clobber_call":
            for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                val.pop(r, None)
            post_delay_action = None
    has_lsl16 = any("lsl #16," in t for _, t in insns)
    has_r14_arg = any(R14_ARG.match(t) for _, t in insns)
    writes_0300 = any(
        val_t.startswith("ldi:") and ("#0x300," in val_t or "#768," in val_t)
        for _, val_t in insns
    )
    mem_ops = tuple(sorted({t.split()[0] for _, t in insns if t.split()[0] in ("ld", "lduh", "ldub", "st", "sth", "stb")}))
    call_ret_stb = []
    call_ret_sth = []
    if has_r14_arg:
        for i, (_, t) in enumerate(insns):
            if t.startswith("call"):
                for j in range(i + 1, min(i + 5, len(insns))):
                    t2 = insns[j][1]
                    mb = STB_R14_R4.match(t2)
                    if mb:
                        call_ret_stb.append(int(mb.group(1)))
                        break
                    mh = STH_R14_R4.match(t2)
                    if mh:
                        call_ret_sth.append(int(mh.group(1)))
                        break
    stack_info = (
        call_ret_stb,
        call_ret_sth,
        any(t.startswith("stb ") for _, t in insns),
        any(t.startswith("sth ") for _, t in insns),
        any(ST_STACK.match(t) for _, t in insns),
        writes_0300,
        mem_ops,
    )
    return out, has_mul, has_lsl16, stack_info


def check_source_split_fields(root: str):
    errs = []
    funcs_h = os.path.join(root, "cpu", "include", "funcs.h")
    narrow_fns = set()
    if os.path.isfile(funcs_h):
        narrow_fns = set(NARROW_RET_DECL.findall(open(funcs_h, errors="replace").read()))
    globals_h = os.path.join(root, "cpu", "include", "globals.h")
    misaligned_externs = {}
    if os.path.isfile(globals_h):
        type_sz = {
            "uint32_t": 4, "int32_t": 4, "uint": 4, "int": 4,
            "unsigned int": 4, "long": 4, "unsigned long": 4, "float": 4,
            "undefined4": 4, "dword": 4,
            "uint16_t": 2, "int16_t": 2, "ushort": 2, "short": 2,
            "unsigned short": 2, "undefined2": 2, "word": 2,
        }
        ext_re = re.compile(
            r"^\s*extern\s+(?:volatile\s+)?(?:const\s+)?"
            r"(uint32_t|int32_t|uint16_t|int16_t|unsigned\s+int|unsigned\s+short|unsigned\s+long|"
            r"uint|int|ushort|short|long|float|undefined4|undefined2|dword|word)\s+"
            r"((?:_?DAT_|[uiwscb]Ram)([0-9a-fA-F]{8}))\s*;",
            re.M,
        )
        for m in ext_re.finditer(open(globals_h, errors="replace").read()):
            ty = " ".join(m.group(1).split())
            sym = m.group(2)
            addr = int(m.group(3), 16)
            sz = type_sz.get(ty, 0)
            if sz > 1 and (addr % sz) != 0:
                misaligned_externs[sym] = (ty, addr, sz)
    mis_pat = (
        re.compile(r"(?<![&\w])(" + "|".join(re.escape(k) for k in sorted(misaligned_externs)) + r")\b")
        if misaligned_externs
        else None
    )
    for p in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        t = open(p, errors="replace").read()
        rel = os.path.relpath(p, root)
        if mis_pat:
            # Strip comments so docstring mentions don't trigger
            t_noc = re.sub(r"/\*.*?\*/", "", t, flags=re.S)
            t_noc = re.sub(r"//[^\n]*", "", t_noc)
            seen_mis = set()
            for m in mis_pat.finditer(t_noc):
                sym = m.group(1)
                if sym in seen_mis:
                    continue
                seen_mis.add(sym)
                ty, addr, sz = misaligned_externs[sym]
                errs.append(
                    (
                        "SOURCE_MISALIGNED_SCALAR_EXTERN",
                        rel,
                        f"value access to misaligned `{ty} {sym}` (0x{addr:08x} % {sz} = {addr % sz} != 0)",
                    )
                )
        if "<< 16) | (uint16_t)" in t:
            errs.append(
                (
                    "SOURCE_SPLIT_32BIT_FIELD",
                    rel,
                    "split 32-bit field read `<< 16) | (uint16_t)` over struct members",
                )
            )
        if narrow_fns:
            arrs = set(LOCAL_32BIT_ARR.findall(t))
            for a in sorted(arrs):
                for m in re.finditer(rf"\b{re.escape(a)}\s*\[[^\]]+\]\s*=\s*([A-Za-z_]\w*)\s*\(", t):
                    fn = m.group(1)
                    if fn in narrow_fns:
                        errs.append(
                            (
                                "SOURCE_STACK_BE_WIDEN",
                                rel,
                                f"narrow-returning {fn}() stored into 32-bit local array `{m.group(0)}...)` (big-endian byte/halfword offset bug)",
                            )
                        )
    return errs


def check_binary(root: str, elf_path: str, stock_path: str, nm_bin: str):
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
    for p in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        head = open(p, errors="replace").read(400)
        m = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", head)
        if m:
            va_list.append((int(m.group(2), 16), m.group(1), os.path.relpath(p, root)))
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
        cb = read_seg(elf_data, segs, c_entry[0], c_entry[1])
        if not cb:
            continue
        checked += 1
        sw, s_mul, s_lsl16, s_stk = scan_widths(stock_bin[off : off + sz], va)
        cw, c_mul, _, c_stk = scan_widths(cb, c_entry[0])

        # (7) Stock builds stack record with call->stb/sth r4,@(r14,-N) passed to callee,
        #     but candidate emits 0 stb/sth while emitting 32-bit st to stack (BE widening bug).
        s_ret_stb, s_ret_sth, _, _, _, s_w300, s_mops = s_stk
        _, _, c_has_stb, c_has_sth, c_has_st_stack, _, c_mops = c_stk
        if s_w300 and (set(c_mops) - set(s_mops)):
            errs.append(
                (
                    "BINARY_INDIRECT_MMIO_WIDTH",
                    rel,
                    f"0x{va:08x} indirect-MMIO (0x300 barrier) extra access width(s) {sorted(set(c_mops) - set(s_mops))}: stock={list(s_mops)} cand={list(c_mops)}",
                )
            )
        if s_ret_stb and not c_has_stb and c_has_st_stack:
            errs.append(
                (
                    "BINARY_STACK_RECORD_BE_WIDEN",
                    rel,
                    f"0x{va:08x} stock writes call-ret stb @(r14,{s_ret_stb}) into passed stack record, candidate has 0 stb (32-bit BE widen)",
                )
            )
        if s_ret_sth and not c_has_sth and c_has_st_stack:
            errs.append(
                (
                    "BINARY_STACK_RECORD_BE_WIDEN",
                    rel,
                    f"0x{va:08x} stock writes call-ret sth @(r14,{s_ret_sth}) into passed stack record, candidate has 0 sth (32-bit BE widen)",
                )
            )

        s_written = set()
        s_read = set()
        for (d, key), ws in sw.items():
            if key[0] == "off":
                for w in ws:
                    for b in range(w):
                        (s_written if d == "st" else s_read).add(key[1] + b)

        # (10) Misaligned absolute load/store in candidate (FR30 hardware silently masks low bits)
        for (d, key), cws in sorted(cw.items()):
            if key[0] == "abs":
                addr = key[1]
                for w in sorted(cws):
                    if w > 1 and (addr % w) != 0:
                        errs.append(
                            (
                                "BINARY_MISALIGNED_ABS_ACCESS",
                                rel,
                                f"0x{va:08x} {d} @0x{addr:08x} width={w} (addr % {w} = {addr % w} != 0)",
                            )
                        )

        for k in sorted(set(sw) & set(cw)):
            d, key = k
            sset, cset = sw[k], cw[k]
            if sset == cset:
                continue

            # (2) Non-ROM absolute addresses, and (9) ROM wider loads
            if key[0] == "abs":
                addr = key[1]
                if not (0x10000000 <= addr < 0x11000000):
                    errs.append(
                        (
                            "BINARY_MMIO_RAM_ABS_WIDTH",
                            rel,
                            f"0x{va:08x} {d} @0x{addr:08x} stock={sorted(sset)} cand={sorted(cset)}",
                        )
                    )
                elif d == "ld" and max(cset) > max(sset):
                    errs.append(
                        (
                            "BINARY_ROM_ABS_WIDER_LD",
                            rel,
                            f"0x{va:08x} ld @0x{addr:08x} stock={sorted(sset)} cand={sorted(cset)} (wider ROM load than stock)",
                        )
                    )
                continue

            offset = key[1]

            # (3) Disjoint WIDER-ST overwriting bytes stock never wrote (non-mul base)
            if d == "st" and max(cset) > max(sset) and not (sset & cset) and not s_mul:
                missing = [offset + b for b in range(max(cset)) if (offset + b) not in s_written]
                if missing:
                    errs.append(
                        (
                            "BINARY_WIDER_ST_OVERWRITE",
                            rel,
                            f"0x{va:08x} st +0x{offset:x} stock={sorted(sset)} cand={sorted(cset)} uncovered={[hex(x) for x in missing]}",
                        )
                    )

            # (4) Disjoint WIDER-LD: either single-byte field widened to 4B (not multi-byte load merge)
            #     or unaligned-safe halfword pair (O & O+2 -> 4B ld) widened on large/aligned offset
            if d == "ld" and max(cset) > max(sset) and not (sset & cset):
                s_bytes_in_span = [offset + b for b in range(max(cset)) if (offset + b) in s_read]
                if max(sset) == 1 and max(cset) == 4 and len(s_bytes_in_span) == 1 and offset >= 0x100:
                    errs.append(
                        (
                            "BINARY_WIDER_LD_MISMATCH",
                            rel,
                            f"0x{va:08x} ld +0x{offset:x} stock={sorted(sset)} cand={sorted(cset)} (single-byte field read as 32-bit)",
                        )
                    )
                elif s_lsl16 and not s_mul and sset == {2} and cset == {4} and (offset + 2) in s_read and (offset + 2) not in {
                    o for (dd, kk) in cw if dd == "ld" and kk[0] == "off" for o in (kk[1],)
                }:
                    errs.append(
                        (
                            "BINARY_WIDER_LD_MISMATCH",
                            rel,
                            f"0x{va:08x} ld +0x{offset:x} stock=2+2(+0x{offset+2:x}) cand=4 (unaligned-safe halfword pair widened to 32-bit ld)",
                        )
                    )

            # (5) Disjoint NARROWER-LD: stock 2-byte lduh -> cand 1-byte ldub on struct field >= 0x10
            if d == "ld" and sset == {2} and cset == {1} and offset >= 0x10:
                errs.append(
                    (
                        "BINARY_NARROWER_FIELD_LD",
                        rel,
                        f"0x{va:08x} ld +0x{offset:x} stock=[2] cand=[1] (big-endian high-byte truncation)",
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
    errs.extend(check_source_split_fields(args.root))
    bin_errs, checked = check_binary(args.root, args.elf, args.stock, args.nm)
    errs.extend(bin_errs)

    for tag, path, detail in errs:
        print(f"  [{tag}] {path}: {detail}")
    print(
        f"check_access_widths_gate: {len(errs)} violation(s) "
        f"(checked {checked} binary functions vs stock)"
    )
    return 1 if errs else 0


if __name__ == "__main__":
    sys.exit(main())
