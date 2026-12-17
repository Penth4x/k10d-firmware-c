#!/usr/bin/env python3
"""check_vtable_call_arity.py — HARD gate check for dropped args on direct vtable calls.

Ghidra frequently drops argument registers (`r5`, `r6`, `r7`) on direct Softune
C++ vtable calls `(((vtbl_entry*)...)[slot].fn)(this, ...)` whenever an arg
register is set across a loop backedge, before a branch, or shared with a
pointer dereference / stack spill.

Caught live by runtime scenario b1_raw_multishot_play (RAW+ badge rendered as
JPEG because `poll_virtual_method_until_nonzero` @ 0x10477018 dropped `, uVar2`
on vtable slot 3, causing `test_two_bit_flags(this, 0)` instead of `uVar2=1`).
Also catches 12 additional dropped-arg vtable bugs across file I/O (`write_card_data_in_chunks`,
`build_and_send_16_byte_command`, `load_file_into_heap_buffer`), EXIF MakerNote/DNG
dispatch (`dispatch_virtual_method_chain_10499e5e`, `dispatch_virtual_call_on_param1_1051ad02`,
`dispatch_virtual_event_handler`), capture/AE notification (`execute_capture_sequence`,
`accumulate_and_flush_sensor_offsets`, `build_status_bitmask_and_notify`), sensor init
(`initialize_sensor_object_from_config`), and UI/factory dispatch.

Usage:
  python3 scripts/check_vtable_call_arity.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_vtable_call_arity.py --self-test
"""
import argparse
import os
import re
import sys
from collections import deque

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
ROM_BASE = 0x10000000

sys.path.insert(0, SCRIPT_DIR)
import frdis
from check_char_signedness import disasm_func_cfg, load_funcs
from check_delayed_branch_args import find_vtbl_calls, parse_imm_write
from audit_regunset_subst import mask_comments

BRANCH_TGT_RE = re.compile(r"0x([0-9a-fA-F]+)")
DST_RE = re.compile(r",(r\d+)$")
NON_WRITE_PREFIXES = (
    "bra", "b", "ret", "jmp", "stm", "ldm", "nop", "enter", "leave",
    "cmp", "btst", "st ", "sth ", "stb ", "mul", "div", "andccr", "orccr", "dmov"
)

KNOWN_BAD_POLL_VMETHOD = """/* @k10d poll_virtual_method_until_nonzero @ 0x10477018 */
int poll_virtual_method_until_nonzero(int *param_1) {
  int iVar1; uint uVar2 = param_1[2];
  while (1) {
    if (0xf < uVar2) return -1;
    iVar1 = (((vtbl_entry*)(*param_1))[3].fn)((int)((vtbl_entry*)(*param_1))[3].adj + (int)param_1);
    if (iVar1 != 0) break;
    uVar2 = param_1[2] + 1; param_1[2] = uVar2;
  }
  return param_1[2]++;
}
"""

KNOWN_GOOD_POLL_VMETHOD = KNOWN_BAD_POLL_VMETHOD.replace(
    "+ (int)param_1);", "+ (int)param_1, uVar2);"
)

KNOWN_BAD_DISPATCH_RESULT = """/* @k10d dispatch_virtual_method_on_result @ 0x1052be1e */
void dispatch_virtual_method_on_result(int *piVar2, int uVar1, int uStack_c) {
  (((vtbl_entry*)(*piVar2))[3].fn)((int)((vtbl_entry*)(*piVar2))[3].adj + (int)piVar2, uVar1, uStack_c);
  (((vtbl_entry*)(*piVar2))[2].fn)((int)((vtbl_entry*)(*piVar2))[2].adj + (int)piVar2);
}
"""

KNOWN_GOOD_DISPATCH_RESULT = KNOWN_BAD_DISPATCH_RESULT.replace(
    "[2].adj + (int)piVar2);", "[2].adj + (int)piVar2, uVar1, uStack_c);"
)

KNOWN_BAD_BARE_OFFSET_THIS = """/* @k10d invoke_virtual_slot_on_two_objects_103658cc @ 0x103658cc */
void invoke_virtual_slot_on_two_objects_103658cc(void *obj) {
  vtbl_entry *vt1 = (vtbl_entry *)obj;
  vt1[12].fn(0x18 + (int)vt1[12].adj);
}
"""

KNOWN_GOOD_BARE_OFFSET_THIS = KNOWN_BAD_BARE_OFFSET_THIS.replace(
    "0x18 + (int)vt1[12].adj", "(int)obj + 0x18 + (int)vt1[12].adj"
)

KNOWN_BAD_INVOKE_0x60003 = """/* @k10d invoke_virtual_method_0x60003 @ 0x10478080 */
uint32_t invoke_virtual_method_0x60003(int param_1) {
  int iVar2 = **(int **)(param_1 + 0x88);
  return (((vtbl_entry*)(iVar2))[2].fn)
      ((int)*(int **)(param_1 + 0x88) + (int)((vtbl_entry*)(iVar2))[2].adj, 0x60003);
}
"""

