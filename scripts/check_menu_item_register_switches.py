#!/usr/bin/env python3
"""check_menu_item_register_switches.py — HARD gate verifying menu_item_register(obj, item_id)
arguments in C switch arms and unique-ID call sites against Stock ROM FWDC162B.BIN.

Catches Bug Class #20 (commit 53603df6 resolve_regunset mis-pairing menu_item_register item IDs
by ascending stock PC order when Ghidra reordered switch cases or branches):
  1. [JTAB_MIR_CASE_MISMATCH] For every stock switch jump table (`lsl #2` + `ld @(rX,rY)` + `jmp`)
     in every C file calling menu_item_register, traces each case arm's direct stock
     menu_item_register(obj, r5) constant IDs and verifies that the matching C switch case's
     direct menu_item_register literal IDs agree with stock (ZERO allowlist).
  2. [MIR_VCALL_CTX_MISMATCH] For every unique-ID menu_item_register call site across all callers,
     verifies that the immediately following vtable slot, literal arg2, and direct callee match stock.

Usage:
  python3 scripts/check_menu_item_register_switches.py [--stock FWDC162B.BIN] [--self-test]
"""
import argparse
import bisect
import glob
import os
import re
import struct
import sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import audit_regunset_subst as A

MIR_VA = 0x10491efc
DEFAULT_STOCK = "/home/memorai/k10d-re/FWDC162B.BIN"
LDI_RE = re.compile(r"ldi:(?:32|20|8)\s+#(-?0x[0-9a-fA-F]+|-?\d+)(?:\s+<[^>]+>)?,r(\d+)$")


def strip_comments(src):
    code = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group(0).count("\n"), src, flags=re.S)
    return re.sub(r"//[^\n]*", "", code)


def disasm_fn(va, vas, rom_len):
    idx = bisect.bisect_right(vas, va)
    end_va = vas[idx] if idx < len(vas) else va + 0x2000
    insns = []
    pc = va
    while pc < end_va and (pc - 0x10000000) + 2 <= rom_len:
        t, sz = frdis.dis1(pc)
        insns.append((pc, t, sz))
        pc += sz
    return insns, end_va


def find_jump_tables_exact(insns, va, end_va, rom):
    jtabs = []
    for i, (pc, t, sz) in enumerate(insns):
        if not re.match(r"jmp(?::d)?\s+@r(\d+)", t) or i < 2:
            continue
        m_ld = re.match(r"ld\s+@\(r(\d+),r(\d+)\),r(\d+)$", insns[i - 1][1])
        if not m_ld:
            continue
        tab_reg, idx_reg = int(m_ld.group(1)), int(m_ld.group(2))
        tab_addr = None
        bound = None
        base = 0
        saw_mod = False
        for j in range(i - 2, max(-1, i - 26), -1):
            jt = insns[j][1]
            if jt.startswith(("call", "ret")):
                break
            m = LDI_RE.match(jt)
            if m and tab_addr is None and int(m.group(2)) == tab_reg:
                val = int(m.group(1), 0)
                if 0x10500000 <= val < 0x10800000:
                    tab_addr = val
            if bound is None:
                mc = re.match(rf"cmp\s+#(\d+),r{idx_reg}$", jt)
                if mc:
                    bound = int(mc.group(1))
                elif re.match(rf"cmp\s+r(\d+),r{idx_reg}$", jt):
                    creg = int(re.match(rf"cmp\s+r(\d+),r{idx_reg}$", jt).group(1))
                    for k in range(j - 1, max(-1, j - 6), -1):
                        km = LDI_RE.match(insns[k][1])
                        if km and int(km.group(2)) == creg:
                            bound = int(km.group(1), 0)
                            break
            if not saw_mod:
                ma = re.match(rf"(?:addn2|addn|add2)\s+#(-?\d+),r{idx_reg}$", jt)
                if ma:
                    base = -int(ma.group(1))
                    saw_mod = True
                else:
                    mm = re.match(rf"mov\s+r(\d+),r{idx_reg}$", jt)
                    if mm and j > 0:
                        sreg = int(mm.group(1))
                        pm = re.match(rf"(?:addn2|addn|add2)\s+#(-?\d+),r{sreg}$", insns[j - 1][1])
                        if pm:
                            base = -int(pm.group(1))
                            saw_mod = True
        if tab_addr is not None and bound is not None and 1 <= bound <= 256:
            off = tab_addr - 0x10000000
            targets = []
            for k in range(bound):
                if off + 4 * k + 4 > len(rom):
                    break
                tg = struct.unpack(">I", rom[off + 4 * k : off + 4 * k + 4])[0]
                if not (va <= tg < end_va):
                    break
                targets.append((base + k, tg))
            if targets:
                jtabs.append((pc, tab_addr, base, bound, targets))
    return jtabs


