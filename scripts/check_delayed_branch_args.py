#!/usr/bin/env python3
"""check_delayed_branch_args.py — HARD gate check for FR60 delayed conditional branch bugs (task #6).

Fujitsu FR60 delayed conditional branches (`beq:d`, `bne:d`, `blt:d`, `bge:d`,
`ble:d`, `bgt:d`, `bc:d`, `bnc:d`, `bls:d`, `bhi:d`) execute their delay-slot
instruction on BOTH the taken and fall-through paths, and Ghidra / linear-order
arg sweeps can mishandle both aspects:

  Sub-case A (dropped delay-slot arg):
    The delay slot writes an argument register (`r5`, `r6`, `r7`) that stays
    live into a call on one or both arms, and Ghidra drops that argument on the
    fall-through (or taken) arm.
    Caught live: `register_and_select_menu_items_1038deb2` (lines 47 & 54 dropped
    `, 1` from `beq:d; ldi:8 #0x1,r5`), plus 11 other menu/UI/event functions.

  Sub-case B (swapped if/else arm constants):
    The two arms of a conditional branch call the same callee (or perform the
    same store) with DIFFERENT constants, and C's `if`/`else` condition polarity
    swaps the taken and fall-through constants relative to stock.
    Caught live: `register_menu_items_by_type_103a37ae` (Fn -> ISO 400/800/1600
    rendered yellow instead of white because all 4 `menu_item_register` ID pairs
    were swapped between `if (iVar1 == 0)` and `else`).

Usage:
  python3 scripts/check_delayed_branch_args.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_delayed_branch_args.py --self-test
"""
import argparse
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
ROM_BASE = 0x10000000

sys.path.insert(0, SCRIPT_DIR)
import frdis
from check_char_signedness import disasm_func_cfg, load_funcs
from audit_regunset_subst import mask_comments

COND_BR_D = ("beq:d", "bne:d", "blt:d", "bge:d", "ble:d", "bgt:d", "bc:d", "bnc:d", "bls:d", "bhi:d", "bn:d", "bp:d")
COND_BR_ALL = ("beq", "bne", "blt", "bge", "ble", "bgt", "bc", "bnc", "bls", "bhi", "bn", "bp")
BRANCH_TGT_RE = re.compile(r"0x([0-9a-fA-F]+)")
DST_RE = re.compile(r",(r\d+)$")
IMM_RE = re.compile(r"#(-?0x[0-9a-fA-F]+|-?\d+)(?:\s+<[^>]+>)?,r(\d+)$")
ASSIGN_CONST_RE = re.compile(
    r"([A-Za-z0-9_.*>\[\]()\s+-]+?)\s*=\s*(?:\([^)]+\)\s*)*(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*\s*;"
)

# Known-answer fixture 1: pre-fix register_menu_items_by_type_103a37ae (swapped IDs)
KNOWN_BAD_103A37AE = """/* @k10d register_menu_items_by_type_103a37ae @ 0x103a37ae */
void register_menu_items_by_type_103a37ae(void *param_1) {
  int iVar1, iVar2 = (int)param_1 + 8;
  iVar1 = check_buffer_size_by_type(*(uint32_t *)((int)param_1 + 0x28), 0xd);
  if (iVar1 == 0) {
    iVar1 = menu_item_register(iVar2, 0x2010008);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8), 1);
  } else {
    iVar1 = menu_item_register(iVar2, 0x2010010);
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(iVar1 + *(short *)(*(int *)(iVar1 + 0xc) + 8), 1);
  }
}
"""

KNOWN_GOOD_103A37AE = KNOWN_BAD_103A37AE.replace("0x2010008", "TMP").replace("0x2010010", "0x2010008").replace("TMP", "0x2010010")