KNOWN_GOOD_INVOKE_0x60003 = KNOWN_BAD_INVOKE_0x60003.replace(
    ", 0x60003);", ", 0x60003, (uint32_t *)(param_1 + 0x74));"
)

KNOWN_BAD_DISPATCH_EVENT_BY_TYPE = """/* @k10d dispatch_event_by_type_104bcec8 @ 0x104bcec8 */
uint32_t dispatch_event_by_type_104bcec8(int param_1, int param_2, int *param_3) {
  int *obj = *(int **)(param_1 + 4);
  if (*param_3 == 3) {
    (((vtbl_entry*)(*obj))[2].fn)((int)obj + (int)((vtbl_entry*)(*obj))[2].adj, param_2);
    return 0;
  }
  invoke_listener_slot_two((int *)(param_1 + 4), param_2, (uint32_t)param_3);
  return 0;
}
"""

KNOWN_GOOD_DISPATCH_EVENT_BY_TYPE = KNOWN_BAD_DISPATCH_EVENT_BY_TYPE.replace(
    ", param_2);", ", param_2, param_3);"
)

KNOWN_BAD_SLOT6_PASSTHROUGH = """/* @k10d call_virtual_slot_6_and_helper @ 0x1047e86c */
uint32_t call_virtual_slot_6_and_helper(int *param_1, uint32_t param_2, uint32_t param_3) {
  int iVar2 = *(int *)(param_1[1] + 4);
  uint32_t uVar1 = (((vtbl_entry*)(iVar2))[6].fn)(param_1[1] + (int)((vtbl_entry*)(iVar2))[6].adj, param_2, param_3);
  invoke_virtual_slot_two_1047eeb0(param_1, param_3);
  return uVar1;
}
"""

KNOWN_GOOD_SLOT6_PASSTHROUGH = KNOWN_BAD_SLOT6_PASSTHROUGH.replace(
    "uint32_t param_3)", "uint32_t param_3, uint32_t param_4)"
).replace(
    ", param_2, param_3);", ", param_2, param_3, param_4);"
)

KNOWN_BAD_FORMAT_FOUR_ITEMS = """/* @k10d format_and_dispatch_four_items @ 0x10507ff6 */
void format_and_dispatch_four_items(int param_1, void *param_2, void *param_3) {
  int *piVar8 = *(int **)(param_1 + 0x300);
  int iVar3 = *piVar8;
  uint32_t uStack_c = 0;
  iVar3 = (((vtbl_entry*)(iVar3))[5].fn)((int)piVar8 + (int)((vtbl_entry*)(iVar3))[5].adj, param_2, 0);
  if (iVar3 != 0) {
    iVar3 = *piVar8;
    (((vtbl_entry*)(iVar3))[8].fn)((int)piVar8 + (int)((vtbl_entry*)(iVar3))[8].adj, uStack_c, param_3);
  }
  iVar3 = *piVar8;
  (((vtbl_entry*)(iVar3))[6].fn)((int)piVar8 + (int)((vtbl_entry*)(iVar3))[6].adj, uStack_c);
}
"""

KNOWN_GOOD_FORMAT_FOUR_ITEMS = KNOWN_BAD_FORMAT_FOUR_ITEMS.replace(
    "param_2, 0);", "param_2, 0, &uStack_c);"
).replace(
    "uStack_c, param_3);", "uStack_c, param_3, 16);"
)

FN_ANY_CALL_RE = re.compile(r"\.fn\)?\s*\(")
CALL_IMM_RE = re.compile(r"^call(?::d)?\s+0x([0-9a-fA-F]+)$")
CALL_REG_RE = re.compile(r"^call(?::d)?\s+@(r\d+)$")
LDI32_R12_RE = re.compile(r"^ldi:32\s+0x([0-9a-fA-F]+),r12$")
CALLEE_SAVED_REGS = frozenset({"r8", "r9", "r10", "r11"})