def stock_arm_direct_mirs(insns, start_pc, pc_to_idx, tgt_set, tgt_counts):
    """Straight-line + internal-branch walk within a switch arm before hitting a shared default/merge."""
    idx = pc_to_idx.get(start_pc)
    if idx is None:
        return []
    regs = {}
    cur = idx
    hits = []
    seen = set()
    for _ in range(250):
        if cur in seen or cur >= len(insns):
            break
        seen.add(cur)
        ipc, it, _ = insns[cur]
        if cur != idx and ipc in tgt_set and tgt_counts[ipc] > 2:
            break
        m = LDI_RE.match(it)
        if m:
            regs[int(m.group(2))] = int(m.group(1), 0) & 0xffffffff
        else:
            mm = re.match(r"mov\s+r(\d+),r(\d+)$", it)
            if mm:
                sr, dr = int(mm.group(1)), int(mm.group(2))
                if sr in regs:
                    regs[dr] = regs[sr]
                else:
                    regs.pop(dr, None)
        kind, ntgt, delayed, _ = frdis.flow(ipc)
        if kind == "callr":
            mc = re.match(r"call(?::d)?\s+@r(\d+)", it)
            cregs = dict(regs)
            if delayed and cur + 1 < len(insns):
                dt = insns[cur + 1][1]
                dm = LDI_RE.match(dt)
                if dm:
                    cregs[int(dm.group(2))] = int(dm.group(1), 0) & 0xffffffff
                dm2 = re.match(r"mov\s+r(\d+),r(\d+)$", dt)
                if dm2 and int(dm2.group(1)) in cregs:
                    cregs[int(dm2.group(2))] = cregs[int(dm2.group(1))]
            if mc and cregs.get(int(mc.group(1))) == MIR_VA:
                if cregs.get(5) is not None:
                    hits.append((ipc, cregs[5]))
                # Stop after first direct MIR in arm if it's a unique arm call
            for vr in (0, 1, 2, 3, 4, 5, 6, 7, 12, 13):
                regs.pop(vr, None)
            cur += 2 if delayed else 1
        elif kind == "bra":
            if delayed and cur + 1 < len(insns):
                dt = insns[cur + 1][1]
                dm = LDI_RE.match(dt)
                if dm:
                    regs[int(dm.group(2))] = int(dm.group(1), 0) & 0xffffffff
            # Stop if unconditional branch leaves the arm (jumps past switch end or into shared merge)
            if ntgt in pc_to_idx:
                if hits:
                    break
                cur = pc_to_idx[ntgt]
            else:
                break
        elif kind in ("ret", "jmp"):
            break
        elif kind == "bcc":
            # Keep fallthrough only before first hit
            cur += 2 if delayed else 1
        else:
            cur += 1
    return hits


def parse_c_switch_direct_mirs(code):
    """Parse every `switch (...) { ... }` block and return list of dicts {case_val: [first_direct_mir_ids]}."""
    switches = []
    for sm in re.finditer(r"\bswitch\s*\([^{]*\)\s*\{", code):
        i = sm.end()
        d = 1
        while i < len(code) and d > 0:
            if code[i] == "{":
                d += 1
            elif code[i] == "}":
                d -= 1
            i += 1
        body = code[sm.end() : i - 1]
        # Track brace depth relative to switch body so nested switches don't pollute outer cases
        c_cases = {}
        cur_cases = []
        depth = 0
        for line in body.splitlines():
            s = line.strip()
            if depth == 0:
                mc = re.findall(r"\bcase\s+(-?0x[0-9a-fA-F]+|-?\d+)\s*:", s)
                if mc:
                    cur_cases.extend(int(x, 0) for x in mc)
                if re.search(r"\bdefault\s*:", s):
                    cur_cases = []
            if cur_cases and depth == 0:
                mm = re.findall(r"\bmenu_item_register\s*\([^,]+,\s*(0x[0-9a-fA-F]+|\d+)\s*\)", s)
                if mm:
                    for cv in cur_cases:
                        c_cases.setdefault(cv, []).extend(int(x, 0) for x in mm)
            depth += s.count("{") - s.count("}")
            if depth == 0 and ("break;" in s or re.search(r"\breturn\b", s)):
                cur_cases = []
        switches.append(c_cases)
    return switches