# Known-answer fixture 2: pre-fix register_and_select_menu_items_1038deb2 (dropped r5=1)
KNOWN_BAD_1038DEB2 = """/* @k10d register_and_select_menu_items_1038deb2 @ 0x1038deb2 */
void register_and_select_menu_items_1038deb2(int param_1, uint param_2) {
  int iVar1 = 0, iVar2 = 0, iVar3 = 0, iVar4 = 0, iVar5 = 0;
  if ((param_2 & 4) == 0) {
    if ((param_2 & 8) == 0) {
      if ((param_2 & 3) != 0) {
        (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar3 + 0xc) + 8) + iVar3, 1);
      }
    } else if ((param_2 & 3) == 0) {
      (((vtbl_entry*)(*(int *)(iVar2 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar2 + 0xc) + 8) + iVar2, 1);
    } else {
      (((vtbl_entry*)(*(int *)(iVar5 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar5 + 0xc) + 8) + iVar5);
    }
  } else if ((param_2 & 3) == 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar1 + 0xc) + 8) + iVar1, 1);
  } else {
    (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[1].fn)(*(short *)(*(int *)(iVar4 + 0xc) + 8) + iVar4);
  }
}
"""

KNOWN_GOOD_1038DEB2 = (
    KNOWN_BAD_1038DEB2
    .replace("+ iVar5);", "+ iVar5, 1);")
    .replace("+ iVar4);", "+ iVar4, 1);")
)


def parse_imm_write(mn: str):
    if mn.startswith(("ldi:8 ", "ldi:20 ", "ldi:32 ")):
        m = IMM_RE.search(mn)
        if m:
            return (f"r{int(m.group(2))}", int(m.group(1), 0))
    return None


def apply_op(regs: dict, omn: str):
    iw = parse_imm_write(omn)
    if iw:
        regs[iw[0]] = iw[1]
    elif omn.startswith("mov "):
        parts = omn[4:].split(",")
        if len(parts) == 2 and parts[1].startswith("r"):
            if parts[0] in regs:
                regs[parts[1]] = regs[parts[0]]
            else:
                regs.pop(parts[1], None)
    elif omn.startswith("extsb "):
        r = omn.split()[1]
        if r in regs and isinstance(regs[r], int):
            v = regs[r] & 0xff
            regs[r] = v - 0x100 if v >= 0x80 else v
    elif omn.startswith("extsh "):
        r = omn.split()[1]
        if r in regs and isinstance(regs[r], int):
            v = regs[r] & 0xffff
            regs[r] = v - 0x10000 if v >= 0x8000 else v
    elif omn.startswith(("addn ", "add ")):
        parts = omn.split(None, 1)[1].split(",")
        if len(parts) == 2 and parts[1].startswith("r"):
            src, dst = parts[0].strip(), parts[1].strip()
            dv = regs.get(dst)
            sv = regs.get(src) if src.startswith("r") else None
            if isinstance(dv, int) and dv >= 0x10000:
                regs[dst] = ("BASE", dv)
            elif isinstance(sv, int) and sv >= 0x10000:
                regs[dst] = ("BASE", sv)
            elif isinstance(dv, tuple) and dv[0] == "BASE":
                pass
            else:
                regs.pop(dst, None)
    elif not omn.startswith(("st", "cmp", "btst", "nop")):
        m = DST_RE.search(omn)
        if m:
            regs.pop(m.group(1), None)