def analyze_vtbl_calls_stock(start: int, end_limit: int, func_addrs: set, rom: bytes, in_regs=()):
    """Run forward CFG MUST-dataflow returning list of (call_pc, slot, need_argc, set_regs)
    for every indirect vtable call `call @rN` (where rN was not loaded by ldi:32).
    """
    insns = disasm_func_cfg(start, end_limit, func_addrs, rom)
    if not insns:
        return []
    if not any(CALL_REG_RE.match(mn) for _, mn, _ in insns):
        return []
    by_pc = {pc: (mn, sz) for pc, mn, sz in insns}

    succs, step_ops, explicit_targets, delay_owner = {}, {}, set(), {}
    for pc, mn, sz in insns:
        if mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                explicit_targets.add(int(m.group(1), 16))
    for pc, mn, sz in insns:
        is_delayed = (":d " in mn or mn.endswith(":d"))
        nxt = pc + sz
        if is_delayed and nxt in by_pc:
            dmn, dsz = by_pc[nxt]
            delay_owner[nxt] = mn
            after = nxt + dsz
            step_ops[pc] = [(nxt, dmn), (pc, mn)]
        else:
            after = nxt
            step_ops[pc] = [(pc, mn)]
        s = []
        if mn.startswith(("ret", "reti", "jmp")):
            pass
        elif mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(mn)
            if m and int(m.group(1), 16) in by_pc:
                s.append(int(m.group(1), 16))
        elif mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m and int(m.group(1), 16) in by_pc:
                s.append(int(m.group(1), 16))
            if after in by_pc:
                s.append(after)
        else:
            if after in by_pc:
                s.append(after)
        succs[pc] = s

    def step_transfer(st, ops):
        # set_regs: frozenset of r5/r6/r7 explicitly set since entry/last call
        # flag_regs: frozenset of r5/r6/r7 that were ONLY loaded as a byte flag for cmp #0,rX; bne
        # direct_regs: frozenset of registers currently holding a direct ldi:32 function address
        # reg_slots: tuple of (reg, slot) tracking vtable entry pointers (preserved across calls in r8..r11)
        set_regs, flag_regs, direct_regs, consts, reg_slots, last_slot = st
        set_regs = set(set_regs)
        flag_regs = set(flag_regs)
        direct_regs = set(direct_regs)
        consts = dict(consts)
        reg_slots = dict(reg_slots)
        for opc, omn in ops:
            if omn.startswith("call"):
                set_regs.clear()
                flag_regs.clear()
                direct_regs = {r for r in direct_regs if r in CALLEE_SAVED_REGS}
                consts = {k: v for k, v in consts.items() if k in CALLEE_SAVED_REGS}
                reg_slots = {k: v for k, v in reg_slots.items() if k in CALLEE_SAVED_REGS}
                last_slot = None
                continue
            iw = parse_imm_write(omn)
            if iw:
                r, v = iw
                consts[r] = v
                reg_slots.pop(r, None)
                if omn.startswith("ldi:32 "):
                    direct_regs.add(r)
                else:
                    direct_regs.discard(r)
                if r in ("r5", "r6", "r7"):
                    set_regs.add(r)
                    flag_regs.discard(r)
                continue
            if omn.startswith("addn #"):
                m = re.match(r"addn #(-?0x[0-9a-fA-F]+|-?\d+),r(\d+)$", omn)
                if m:
                    v, rd = int(m.group(1), 0), f"r{m.group(2)}"
                    if v >= 8 and v % 8 == 0 and rd in ("r12", "r0", "r1", "r2", "r3", "r4", "r8", "r9", "r10", "r11"):
                        reg_slots[rd] = v // 8
                        last_slot = v // 8
                    else:
                        reg_slots.pop(rd, None)
                    if rd in ("r5", "r6", "r7"):
                        set_regs.add(rd)
                        flag_regs.discard(rd)
                    direct_regs.discard(rd)
                    consts.pop(rd, None)
                continue
            if omn.startswith("addn r"):
                parts = omn[5:].split(",")
                if len(parts) == 2:
                    rs, rd = parts
                    if rs in consts and consts[rs] >= 8 and consts[rs] % 8 == 0 and rd in ("r12", "r0", "r1", "r2", "r3", "r4", "r8", "r9", "r10", "r11"):
                        reg_slots[rd] = consts[rs] // 8
                        last_slot = consts[rs] // 8
                    else:
                        reg_slots.pop(rd, None)
                    if rd in ("r5", "r6", "r7"):
                        set_regs.add(rd)
                        flag_regs.discard(rd)
                    if rs in ("r5", "r6", "r7") and rd != rs:
                        set_regs.discard(rs)
                    direct_regs.discard(rd)
                    consts.pop(rd, None)
                continue
            if omn.startswith("cmp #0,"):
                r = omn[7:].strip()
                if r in ("r5", "r6", "r7"):
                    flag_regs.add(r)
                continue
            if omn.startswith(("st ", "sth ", "stb ")):
                parts = omn.split(None, 1)[1].split(",", 1)
                if len(parts) == 2 and parts[0].strip() in ("r5", "r6", "r7") and "r14" in parts[1]:
                    set_regs.discard(parts[0].strip())
                continue
            if omn.startswith(("ld ", "ldub ", "lduh ")):
                m = DST_RE.search(omn)
                lhs = omn.rsplit(",", 1)[0]
                if m:
                    rd = m.group(1)
                    direct_regs.discard(rd)
                    mb = re.search(r"@\(r13,(r\d+)\)", lhs)
                    if mb and consts.get("r13") == 4 and omn.startswith("ld "):
                        rb = mb.group(1)
                        if rb in reg_slots:
                            reg_slots[rd] = reg_slots[rb]
                            last_slot = reg_slots[rb]
                        elif last_slot is None:
                            reg_slots[rd] = 0
                            last_slot = 0
                    else:
                        reg_slots.pop(rd, None)
                    if rd in ("r5", "r6", "r7"):
                        set_regs.add(rd)
                        if omn.startswith("ldub "):
                            flag_regs.add(rd + "_ldub")
                        else:
                            flag_regs.discard(rd)
                            flag_regs.discard(rd + "_ldub")
                    consts.pop(rd, None)
                continue
            if omn.startswith("mov "):
                parts = omn[4:].split(",")
                if len(parts) == 2:
                    rs, rd = parts
                    if rs in ("r5", "r6", "r7") and rd != rs:
                        set_regs.discard(rs)
                    if rd in ("r5", "r6", "r7"):
                        set_regs.add(rd)
                        flag_regs.discard(rd)
                        flag_regs.discard(rd + "_ldub")
                    if rs in direct_regs:
                        direct_regs.add(rd)
                    else:
                        direct_regs.discard(rd)
                    if rs in reg_slots:
                        reg_slots[rd] = reg_slots[rs]
                    else:
                        reg_slots.pop(rd, None)
                    if rs in consts:
                        consts[rd] = consts[rs]
                    else:
                        consts.pop(rd, None)
                continue
            if omn.startswith(NON_WRITE_PREFIXES):
                continue
            m = DST_RE.search(omn)
            if m:
                rd = m.group(1)
                direct_regs.discard(rd)
                reg_slots.pop(rd, None)
                if rd in ("r5", "r6", "r7"):
                    set_regs.add(rd)
                    flag_regs.discard(rd)
                    flag_regs.discard(rd + "_ldub")
                consts.pop(rd, None)
        return (
            frozenset(set_regs),
            frozenset(flag_regs),
            frozenset(direct_regs),
            tuple(sorted(consts.items())),
            tuple(sorted(reg_slots.items())),
            last_slot,
        )

    def merge(a, b):
        sr = a[0] & b[0]
        fr = a[1] | b[1]
        dr = a[2] & b[2]
        ca, cb = dict(a[3]), dict(b[3])
        cc = tuple(sorted((k, v) for k, v in ca.items() if cb.get(k) == v))
        ra, rb = dict(a[4]), dict(b[4])
        rs = tuple(sorted((k, v) for k, v in ra.items() if rb.get(k) == v))
        sl = a[5] if a[5] == b[5] else None
        return (sr, fr, dr, cc, rs, sl)

    state_in = {start: (frozenset(in_regs), frozenset(), frozenset(), (), (), None)}
    q = deque([start])
    has_pred = {start}
    for u, ss in succs.items():
        for v in ss:
            has_pred.add(v)
    for pc in step_ops:
        if pc not in has_pred and (pc not in delay_owner or pc in explicit_targets):
            state_in[pc] = (frozenset(), frozenset(), frozenset(), (), (), None)
            q.append(pc)
    iters = 0
    while q and iters < 30000:
        iters += 1
        u = q.popleft()
        out = step_transfer(state_in[u], step_ops[u])
        for v in succs.get(u, []):
            if v not in step_ops:
                continue
            if v not in state_in:
                state_in[v] = out
                q.append(v)
            else:
                m = merge(state_in[v], out)
                if m != state_in[v]:
                    state_in[v] = m
                    q.append(v)

    vcalls = []
    for u, ops in sorted(step_ops.items()):
        if u not in state_in or (u in delay_owner and u not in explicit_targets):
            continue
        st = state_in[u]
        for opc, omn in ops:
            cm = CALL_REG_RE.match(omn)
            if cm:
                reg = cm.group(1)
                set_regs, flag_regs, direct_regs, _, reg_slots, last_slot = st
                if reg not in direct_regs:
                    slot = dict(reg_slots).get(reg, last_slot)
                    eff = {
                        r for r in set_regs
                        if r != reg and not (r in flag_regs and (r + "_ldub") in flag_regs)
                    }
                    need = 1
                    if "r5" in eff:
                        need = 2
                        if "r6" in eff:
                            need = 3
                            if "r7" in eff:
                                need = 4
                    vcalls.append((opc, slot, need, sorted(eff)))
            st = step_transfer(st, [(opc, omn)])
    return vcalls