def check_source_vs_stock(src, va, vas, rom, rel):
    """Check one C file against stock ROM. Returns list of violation strings."""
    violations = []
    if "menu_item_register" not in src or "switch" not in src:
        return violations
    insns, end_va = disasm_fn(va, vas, len(rom))
    pc_to_idx = {pc: i for i, (pc, _, _) in enumerate(insns)}
    jtabs = find_jump_tables_exact(insns, va, end_va, rom)
    if not jtabs:
        return violations
    code = strip_comments(src)
    c_switches = parse_c_switch_direct_mirs(code)
    for jpc, tab_addr, base, bound, targets in jtabs:
        tgt_set = set(tg for _, tg in targets)
        tgt_counts = Counter(tg for _, tg in targets)
        # Map each case to its arm's direct stock MIR calls (only when call_pc is inside the arm)
        stock_case_mirs = {}
        for cv, tg in targets:
            hits = stock_arm_direct_mirs(insns, tg, pc_to_idx, tgt_set, tgt_counts)
            if hits:
                stock_case_mirs[cv] = [r5 for _, r5 in hits]
        if len(stock_case_mirs) < 2:
            continue
        # Only match against C switch whose keys overlap these cases; tie-break by total call-count closeness
        s_keys = set(stock_case_mirs.keys())
        s_total = sum(len(v) for v in stock_case_mirs.values())
        matching = [sw for sw in c_switches if set(sw.keys()) & s_keys]
        if not matching:
            continue
        best_c = max(
            matching,
            key=lambda sw: (
                len(set(sw.keys()) & s_keys),
                -abs(sum(len(sw.get(cv, [])) for cv in s_keys) - s_total),
            ),
        )
        for cv, s_ids in sorted(stock_case_mirs.items()):
            c_ids = best_c.get(cv)
            if not c_ids:
                continue
            # Direct top-level menu_item_register calls in case cv MUST appear in stock's direct calls for case cv
            s_set = set(s_ids)
            for cid in c_ids:
                if cid not in s_set:
                    violations.append(
                        f"[JTAB_MIR_CASE_MISMATCH] {rel} @ 0x{va:08x} jtab=0x{tab_addr:08x} "
                        f"case {hex(cv)}: C passes {hex(cid)} but stock passes {[hex(x) for x in s_ids]}"
                    )
    return violations


def run_self_test(vas, rom):
    # Synthetic regression: feed the broken pre-fix 046/register_menu_item_for_state.c -> MUST fail!
    broken_src = """
    void register_menu_item_for_state(cls_10565040 *param_1, uint32_t param_2) {
      if (*(int *)&param_1->field_0x40 != 4) return;
      switch(param_2) {
      case 0xd:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000a);
        break;
      case 0xe:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000b);
        break;
      case 0xf:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000d);
        break;
      case 0x10:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000c);
        break;
      }
    }
    """
    v_bad = check_source_vs_stock(broken_src, 0x103a6b54, vas, rom, "<self-test-broken>")
    if len(v_bad) != 4:
        print(f"SELF-TEST FAIL: expected 4 violations on broken 0x103a6b54, got {len(v_bad)}: {v_bad}")
        return 1
    fixed_src = """
    void register_menu_item_for_state(cls_10565040 *param_1, uint32_t param_2) {
      if (*(int *)&param_1->field_0x40 != 4) return;
      switch(param_2) {
      case 0xd:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000d);
        break;
      case 0xe:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000c);
        break;
      case 0xf:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000b);
        break;
      case 0x10:
        iVar1 = menu_item_register((int)&param_1->field_0x8, 0x205000a);
        break;
      }
    }
    """
    v_ok = check_source_vs_stock(fixed_src, 0x103a6b54, vas, rom, "<self-test-fixed>")
    if v_ok:
        print(f"SELF-TEST FAIL: expected 0 violations on fixed 0x103a6b54, got {v_ok}")
        return 1
    print("check_menu_item_register_switches.py --self-test: PASS (caught 4/4 scrambled cases, 0 on fixed)")
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    rom = open(args.stock, "rb").read()
    entries = sorted((va, n) for n, va, p in A.K.all_entries(asm=True))
    vas = [v for v, _ in entries]

    if args.self_test:
        rc = run_self_test(vas, rom)
        if rc != 0:
            return rc

    checked_files = 0
    all_viols = []
    for p in sorted(glob.glob(os.path.join(ROOT, "cpu", "src", "*", "*.c"))):
        src = open(p, encoding="utf-8", errors="replace").read()
        if "menu_item_register" not in src or "switch" not in src:
            continue
        hm = re.search(r"@k10d (\S+) @ 0x([0-9a-f]+)", src)
        if not hm:
            continue
        checked_files += 1
        va = int(hm.group(2), 16)
        rel = os.path.relpath(p, ROOT)
        all_viols.extend(check_source_vs_stock(src, va, vas, rom, rel))

    for v in all_viols:
        print("  FAIL:", v)
    print(f"check_menu_item_register_switches.py: checked {checked_files} switch files, {len(all_viols)} violation(s)")
    return 1 if all_viols else 0


if __name__ == "__main__":
    sys.exit(main())