def trace_arm_first_call_and_store(by_pc: dict, start_pc: int, init_regs: dict, addr2name: dict, max_steps: int = 50):
    """Walk an arm (following unconditional bra) returning (first_call, first_store).
    For indirect vtable calls `call @r12`, also recovers the vtable slot index when
    visible from `addn #off, r12` / `ldi:8 #off, r0; addn r0, r12` right before the load.
    """
    regs = dict(init_regs)
    pc = start_pc
    seen = set()
    first_call = None
    first_store = None
    vtbl_off = None  # byte offset added to vtbl base (slot = off // 8)
    for _ in range(max_steps):
        if pc not in by_pc or pc in seen:
            break
        seen.add(pc)
        mn, sz = by_pc[pc]
        is_delayed = (":d " in mn or mn.endswith(":d"))
        nxt = pc + sz
        if is_delayed and nxt in by_pc:
            dmn, dsz = by_pc[nxt]
            if first_store is None and dmn.startswith(("st ", "sth ", "stb ")):
                parts = dmn.split(None, 1)[1].split(",", 1)
                if len(parts) == 2 and parts[0] in regs and isinstance(regs[parts[0]], int):
                    dst = parts[1]
                    if dst.startswith("@(r13,") and isinstance(regs.get("r13"), int):
                        dst = f"@({regs['r13']:#x},{dst[6:]}"
                    first_store = (dmn.split()[0], dst, regs[parts[0]])
            apply_op(regs, dmn)
            after = nxt + dsz
        else:
            after = nxt

        # Track vtable slot byte-offset addition: `addn #N,rX` or `addn rY,rX` where rY is known const
        if mn.startswith("addn #"):
            m_add = re.match(r"addn #(-?0x[0-9a-fA-F]+|-?\d+),r(\d+)$", mn)
            if m_add:
                v = int(m_add.group(1), 0)
                if v >= 8 and v % 8 == 0:
                    vtbl_off = v
        elif mn.startswith("addn r"):
            parts = mn[5:].split(",")
            if len(parts) == 2 and parts[0] in regs and isinstance(regs[parts[0]], int):
                v = regs[parts[0]]
                if v >= 8 and v % 8 == 0:
                    vtbl_off = v

        if mn.startswith("call"):
            callee = None
            slot = None
            m = BRANCH_TGT_RE.search(mn)
            if m:
                t = int(m.group(1), 16)
                callee = addr2name.get(t, f"0x{t:08x}")
            elif "@r12" in mn:
                if isinstance(regs.get("r12"), int):
                    callee = addr2name.get(regs["r12"], f"0x{regs['r12']:08x}")
                else:
                    callee = "@vtbl"
                    slot = (vtbl_off // 8) if vtbl_off is not None else None
            first_call = (pc, callee, slot, dict(regs))
            break
        elif first_store is None and mn.startswith(("st ", "sth ", "stb ")):
            parts = mn.split(None, 1)[1].split(",", 1)
            if len(parts) == 2 and parts[0] in regs and isinstance(regs[parts[0]], int):
                dst = parts[1]
                if dst.startswith("@(r13,") and isinstance(regs.get("r13"), int):
                    dst = f"@({regs['r13']:#x},{dst[6:]}"
                first_store = (mn.split()[0], dst, regs[parts[0]])
        elif mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(mn)
            if not m:
                break
            pc = int(m.group(1), 16)
            continue
        elif mn.startswith(("ret", "jmp")) or (mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor"))):
            break

        apply_op(regs, mn)
        pc = after
    return first_call, first_store


def callee_uses_or_forwards_reg(callee_addr: int, reg: str, end_limit: int, func_addrs: set, rom: bytes) -> bool:
    """Return True if stock callee reads `reg` before writing it, OR forwards `reg`
    untouched to a call/jmp (tail-call or thin vtable forwarding wrapper)."""
    insns = disasm_func_cfg(callee_addr, min(end_limit, callee_addr + 0x2000), func_addrs, rom)
    if not insns:
        return False
    # Check straight-line from entry (up to first write to `reg` or first call/jmp/ret)
    by_pc = {pc: (mn, sz) for pc, mn, sz in insns}
    # Use small worklist over CFG tracking paths where `reg` has not yet been overwritten
    seen = set()
    stack = [callee_addr]
    while stack:
        pc = stack.pop()
        if pc in seen or pc not in by_pc:
            continue
        seen.add(pc)
        mn, sz = by_pc[pc]
        is_delayed = (":d " in mn or mn.endswith(":d"))
        nxt = pc + sz
        seq = []
        if is_delayed and nxt in by_pc:
            dmn, dsz = by_pc[nxt]
            seq = [(nxt, dmn), (pc, mn)]
            after = nxt + dsz
        else:
            seq = [(pc, mn)]
            after = nxt

        killed = False
        for _, omn in seq:
            if omn.startswith(("call", "jmp")):
                # Only treat an indirect vtable call/tail-jump (NOT a direct ldi:32
                # call to a known helper like heap_free) inside a thin wrapper as
                # forwarding untouched argument registers.
                is_indirect = ("@r" in omn) and not any(
                    pmn.startswith("ldi:32 ") and pmn.endswith(",r12")
                    for _, pmn, _ in insns
                )
                if len(insns) <= 16 and is_indirect:
                    return True
                killed = True
                break
            if omn.startswith(("ret", "reti")):
                killed = True
                break
            # Does omn read `reg`?
            # Pure overwrite without reading `reg`: ldi:*, ld @(..),reg (where reg not in addr), mov rX,reg (rX!=reg)
            m_dst = DST_RE.search(omn)
            if omn.startswith(("ldi:8 ", "ldi:20 ", "ldi:32 ")) and m_dst and m_dst.group(1) == reg:
                killed = True
                break
            if omn.startswith(("ld ", "ldub ", "lduh ")) and m_dst and m_dst.group(1) == reg:
                lhs = omn.rsplit(",", 1)[0]
                if re.search(rf"\b{reg}\b", lhs):
                    return True
                killed = True
                break
            if omn.startswith("mov ") and m_dst and m_dst.group(1) == reg:
                src = omn[4:].split(",")[0]
                if src == reg:
                    return True
                killed = True
                break
            if omn.startswith("stm0 "):
                # stm0 pushes r0..r7; doesn't mean it reads param unless later used, ignore
                continue
            if re.search(rf"\b{reg}\b", omn):
                return True

        if killed:
            continue
        if mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                stack.append(int(m.group(1), 16))
        elif mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                stack.append(int(m.group(1), 16))
            stack.append(after)
        else:
            stack.append(after)
    return False


def split_args(argstr: str):
    s = argstr.strip()
    if not s:
        return []
    out, depth, cur = [], 0, []
    for ch in s:
        if ch in "([":
            depth += 1
            cur.append(ch)
        elif ch in ")]":
            depth -= 1
            cur.append(ch)
        elif ch == "," and depth == 0:
            out.append("".join(cur).strip())
            cur = []
        else:
            cur.append(ch)
    out.append("".join(cur).strip())
    return out


def find_vtbl_calls(clean_src: str):
    res = []
    for m in re.finditer(r"\[(\d+)\]\.fn\)\s*\(", clean_src):
        slot = int(m.group(1))
        i = m.end()
        depth = 1
        while i < len(clean_src) and depth > 0:
            if clean_src[i] == "(":
                depth += 1
            elif clean_src[i] == ")":
                depth -= 1
            i += 1
        res.append((m.start(), slot, split_args(clean_src[m.end():i - 1])))
    return res


def find_named_calls(clean_src: str, callee: str):
    res = []
    for m in re.finditer(rf"\b{re.escape(callee)}\s*\(", clean_src):
        i = m.end()
        depth = 1
        while i < len(clean_src) and depth > 0:
            if clean_src[i] == "(":
                depth += 1
            elif clean_src[i] == ")":
                depth -= 1
            i += 1
        res.append((m.start(), split_args(clean_src[m.end():i - 1])))
    return res


def parse_c_int(expr: str):
    s = expr.strip()
    for _ in range(4):
        s = re.sub(r"^\(\s*(?:int|uint|uint32_t|int32_t|short|ushort|byte|uint8_t|uint16_t|char|void\s*\*)\s*\)\s*", "", s)
        if s.startswith("(") and s.endswith(")"):
            d, ok = 0, True
            for j, ch in enumerate(s):
                if ch == "(":
                    d += 1
                elif ch == ")":
                    d -= 1
                if d == 0 and j < len(s) - 1:
                    ok = False
                    break
            if ok:
                s = s[1:-1].strip()
    m = re.fullmatch(r"(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*", s)
    return int(m.group(1), 0) if m else None


def parse_c_int_or_base(expr: str):
    v = parse_c_int(expr)
    if v is not None:
        return v
    m = re.search(r"\b(0x[0-9a-fA-F]{5,})[uUlL]*\b", expr)
    if m and "+" in expr:
        val = int(m.group(1), 16)
        if val >= 0x10000:
            return ("BASE", val)
    return None


def find_balanced_if_else(clean_src: str, orig_src: str = None):
    src = clean_src
    orig = orig_src if orig_src is not None else clean_src
    n = len(src)
    i = 0
    while True:
        m = re.search(r"\bif\s*\(", src[i:])
        if not m:
            break
        start = i + m.start()
        p = i + m.end()
        d = 1
        while p < n and d > 0:
            if src[p] == "(":
                d += 1
            elif src[p] == ")":
                d -= 1
            p += 1
        cond = orig[i + m.end():p - 1]
        q = p
        while q < n and src[q].isspace():
            q += 1
        if q < n and src[q] == "{":
            b0 = q + 1
            q += 1
            d = 1
            while q < n and d > 0:
                if src[q] == "{":
                    d += 1
                elif src[q] == "}":
                    d -= 1
                q += 1
            then_b = src[b0:q - 1]
            r = q
            while r < n and src[r].isspace():
                r += 1
            if src[r:r + 4] == "else" and (r + 4 >= n or (not src[r + 4].isalnum() and src[r + 4] != "_")):
                r += 4
                while r < n and src[r].isspace():
                    r += 1
                if r < n and src[r] == "{":
                    e0 = r + 1
                    r += 1
                    d = 1
                    while r < n and d > 0:
                        if src[r] == "{":
                            d += 1
                        elif src[r] == "}":
                            d -= 1
                        r += 1
                    yield (cond, then_b, src[e0:r - 1])
        i = start + 2


def check_one_function(src: str, addr: int, end_limit: int, func_addrs: set,
                       addr2name: dict, name2range: dict, rom: bytes,
                       callee_reg_cache: dict):
    """Return list of error strings for one C function."""
    insns = disasm_func_cfg(addr, end_limit, func_addrs, rom)
    if not insns:
        return []
    by_pc = {pc: (mn, sz) for pc, mn, sz in insns}
    clean = mask_comments(src)
    errors = []
    seen_err = set()
    vcalls = None
    if_elses = None

    for idx, (pc, mn, sz) in enumerate(insns):
        is_cond = mn.startswith(COND_BR_ALL) and not mn.startswith(("bra", "btst", "band", "bor", "beor"))
        if not is_cond:
            continue
        m = BRANCH_TGT_RE.search(mn)
        if not m:
            continue
        tgt = int(m.group(1), 16)
        is_cond_d = mn.startswith(COND_BR_D)
        init_regs = {}
        delay_arg = None
        if is_cond_d and (pc + sz) in by_pc:
            dmn, dsz = by_pc[pc + sz]
            fall = pc + sz + dsz
            iw = parse_imm_write(dmn)
            if iw and iw[0] in ("r4", "r5", "r6", "r7"):
                init_regs[iw[0]] = iw[1]
                delay_arg = (iw[0], iw[1], dmn)
            elif dmn.startswith("mov "):
                parts = dmn[4:].split(",")
                if len(parts) == 2 and parts[1] in ("r5", "r6", "r7"):
                    delay_arg = (parts[1], f"MOV({parts[0]})", dmn)
                    init_regs[parts[1]] = f"MOV({parts[0]})"
            else:
                apply_op(init_regs, dmn)
        else:
            fall = pc + sz

        cf, sf = trace_arm_first_call_and_store(by_pc, fall, init_regs, addr2name)
        ct, st = trace_arm_first_call_and_store(by_pc, tgt, init_regs, addr2name)

        # --- Sub-case A: delayed bCC:d writes r5..r7 live at arm call ---
        if delay_arg and delay_arg[0] in ("r5", "r6", "r7"):
            reg, val, dmn = delay_arg
            need_argc = int(reg[1:]) - 3  # r5->2, r6->3, r7->4
            for arm_name, c_arm in (("fallthrough", cf), ("taken", ct)):
                if not c_arm or c_arm[3].get(reg) != val:
                    continue
                call_pc, callee, slot, _ = c_arm
                if callee == "@vtbl":
                    if vcalls is None:
                        vcalls = find_vtbl_calls(clean)
                    if slot is not None:
                        short = [a for _, s, a in vcalls if s == slot and len(a) < need_argc]
                    else:
                        short = [a for _, _, a in vcalls if len(a) < need_argc]
                    if short:
                        key = ("A", pc, callee, slot, reg)
                        if key not in seen_err:
                            seen_err.add(key)
                            errors.append(
                                f"[Sub-A] 0x{pc:08x} `{mn}; {dmn}` passes {reg}={val} to "
                                f"{arm_name} vtable slot {slot} call @ 0x{call_pc:08x} "
                                f"(needs >= {need_argc} args, C has {len(short)} call(s) with fewer)"
                            )
                elif callee and not callee.startswith("0x") and callee in name2range:
                    ck = (callee, reg)
                    if ck not in callee_reg_cache:
                        c_addr, c_end = name2range[callee]
                        callee_reg_cache[ck] = callee_uses_or_forwards_reg(c_addr, reg, c_end, func_addrs, rom)
                    if callee_reg_cache[ck]:
                        ncalls = find_named_calls(clean, callee)
                        short = [a for _, a in ncalls if len(a) < need_argc]
                        if short:
                            key = ("A", pc, callee, None, reg)
                            if key not in seen_err:
                                seen_err.add(key)
                                errors.append(
                                    f"[Sub-A] 0x{pc:08x} `{mn}; {dmn}` passes {reg}={val} to "
                                    f"{arm_name} `{callee}` @ 0x{call_pc:08x} "
                                    f"(callee uses/forwards {reg}, C passes {len(short[0])} arg(s))"
                                )

        # --- Sub-case B: two arms load different constants for the same call or store ---
        br_op = mn.split(":")[0].split()[0]
        if br_op not in ("beq", "bne"):
            continue
        cmp_mn = ""
        cmp_const = None
        for back in range(1, min(4, idx + 1)):
            pmn = insns[idx - back][1]
            if pmn.startswith(("cmp ", "cmp2 ", "and ")):
                cmp_mn = pmn
                mc = re.match(r"cmp2?\s+#(-?0x[0-9a-fA-F]+|-?\d+),", pmn)
                if mc:
                    cmp_const = int(mc.group(1), 0)
                elif pmn.startswith("cmp r"):
                    r_lhs = pmn[4:].split(",")[0]
                    for b2 in range(back + 1, min(back + 4, idx + 1)):
                        iw = parse_imm_write(insns[idx - b2][1])
                        if iw and iw[0] == r_lhs:
                            cmp_const = iw[1]
                            break
                elif pmn.startswith("and "):
                    cmp_const = 0
                break
        if cmp_const is None:
            continue
        taken_is_eq = (br_op == "beq")

        # Sub-B1: same callee with different constant (or base+idx) arg
        if cf and ct and cf[1] and cf[1] == ct[1]:
            callee = cf[1]
            for r in ("r4", "r5", "r6", "r7"):
                vf, vt = cf[3].get(r), ct[3].get(r)
                valid_int = isinstance(vf, int) and isinstance(vt, int) and vf != vt
                valid_base = (isinstance(vf, tuple) and vf[0] == "BASE"
                              and isinstance(vt, tuple) and vt[0] == "BASE" and vf != vt)
                if not (valid_int or valid_base):
                    continue
                arg_idx = int(r[1:]) - 4
                if if_elses is None:
                    if_elses = list(find_balanced_if_else(clean, src))
                for cond, tb, eb in if_elses:
                    if callee == "@vtbl":
                        tc = [v for v in (parse_c_int_or_base(a[arg_idx]) for _, _, a in find_vtbl_calls(tb) if len(a) > arg_idx) if v is not None]
                        ec = [v for v in (parse_c_int_or_base(a[arg_idx]) for _, _, a in find_vtbl_calls(eb) if len(a) > arg_idx) if v is not None]
                    else:
                        tc = [v for v in (parse_c_int_or_base(a[arg_idx]) for _, a in find_named_calls(tb, callee) if len(a) > arg_idx) if v is not None]
                        ec = [v for v in (parse_c_int_or_base(a[arg_idx]) for _, a in find_named_calls(eb, callee) if len(a) > arg_idx) if v is not None]
                    if not ((vf in tc and vt in ec and vt not in tc and vf not in ec) or
                            (vt in tc and vf in ec and vf not in tc and vt not in ec)):
                        continue
                    c_s = cond.strip()
                    if "&&" in c_s or "||" in c_s:
                        continue
                    c_is_eq = None
                    if cmp_const == 0:
                        if re.search(r"==\s*(?:0|'\\0'|0x0|false|NULL|\([^)]*\)\s*0)\s*\)?$", c_s):
                            c_is_eq = True
                        elif re.search(r"!=\s*(?:0|'\\0'|0x0|false|NULL|\([^)]*\)\s*0)\s*\)?$", c_s):
                            c_is_eq = False
                        elif c_s.startswith("!"):
                            c_is_eq = True
                    else:
                        meq = re.search(r"(==|!=)\s*(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*\s*\)?$", c_s)
                        if meq and int(meq.group(2), 0) == cmp_const:
                            c_is_eq = (meq.group(1) == "==")
                    if c_is_eq is None:
                        continue
                    exp_then = vt if (c_is_eq == taken_is_eq) else vf
                    got_then = vt if (vt in tc) else vf
                    if got_then != exp_then:
                        key = ("B_CALL", pc, callee, r)
                        if key not in seen_err:
                            seen_err.add(key)
                            got_s = f"0x{got_then[1]:x}+idx" if isinstance(got_then, tuple) else f"0x{got_then:x}"
                            exp_s = f"0x{exp_then[1]:x}+idx" if isinstance(exp_then, tuple) else f"0x{exp_then:x}"
                            errors.append(
                                f"[Sub-B] 0x{pc:08x} `{cmp_mn}; {mn}` -> `{callee}` {r}: "
                                f"C `if ({c_s})` passes {got_s} in then-arm, "
                                f"but stock passes {exp_s} (arms swapped!)"
                            )

        # Sub-B2: same store with different constant value (delayed conditional branch)
        if is_cond_d and sf and st and sf[0] == st[0] and sf[1] == st[1] and sf[2] != st[2]:
            vf, vt = sf[2], st[2]
            if if_elses is None:
                if_elses = list(find_balanced_if_else(clean, src))
            for cond, tb, eb in if_elses:
                if "{" in tb or "{" in eb:
                    continue
                c_s = cond.strip()
                if "&&" in c_s or "||" in c_s:
                    continue
                ta = [(ma.group(1).strip(), int(ma.group(2), 0)) for ma in ASSIGN_CONST_RE.finditer(tb)]
                ea = [(ma.group(1).strip(), int(ma.group(2), 0)) for ma in ASSIGN_CONST_RE.finditer(eb)]
                matched = [(tl, tv, ev) for tl, tv in ta for el, ev in ea
                           if tl == el and ((tv == vf and ev == vt) or (tv == vt and ev == vf))]
                # Require stock store target offset (e.g. `0x28` or `0x1576` from @(r13,r8)) to match C's LHS!
                st_off_m = re.search(r"0x([0-9a-fA-F]+)", str(sf[1]))
                if st_off_m:
                    off_val = int(st_off_m.group(1), 16)
                    if off_val >= 4:
                        off_hex = f"0x{off_val:x}"
                        off_dec = str(off_val)
                        matched = [m for m in matched if (off_hex in m[0].lower() or f"+ {off_dec})" in m[0] or f"field_{off_hex}" in m[0].lower())]
                if not matched:
                    continue
                c_is_eq = None
                if cmp_const == 0:
                    if re.search(r"==\s*(?:0|'\\0'|0x0|false|NULL|\([^)]*\)\s*0)\s*\)?$", c_s):
                        c_is_eq = True
                    elif re.search(r"!=\s*(?:0|'\\0'|0x0|false|NULL|\([^)]*\)\s*0)\s*\)?$", c_s):
                        c_is_eq = False
                    elif c_s.startswith("!"):
                        c_is_eq = True
                else:
                    meq = re.search(r"(==|!=)\s*(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*\s*\)?$", c_s)
                    if meq and int(meq.group(2), 0) == cmp_const:
                        c_is_eq = (meq.group(1) == "==")
                if c_is_eq is None:
                    continue
                exp_then = vt if (c_is_eq == taken_is_eq) else vf
                for lhs, tv, ev in matched:
                    if tv != exp_then:
                        key = ("B_STORE", pc, lhs)
                        if key not in seen_err:
                            seen_err.add(key)
                            errors.append(
                                f"[Sub-B] 0x{pc:08x} `{cmp_mn}; {mn}` store `{lhs}`: "
                                f"C `if ({c_s})` writes 0x{tv:x} in then-arm, "
                                f"but stock writes 0x{exp_then:x} (arms swapped!)"
                            )

    return errors


KNOWN_BAD_103875AE = r"""
void dispatch_virtual_slot_two_103875ae(cls_10559448 *menu_obj, int item_idx) {
    if (((uint8_t *)&menu_obj->field_0x58)[item_idx] == '\0') {
        obj_ptr = menu_item_register((int)menu_obj, 0x30c0014 + (uint32_t)item_idx);
    } else {
        obj_ptr = menu_item_register((int)menu_obj, 0x30c0041 + (uint32_t)item_idx);
    }
}
"""
KNOWN_GOOD_103875AE = r"""
void dispatch_virtual_slot_two_103875ae(cls_10559448 *menu_obj, int item_idx) {
    if (((uint8_t *)&menu_obj->field_0x58)[item_idx] == '\0') {
        obj_ptr = menu_item_register((int)menu_obj, 0x30c0041 + (uint32_t)item_idx);
    } else {
        obj_ptr = menu_item_register((int)menu_obj, 0x30c0014 + (uint32_t)item_idx);
    }
}
"""


def run_self_test(rom: bytes) -> int:
    frdis.FW = rom
    frdis.BASE = ROM_BASE
    addr2name = {0x10491efc: "menu_item_register"}
    func_addrs = {0x103a37ae, 0x103a39d0, 0x1038deb2, 0x1038e040, 0x103875ae, 0x1038760e}
    tests = [
        ("register_menu_items_by_type_103a37ae BAD", KNOWN_BAD_103A37AE, 0x103a37ae, 0x103a39d0, True),
        ("register_menu_items_by_type_103a37ae GOOD", KNOWN_GOOD_103A37AE, 0x103a37ae, 0x103a39d0, False),
        ("register_and_select_menu_items_1038deb2 BAD", KNOWN_BAD_1038DEB2, 0x1038deb2, 0x1038e040, True),
        ("register_and_select_menu_items_1038deb2 GOOD", KNOWN_GOOD_1038DEB2, 0x1038deb2, 0x1038e040, False),
        ("dispatch_virtual_slot_two_103875ae BAD", KNOWN_BAD_103875AE, 0x103875ae, 0x1038760e, True),
        ("dispatch_virtual_slot_two_103875ae GOOD", KNOWN_GOOD_103875AE, 0x103875ae, 0x1038760e, False),
    ]
    ok = True
    for label, src, addr, end, expect_fail in tests:
        errs = check_one_function(src, addr, end, func_addrs, addr2name, {}, rom, {})
        got_fail = bool(errs)
        if got_fail != expect_fail:
            print(f"SELF-TEST FAIL [{label}]: expect_fail={expect_fail} got={errs}")
            ok = False
        else:
            print(f"SELF-TEST PASS [{label}]: fail={got_fail} ({len(errs)} hit(s))")
    return 0 if ok else 1


def main() -> int:
    ap = argparse.ArgumentParser(description="Check delayed conditional branch arg drops and arm swaps")
    ap.add_argument("--stock", default=DEFAULT_STOCK, help="Path to stock FWDC162B.BIN")
    ap.add_argument("--self-test", action="store_true", help="Run known-answer self-tests")
    args = ap.parse_args()

    with open(args.stock, "rb") as f:
        rom = f.read()
    frdis.FW = rom
    frdis.BASE = ROM_BASE

    if args.self_test:
        return run_self_test(rom)

    src_dir = os.path.join(REPO_ROOT, "cpu", "src")
    funcs = load_funcs(src_dir, len(rom))
    func_addrs = {f[0] for f in funcs}
    addr2name = {f[0]: f[1] for f in funcs}
    name2range = {}
    for i, (addr, name, _, _) in enumerate(funcs):
        end_addr = funcs[i + 1][0] if i + 1 < len(funcs) else ROM_BASE + len(rom)
        name2range[name] = (addr, min(end_addr, addr + 0x8000))

    callee_reg_cache = {}
    failures = []
    for i, (addr, name, path, txt) in enumerate(funcs):
        end_addr = min(funcs[i + 1][0] if i + 1 < len(funcs) else ROM_BASE + len(rom), addr + 0x8000)
        errs = check_one_function(txt, addr, end_addr, func_addrs, addr2name, name2range, rom, callee_reg_cache)
        for e in errs:
            rel = os.path.relpath(path, REPO_ROOT)
            failures.append((rel, name, addr, e))

    if failures:
        print(f"FAIL: {len(failures)} delayed-branch mismatch(es) across {len(funcs)} ROM funcs:")
        for rel, name, addr, e in failures:
            print(f"  {rel} ({name} @ 0x{addr:08x}): {e}")
        return 1

    print(f"PASS: 0 delayed-branch arg/arm mismatches across {len(funcs)} ROM funcs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