# Known-benign scratch-register reuse where stock happened to leave an earlier
# unrelated temp in r5 before a 1-arg vtable getter or 0-arg callback (verified in stock disasm):
KNOWN_1ARG_CALLERS = frozenset({
    "dispatch_mode_event_handler_103634d0",  # slot 25 is a 1-arg getter; r5 held field stored before branch
    "process_pending_update_queue",          # 0x105470ca: C++ atexit callback `call @r0` with 0 args on `r5 == 0` beq branch
})
KNOWN_BENIGN_SCRATCH_SLOTS = frozenset({
    ("populate_and_send_capture_params", 23),        # 0x1041e5fe: 1st of 4 identical 1-arg slot-23 getters; r5 was scratch base ptr for @(r13,r5)
    ("populate_and_send_four_property_structs", 23), # 0x1041f556: 1st of 4 identical 1-arg slot-23 getters; r5 was scratch base ptr
})


def check_bare_offset_this(clean: str):
    """Flag vtable calls whose `this` (arg 0) is a bare small offset + adj with no base object pointer
    (e.g. `vt1[12].fn(0x18 + (int)vt1[12].adj)` from a broken cleanup sweep)."""
    from check_delayed_branch_args import split_args
    errs = []
    # Find locals explicitly assigned ONLY from `.adj` (e.g. `int16_t adj = ...adj;`)
    adj_vars = set()
    for ma in re.finditer(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*=\s*([^;\n]*\.adj[^;\n]*);", clean):
        lhs = ma.group(1)
        rhs = ma.group(2)
        if "+" not in rhs and "&" not in rhs and "," not in rhs:
            adj_vars.add(lhs)
    for m in FN_ANY_CALL_RE.finditer(clean):
        i = m.end()
        d = 1
        while i < len(clean) and d > 0:
            if clean[i] == "(":
                d += 1
            elif clean[i] == ")":
                d -= 1
            i += 1
        args = split_args(clean[m.end():i - 1])
        if not args:
            continue
        a0 = args[0]
        if ".adj" not in a0 and not any(re.search(rf"\b{re.escape(av)}\b", a0) for av in adj_vars):
            continue
        if re.search(r"0x8[0-9a-fA-F]{7}|-0x7[0-9a-fA-F]{7}", a0):
            continue
        s = re.sub(r"\([^)]*vtbl_entry[^)]*\)[^+,]*\.adj", "", a0)
        s = re.sub(r"[A-Za-z_][A-Za-z0-9_]*\[\d+\]\.adj", "", s)
        s = re.sub(r"[A-Za-z_][A-Za-z0-9_]*->adj", "", s)
        s = re.sub(r"\(\s*(?:int|uint|uint32_t|int32_t|short|ushort|int16_t|uintptr_t|void\s*\*)\s*\)", "", s)
        for av in adj_vars:
            s = re.sub(rf"\b{re.escape(av)}\b", "", s)
        s = re.sub(r"0x[0-9a-fA-F]+|\d+|[+\-()\s]", "", s)
        if not s:
            errs.append(f"vtable call passes bare-offset `this` without base object pointer: `{a0}`")
    return errs


def forwarded_incoming_regs(clean: str):
    """Return tuple of incoming param registers (r5/r6/r7) that are passed as call
    arguments elsewhere in the same function (sibling dispatch arms / listener calls)."""
    b = clean.find("{")
    if b < 0:
        return ()
    hdr = clean[:b]
    p2 = hdr.rfind(")")
    if p2 < 0:
        return ()
    depth, p1 = 0, -1
    for i in range(p2, -1, -1):
        if hdr[i] == ")":
            depth += 1
        elif hdr[i] == "(":
            depth -= 1
            if depth == 0:
                p1 = i
                break
    if p1 < 0:
        return ()
    inner = hdr[p1 + 1:p2].strip()
    if not inner or inner == "void":
        return ()
    params = []
    for part in inner.split(","):
        m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[\s*\])?\s*$", part.strip())
        params.append(m.group(1) if m else "")
    body = clean[b:]
    regs = []
    for idx in range(1, min(len(params), 4)):
        pname = params[idx]
        if not pname:
            continue
        # Check if pname is forwarded directly as a call argument (`, pname` or `, (cast)pname`)
        if re.search(rf",\s*(?:\([^)]*\)\s*)*\b{re.escape(pname)}\b\s*[,)]", body):
            regs.append(f"r{4 + idx}")
    return tuple(regs)


def check_one_function(name: str, src: str, addr: int, end_limit: int, func_addrs: set, rom: bytes):
    clean = mask_comments(src)
    errors = check_bare_offset_this(clean)
    if name in KNOWN_1ARG_CALLERS or ".fn)" not in src:
        return errors
    in_regs = forwarded_incoming_regs(clean)
    stock_vc = analyze_vtbl_calls_stock(addr, end_limit, func_addrs, rom, in_regs)
    if not stock_vc:
        return errors
    c_vc = find_vtbl_calls(clean)
    if not c_vc:
        return errors
    seen = set()

    # Check 1: per-slot comparison when every call to slot S is matched
    by_slot_stock = {}
    for opc, slot, need, eff in stock_vc:
        if slot is not None:
            by_slot_stock.setdefault(slot, []).append((opc, need, eff))

    for slot, scalls in by_slot_stock.items():
        if (name, slot) in KNOWN_BENIGN_SCRATCH_SLOTS:
            continue
        c_slot = [len(a) for _, s, a in c_vc if s == slot]
        if not c_slot:
            continue
        if len(c_slot) == len(scalls):
            s_needs = sorted(n for _, n, _ in scalls)
            c_lens = sorted(c_slot)
            # Every sorted position in c_lens must be >= s_needs
            bad = [(cn, sn) for cn, sn in zip(c_lens, s_needs) if cn < sn]
            if bad:
                key = ("SLOT", slot)
                if key not in seen:
                    seen.add(key)
                    errors.append(
                        f"vtable slot {slot}: stock passes arg counts {s_needs} "
                        f"but C passes {c_lens} (dropped arg(s)!)"
                    )

    # Check 2: total vcall multiset check (catches spilled-vtable-ptr calls like write_card_data_in_chunks [8].fn)
    if len(c_vc) == len(stock_vc):
        s_needs = sorted(1 if (name, s) in KNOWN_BENIGN_SCRATCH_SLOTS else n for _, s, n, _ in stock_vc)
        c_lens = sorted(len(a) for _, _, a in c_vc)
        # Only report Check 2 if not already reported by Check 1 AND there is a genuine deficit
        if any(cn < sn for cn, sn in zip(c_lens, s_needs)) and not errors:
            errors.append(
                f"direct vtable calls ({len(c_vc)} total): stock arg counts {s_needs} "
                f"exceed C arg counts {c_lens} (dropped arg(s)!)"
            )

    return errors


def count_c_params(clean: str) -> int:
    b = clean.find("{")
    if b < 0:
        return 0
    hdr = clean[:b]
    p2 = hdr.rfind(")")
    if p2 < 0:
        return 0
    depth, p1 = 0, -1
    for i in range(p2, -1, -1):
        if hdr[i] == ")":
            depth += 1
        elif hdr[i] == "(":
            depth -= 1
            if depth == 0:
                p1 = i
                break
    if p1 < 0:
        return 0
    inner = hdr[p1 + 1:p2].strip()
    if not inner or inner == "void":
        return 0
    return len(inner.split(","))


def untouched_vcall_passthrough_regs(start: int, end_limit: int, func_addrs: set, rom: bytes, c_params: int):
    """Return sorted list of incoming registers (r5/r6/r7 with index >= max(1, c_params))
    that reach a non-direct `call @r12` untouched along some call-free CFG path from entry."""
    if c_params >= 4:
        return []
    insns = disasm_func_cfg(start, end_limit, func_addrs, rom)
    if not insns or not any(mn.startswith("call") and "@r12" in mn for _, mn, _ in insns):
        return []
    by_pc = {pc: (mn, sz) for pc, mn, sz in insns}
    succs, ops = {}, {}
    for pc, mn, sz in insns:
        nxt = pc + sz
        if (":d " in mn or mn.endswith(":d")) and nxt in by_pc:
            dmn, dsz = by_pc[nxt]
            after = nxt + dsz
            ops[pc] = [(nxt, dmn), (pc, mn)]
        else:
            after = nxt
            ops[pc] = [(pc, mn)]
        s = []
        if mn.startswith(("ret", "reti", "jmp")):
            pass
        elif mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(mn)
            if m and int(m.group(1), 16) in by_pc:
                s.append(int(m.group(1), 16))
        elif mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m and int(m.group(1), 16) in by_pc:
                s.append(int(m.group(1), 16))
            if after in by_pc:
                s.append(after)
        else:
            if after in by_pc:
                s.append(after)
        succs[pc] = s

    init_mask = 0
    for idx in range(max(1, c_params), 4):
        init_mask |= 1 << (idx - 1)
    seen = set()
    q = deque([(start, init_mask, False)])
    hit_regs = set()
    while q:
        pc, mask, r12d = q.popleft()
        if not mask or (pc, mask, r12d) in seen:
            continue
        seen.add((pc, mask, r12d))
        cur_mask, cur_r12d = mask, r12d
        called = False
        for _, omn in ops[pc]:
            if omn.startswith("call"):
                if "@r12" in omn and not cur_r12d:
                    for bit, rnm in ((1, "r5"), (2, "r6"), (4, "r7")):
                        if cur_mask & bit:
                            hit_regs.add(rnm)
                called = True
                break
            if omn.startswith("ldi:32 ") and omn.endswith(",r12"):
                cur_r12d = True
            elif omn.startswith(("ld ", "ldub ", "lduh ")) and omn.endswith(",r12"):
                cur_r12d = False
            if not omn.startswith(NON_WRITE_PREFIXES):
                md = DST_RE.search(omn)
                if md:
                    r = md.group(1)
                    if r == "r5":
                        cur_mask &= ~1
                    elif r == "r6":
                        cur_mask &= ~2
                    elif r == "r7":
                        cur_mask &= ~4
        if not called and cur_mask:
            for v in succs.get(pc, []):
                if v in ops:
                    q.append((v, cur_mask, cur_r12d))
    return sorted(hit_regs)


def check_passthrough_forwarders(funcs, func_addrs: set, rom: bytes):
    """Interprocedural Pass: catch narrow vtable passthrough forwarders whose C signature
    drops an incoming arg register (r5/r6/r7) that stock callers explicitly set and that
    the forwarder passes straight through untouched into `call @r12` (e.g. SD card format
    buffer pointer `r7` in `call_virtual_slot_6_and_helper`)."""
    end_map = {
        f[0]: min(funcs[i + 1][0] if i + 1 < len(funcs) else ROM_BASE + len(rom), f[0] + 0x8000)
        for i, f in enumerate(funcs)
    }
    candidates = {}
    for addr, name, path, txt in funcs:
        if ".fn)" not in txt:
            continue
        clean = mask_comments(txt)
        c_params = count_c_params(clean)
        if c_params >= 4:
            continue
        pass_regs = untouched_vcall_passthrough_regs(addr, end_map[addr], func_addrs, rom, c_params)
        if pass_regs:
            candidates[addr] = (name, path, c_params, pass_regs)

    if not candidates:
        return []

    cand_set = set(candidates.keys())
    hits = {}
    for addr, name, path, _ in funcs:
        insns = disasm_func_cfg(addr, end_map[addr], func_addrs, rom)
        if not insns:
            continue
        r12_val = None
        for idx_i, (pc, mn, _) in enumerate(insns):
            m_ldi = LDI32_R12_RE.match(mn)
            if m_ldi:
                r12_val = int(m_ldi.group(1), 16)
                continue
            tgt = None
            m_c = CALL_IMM_RE.match(mn)
            if m_c:
                tgt = int(m_c.group(1), 16)
            elif mn.startswith("call") and "@r12" in mn and r12_val is not None:
                tgt = r12_val
            if mn.startswith("call"):
                r12_val = None
            elif mn.endswith(",r12"):
                r12_val = None
            if tgt not in cand_set:
                continue
            end_i = idx_i + 2 if ":d" in mn else idx_i + 1
            start_i = idx_i - 1
            while start_i >= 0:
                pmn = insns[start_i][1]
                if pmn.startswith(("call", "bra", "ret", "jmp")):
                    start_i += 2 if ":d" in pmn else 1
                    break
                start_i -= 1
            else:
                start_i = 0
            set_regs = set()
            for j in range(start_i, min(end_i, len(insns))):
                _, jmn, _ = insns[j]
                if jmn.startswith("call"):
                    continue
                if jmn.startswith("mov "):
                    ps = jmn[4:].split(",")
                    if len(ps) == 2:
                        if ps[0] in ("r5", "r6", "r7") and ps[1] != ps[0]:
                            set_regs.discard(ps[0])
                        if ps[1] in ("r5", "r6", "r7"):
                            set_regs.add(ps[1])
                    continue
                if jmn.startswith(("st ", "sth ", "stb ")):
                    ps = jmn.split(None, 1)[1].split(",", 1)
                    if len(ps) == 2 and ps[0].strip() in ("r5", "r6", "r7") and "r14" in ps[1]:
                        set_regs.discard(ps[0].strip())
                    continue
                if jmn.startswith(NON_WRITE_PREFIXES):
                    continue
                md = DST_RE.search(jmn)
                if md and md.group(1) in ("r5", "r6", "r7"):
                    set_regs.add(md.group(1))
            _, _, c_params, pass_regs = candidates[tgt]
            next_reg = f"r{4 + max(1, c_params)}"
            if next_reg in pass_regs and next_reg in set_regs:
                hits.setdefault(tgt, []).append((name, pc, sorted(set_regs)))

    failures = []
    for tgt, clist in sorted(hits.items()):
        nm, path, c_params, pass_regs = candidates[tgt]
        rel = os.path.relpath(path, REPO_ROOT) if os.path.isabs(path) else path
        c0_nm, c0_pc, c0_regs = clist[0]
        failures.append((
            rel, nm, tgt,
            f"narrow vtable passthrough forwarder: C has {c_params} param(s) but stock leaves "
            f"{pass_regs} untouched into `call @r12` and {len(clist)} caller(s) set {c0_regs} "
            f"(e.g. {c0_nm} @ 0x{c0_pc:08x})"
        ))
    return failures


def run_self_test(rom: bytes) -> int:
    frdis.FW = rom
    frdis.BASE = ROM_BASE
    func_addrs = {
        0x10477018, 0x10477064, 0x1052be1e, 0x1052beb4,
        0x103658cc, 0x10365906, 0x10478080, 0x104780b0,
        0x104bcec8, 0x104bd0f4, 0x10507ff6, 0x1050825e,
    }
    tests = [
        ("poll_virtual_method_until_nonzero BAD", "poll_virtual_method_until_nonzero",
         KNOWN_BAD_POLL_VMETHOD, 0x10477018, 0x10477064, True),
        ("poll_virtual_method_until_nonzero GOOD", "poll_virtual_method_until_nonzero",
         KNOWN_GOOD_POLL_VMETHOD, 0x10477018, 0x10477064, False),
        ("dispatch_virtual_method_on_result BAD", "dispatch_virtual_method_on_result",
         KNOWN_BAD_DISPATCH_RESULT, 0x1052be1e, 0x1052beb4, True),
        ("dispatch_virtual_method_on_result GOOD", "dispatch_virtual_method_on_result",
         KNOWN_GOOD_DISPATCH_RESULT, 0x1052be1e, 0x1052beb4, False),
        ("invoke_virtual_slot_on_two_objects_103658cc BAD", "invoke_virtual_slot_on_two_objects_103658cc",
         KNOWN_BAD_BARE_OFFSET_THIS, 0x103658cc, 0x10365906, True),
        ("invoke_virtual_slot_on_two_objects_103658cc GOOD", "invoke_virtual_slot_on_two_objects_103658cc",
         KNOWN_GOOD_BARE_OFFSET_THIS, 0x103658cc, 0x10365906, False),
        ("invoke_virtual_method_0x60003 BAD", "invoke_virtual_method_0x60003",
         KNOWN_BAD_INVOKE_0x60003, 0x10478080, 0x104780b0, True),
        ("invoke_virtual_method_0x60003 GOOD", "invoke_virtual_method_0x60003",
         KNOWN_GOOD_INVOKE_0x60003, 0x10478080, 0x104780b0, False),
        ("dispatch_event_by_type_104bcec8 BAD", "dispatch_event_by_type_104bcec8",
         KNOWN_BAD_DISPATCH_EVENT_BY_TYPE, 0x104bcec8, 0x104bd0f4, True),
        ("dispatch_event_by_type_104bcec8 GOOD", "dispatch_event_by_type_104bcec8",
         KNOWN_GOOD_DISPATCH_EVENT_BY_TYPE, 0x104bcec8, 0x104bd0f4, False),
        ("format_and_dispatch_four_items call @r0 BAD", "format_and_dispatch_four_items",
         KNOWN_BAD_FORMAT_FOUR_ITEMS, 0x10507ff6, 0x1050825e, True),
        ("format_and_dispatch_four_items call @r0 GOOD", "format_and_dispatch_four_items",
         KNOWN_GOOD_FORMAT_FOUR_ITEMS, 0x10507ff6, 0x1050825e, False),
    ]
    ok = True
    for label, nm, src, addr, end, expect_fail in tests:
        errs = check_one_function(nm, src, addr, end, func_addrs, rom)
        got_fail = bool(errs)
        if got_fail != expect_fail:
            print(f"SELF-TEST FAIL [{label}]: expect_fail={expect_fail} got={errs}")
            ok = False
        else:
            print(f"SELF-TEST PASS [{label}]: fail={got_fail} ({len(errs)} hit(s))")

    pt_addrs = {0x1047e7f6, 0x1047e86c, 0x1047e898}
    for label, src, expect_fail in (
        ("call_virtual_slot_6_and_helper passthrough BAD", KNOWN_BAD_SLOT6_PASSTHROUGH, True),
        ("call_virtual_slot_6_and_helper passthrough GOOD", KNOWN_GOOD_SLOT6_PASSTHROUGH, False),
    ):
        mini = [
            (0x1047e7f6, "copy_data_in_chunks", "copy_data_in_chunks.c", "void copy_data_in_chunks(void){}"),
            (0x1047e86c, "call_virtual_slot_6_and_helper", "call_virtual_slot_6_and_helper.c", src),
            (0x1047e898, "sentinel", "sentinel.c", "void sentinel(void){}"),
        ]
        errs = check_passthrough_forwarders(mini, pt_addrs, rom)
        got_fail = bool(errs)
        if got_fail != expect_fail:
            print(f"SELF-TEST FAIL [{label}]: expect_fail={expect_fail} got={errs}")
            ok = False
        else:
            print(f"SELF-TEST PASS [{label}]: fail={got_fail} ({len(errs)} hit(s))")
    return 0 if ok else 1


def main() -> int:
    ap = argparse.ArgumentParser(description="Check direct vtable calls for dropped r5/r6/r7 arguments")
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

    failures = []
    for i, (addr, name, path, txt) in enumerate(funcs):
        end_addr = min(funcs[i + 1][0] if i + 1 < len(funcs) else ROM_BASE + len(rom), addr + 0x8000)
        errs = check_one_function(name, txt, addr, end_addr, func_addrs, rom)
        for e in errs:
            rel = os.path.relpath(path, REPO_ROOT)
            failures.append((rel, name, addr, e))

    failures.extend(check_passthrough_forwarders(funcs, func_addrs, rom))

    if failures:
        print(f"FAIL: {len(failures)} direct vtable-call arity mismatch(es) across {len(funcs)} ROM funcs:")
        for rel, name, addr, e in failures:
            print(f"  {rel} ({name} @ 0x{addr:08x}): {e}")
        return 1

    print(f"PASS: 0 direct vtable-call arity mismatches across {len(funcs)} ROM funcs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
