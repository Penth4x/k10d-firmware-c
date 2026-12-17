#!/usr/bin/env python3
"""check_char_signedness.py — HARD gate check for -funsigned-char vs stock signed char (extsb).

Makefile.gnu compiles cpu/src with -funsigned-char, whereas stock Softune C
used signed char (emitting `extsb` after byte loads / byte arithmetic whenever
the 8-bit value was sign-extended to 32-bit int).

Caught live by runtime scenario b1_raw_multishot_play:
  - extract_status_bitfield @ 0x1046b25a: `(int)(char)(*p & mask)` compiled
    without `extsb` under -funsigned-char, returning +255 instead of -1 for
    rear e-dial CCW steps (inverting zoom-out into zoom-in!).
  - Plus 8 other stock functions across cpu/src (LCD brightness table [-7..+7],
    WB shift offsets, signed ROM lookup tables, etc.).

Algorithm:
  1. Disassemble every catalogued cpu/src/*.c ROM function via CFG reachability
     (modeling delayed branches, shared delay-slot targets, and switch tables).
  2. Run forward dataflow to separate constant loads (`ldi:8 #0xNN; extsb`,
     used by Softune for negative offsets like -8) from true data `extsb`.
  3. Classify each data-`extsb` consumer: ignore sign-irrelevant uses
     (immediate `extub`, immediate `stb` truncation, or `cmp` + `beq`/`bne`
     equality check). Flag every sign-sensitive data-`extsb` (arithmetic,
     signed ordering, 32-bit store, return value, or call argument).
  4. Verify the C source explicitly uses `signed char` / `int8_t` (not plain
     `char`, which is unsigned under -funsigned-char) and does not perform
     plain `(char)` / `*(char *)` sign-extension conversions.

Usage:
  python3 scripts/check_char_signedness.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_char_signedness.py --self-test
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
from audit_regunset_subst import mask_comments

HEADER_RE = re.compile(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)")
BRANCH_TGT_RE = re.compile(r"0x([0-9a-fA-F]+)")
DST_RE = re.compile(r",(r\d+)$")
SIGNED_CHAR_RE = re.compile(r"\b(?:signed\s+char|int8_t)\b")
PLAIN_CHAR_SIGN_CAST_RE = re.compile(
    r"\(\s*int\s*\)\s*\(?\s*(?:\(\s*char\s*\)|\*\s*\(\s*char\s*\*\s*\))"
    r"|\*\s*\(\s*char\s*\*\s*\)[^;\n]*[*/+-]"
)

KNOWN_BAD_EXTRACT_STATUS = """/* @k10d extract_status_bitfield @ 0x1046b25a */
int extract_status_bitfield(void *param_1, int param_2) {
  int iVar1;
  int *piVar2 = 0;
  iVar1 = (int)(char)(*(byte *)((int)param_1 + *piVar2) & *(byte *)(piVar2 + 1));
  return iVar1;
}
"""

KNOWN_GOOD_EXTRACT_STATUS = """/* @k10d extract_status_bitfield @ 0x1046b25a */
int extract_status_bitfield(void *param_1, int param_2) {
  int iVar1;
  int *piVar2 = 0;
  iVar1 = (int)(signed char)(*(byte *)((int)param_1 + *piVar2) & *(byte *)(piVar2 + 1));
  return iVar1;
}
"""

KNOWN_BAD_CLAMP = """/* @k10d clamp_and_write_byte_field @ 0x10443720 */
void clamp_and_write_byte_field(void *param_1, int param_2) {
  *(char *)((int)param_1 + 0x81) = (char)param_2;
  uint uVar1 = *(char *)((int)param_1 + 0x81) * 2 + (uint)*(byte *)((int)param_1 + 0x82);
}
"""

KNOWN_GOOD_CLAMP = """/* @k10d clamp_and_write_byte_field @ 0x10443720 */
void clamp_and_write_byte_field(void *param_1, int param_2) {
  *(signed char *)((int)param_1 + 0x81) = (signed char)param_2;
  uint uVar1 = *(signed char *)((int)param_1 + 0x81) * 2 + (uint)*(byte *)((int)param_1 + 0x82);
}
"""


def disasm_func_cfg(start: int, end_limit: int, func_addrs: set, rom: bytes):
    insns = {}
    work = deque([start])
    seen = set()
    rom_len = len(rom)
    while work:
        pc = work.popleft()
        if pc in seen or pc < start or pc >= end_limit or (pc != start and pc in func_addrs):
            continue
        while pc < end_limit and pc not in seen and (pc == start or pc not in func_addrs):
            seen.add(pc)
            mn, sz = frdis.dis1(pc)
            insns[pc] = (mn, sz)
            is_delayed = (":d " in mn or mn.endswith(":d"))
            nxt = pc + sz
            if is_delayed and nxt < end_limit:
                dmn, dsz = frdis.dis1(nxt)
                if nxt not in insns:
                    insns[nxt] = (dmn, dsz)
                after = nxt + dsz
            else:
                after = nxt
            if mn.startswith(("ret", "reti")):
                break
            elif mn.startswith("bra"):
                m = BRANCH_TGT_RE.search(mn)
                if m:
                    work.append(int(m.group(1), 16))
                break
            elif mn.startswith("jmp"):
                for bpc in sorted(insns.keys(), reverse=True)[:8]:
                    bmn, _ = insns[bpc]
                    if bmn.startswith("ldi:32 #0x10"):
                        m = BRANCH_TGT_RE.search(bmn)
                        if m:
                            tbl = int(m.group(1), 16)
                            if ROM_BASE <= tbl < ROM_BASE + rom_len - 4:
                                for k in range(256):
                                    off = tbl - ROM_BASE + k * 4
                                    if off + 4 > rom_len:
                                        break
                                    t = int.from_bytes(rom[off:off + 4], "big")
                                    if start <= t < end_limit and (t & 1) == 0:
                                        work.append(t)
                                    else:
                                        break
                        break
                break
            elif mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
                m = BRANCH_TGT_RE.search(mn)
                if m:
                    work.append(int(m.group(1), 16))
                pc = after
            else:
                pc = after
    return sorted((pc, mn, sz) for pc, (mn, sz) in insns.items())


def is_sign_irrelevant_use(insns_by_pc: dict, extsb_pc: int, reg: str, delayed_branch_mn: str = "") -> bool:
    """Return True if the extsb result in `reg` is provably sign-irrelevant:
    - immediately zero-extended (`extub reg`)
    - immediately truncated by byte store (`stb reg,...`) and dead
    - only compared via `cmp ...,reg` followed by `beq`/`bne` (equality only)
    """
    if delayed_branch_mn:
        if delayed_branch_mn.startswith(("call", "ret", "jmp")):
            return False
        if delayed_branch_mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(delayed_branch_mn)
            if not m:
                return False
            pc = int(m.group(1), 16)
        else:
            pc = extsb_pc + 2
    else:
        pc = extsb_pc + 2

    # Follow up to 6 straight-line instructions looking for the first consumer of `reg`
    saw_cmp_eq = False
    for _ in range(8):
        if pc not in insns_by_pc:
            break
        mn, sz = insns_by_pc[pc]
        nxt = pc + sz
        # Check immediate overwrite/truncation
        if mn == f"extub {reg}":
            return True
        if mn.startswith(f"stb {reg},"):
            # Verify reg is not also used right after as non-byte
            pc = nxt
            # Peek next 3 instructions: if reg is overwritten or branch/ret, purely byte store
            for _ in range(4):
                if pc not in insns_by_pc:
                    return True
                mn2, sz2 = insns_by_pc[pc]
                if reg not in re.findall(r"\br\d+\b", mn2):
                    pc += sz2
                    continue
                m_dst = DST_RE.search(mn2)
                if m_dst and m_dst.group(1) == reg and not mn2.startswith(("add", "sub", "and", "or", "eor", "cmp")):
                    return True
                return False
            return True
        # Equality comparison check
        if mn.startswith("cmp ") and re.search(rf"\b{reg}\b", mn):
            # Look at the following branch instruction
            if nxt in insns_by_pc:
                bmn, _ = insns_by_pc[nxt]
                if bmn.startswith(("beq", "bne")):
                    saw_cmp_eq = True
                    # Check if reg is reused on fallthrough (non-branch) path;
                    # if immediately overwritten or branched away, sign-irrelevant!
                    return True
            return False
        # Any other use of reg (arithmetic, mov, st, call, ret) -> sign-sensitive!
        if re.search(rf"\b{reg}\b", mn):
            # If reg is purely overwritten without reading it, dead (shouldn't happen)
            if mn.startswith(("ldi:", "ld ", "ldub ", "lduh ")) and mn.endswith(f",{reg}"):
                # Careful: ldub @(r13,reg),reg reads reg!
                lhs = mn.rsplit(",", 1)[0]
                if not re.search(rf"\b{reg}\b", lhs):
                    return saw_cmp_eq
            return False
        if mn.startswith(("ret", "call", "bra", "jmp")):
            return False
        pc = nxt
    return False


def find_sign_sensitive_extsb(start: int, end_limit: int, func_addrs: set, rom: bytes):
    """Return list of (pc, mnem, src_desc) for sign-sensitive data extsb in stock."""
    insns = disasm_func_cfg(start, end_limit, func_addrs, rom)
    if not insns or not any(mn.startswith("extsb ") for _, mn, _ in insns):
        return []

    by_pc = {pc: (mn, sz) for pc, mn, sz in insns}
    # Collect explicit branch targets (note: a target can also be another branch's delay slot!)
    explicit_targets = set()
    for pc, mn, sz in insns:
        if mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                explicit_targets.add(int(m.group(1), 16))

    # Build CFG edges where every pc is a node (delay slot executed BEFORE transfer,
    # while still allowing explicit jumps directly to the delay slot pc).
    succs = {}
    step_ops = {}
    delay_owner = {}  # delay_pc -> branch_mn
    for pc, mn, sz in insns:
        is_delayed = (":d " in mn or mn.endswith(":d"))
        nxt = pc + sz
        if is_delayed and nxt in by_pc:
            dmn, dsz = by_pc[nxt]
            delay_owner[nxt] = mn
            after = nxt + dsz
            step_ops[pc] = [(nxt, dmn, mn), (pc, mn, "")]
        else:
            after = nxt
            step_ops[pc] = [(pc, mn, "")]
        s = []
        if mn.startswith(("ret", "reti")):
            pass
        elif mn.startswith("bra"):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                t = int(m.group(1), 16)
                if t in by_pc:
                    s.append(t)
        elif mn.startswith("jmp"):
            pass
        elif mn.startswith("b") and not mn.startswith(("btst", "band", "bor", "beor")):
            m = BRANCH_TGT_RE.search(mn)
            if m:
                t = int(m.group(1), 16)
                if t in by_pc:
                    s.append(t)
            if after in by_pc:
                s.append(after)
        else:
            if after in by_pc:
                s.append(after)
        succs[pc] = s

    def transfer(st, ops):
        st = dict(st)
        for opc, omn, _ in ops:
            if omn.startswith(("ldi:8 ", "ldi:20 ", "ldi:32 ")):
                m = DST_RE.search(omn)
                if m:
                    st[m.group(1)] = "CONST"
            elif omn.startswith("mov "):
                parts = omn[4:].split(",")
                if len(parts) == 2 and parts[1].startswith("r"):
                    st[parts[1]] = st.get(parts[0], "DATA")
            elif omn.startswith("call"):
                for r in ["r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"]:
                    st[r] = "DATA"
                st["r4"] = f"RETVAL({omn})"
            elif omn.startswith("extsb "):
                reg = omn.split()[1]
                if st.get(reg) != "CONST":
                    st[reg] = "EXTSB_DATA"
            elif omn.startswith(("st ", "sth ", "stb ", "stm", "cmp", "btst", "andccr", "orccr", "nop", "div", "bra", "b", "ret", "jmp")):
                pass
            else:
                m = DST_RE.search(omn)
                if m:
                    st[m.group(1)] = omn
        return st

    def merge(a, b):
        out = dict(a)
        changed = False
        for k, v in b.items():
            if k not in out:
                out[k] = v
                changed = True
            elif out[k] != v:
                if out[k] != "DATA":
                    out[k] = "DATA"
                    changed = True
        return out, changed

    state_in = {start: {f"r{k}": ("PARAM" if 4 <= k <= 7 else "DATA") for k in range(16)}}
    q = deque([start])

    # Seed switch targets (reachable nodes with no CFG predecessor except start)
    has_pred = {start}
    for u, ss in succs.items():
        for v in ss:
            has_pred.add(v)
    for pc in step_ops:
        if pc not in has_pred and (pc not in delay_owner or pc in explicit_targets):
            state_in[pc] = {f"r{k}": "DATA" for k in range(16)}
            q.append(pc)

    iters = 0
    while q and iters < 20000:
        iters += 1
        u = q.popleft()
        out = transfer(state_in[u], step_ops[u])
        for v in succs.get(u, []):
            if v not in step_ops:
                continue
            if v not in state_in:
                state_in[v] = dict(out)
                q.append(v)
            else:
                merged, ch = merge(state_in[v], out)
                if ch:
                    state_in[v] = merged
                    q.append(v)

    hits = []
    seen_hits = set()
    for u, ops in sorted(step_ops.items()):
        if u not in state_in:
            continue
        if u in delay_owner and u not in explicit_targets:
            continue
        st = dict(state_in[u])
        for opc, omn, bmn in ops:
            if omn.startswith("extsb "):
                reg = omn.split()[1]
                src = st.get(reg, "DATA")
                if src != "CONST" and opc not in seen_hits:
                    if not is_sign_irrelevant_use(by_pc, opc, reg, bmn):
                        seen_hits.add(opc)
                        hits.append((opc, omn, src))
            st = transfer(st, [(opc, omn, bmn)])
    return hits


def check_c_source(src: str, addr: int, end_limit: int, func_addrs: set, rom: bytes):
    """Return list of error strings for one C source file."""
    sites = find_sign_sensitive_extsb(addr, end_limit, func_addrs, rom)
    if not sites:
        return []
    clean = mask_comments(src)
    errors = []
    has_signed = bool(SIGNED_CHAR_RE.search(clean))
    bad_casts = list(PLAIN_CHAR_SIGN_CAST_RE.finditer(clean))
    if not has_signed:
        sdesc = "; ".join(f"0x{pc:08x}:{mn}<-{src_d}" for pc, mn, src_d in sites[:3])
        errors.append(
            f"stock has {len(sites)} sign-sensitive data extsb ({sdesc}) "
            f"but C source has no `signed char` / `int8_t` (build uses -funsigned-char)"
        )
    elif bad_casts:
        sdesc = "; ".join(f"0x{pc:08x}:{mn}" for pc, mn, _ in sites[:3])
        ex = ", ".join(m.group(0).strip() for m in bad_casts[:2])
        errors.append(
            f"stock has sign-sensitive data extsb ({sdesc}) "
            f"and C source still has plain-char sign conversion: {ex}"
        )
    return errors


def load_funcs(src_dir: str, rom_len: int):
    funcs = []
    for root, _, files in os.walk(src_dir):
        for fn in files:
            if not fn.endswith(".c"):
                continue
            p = os.path.join(root, fn)
            with open(p, "r", encoding="utf-8", errors="replace") as f:
                txt = f.read()
            m = HEADER_RE.search(txt)
            if not m:
                continue
            addr = int(m.group(2), 16)
            if ROM_BASE <= addr < ROM_BASE + rom_len:
                funcs.append((addr, m.group(1), p, txt))
    funcs.sort()
    return funcs


def run_self_test(rom: bytes) -> int:
    frdis.FW = rom
    frdis.BASE = ROM_BASE
    func_addrs = {0x1046b25a, 0x1046b2c0, 0x10443720, 0x10443760}
    tests = [
        ("extract_status_bitfield BAD", KNOWN_BAD_EXTRACT_STATUS, 0x1046b25a, 0x1046b2c0, True),
        ("extract_status_bitfield GOOD", KNOWN_GOOD_EXTRACT_STATUS, 0x1046b25a, 0x1046b2c0, False),
        ("clamp_and_write_byte_field BAD", KNOWN_BAD_CLAMP, 0x10443720, 0x10443760, True),
        ("clamp_and_write_byte_field GOOD", KNOWN_GOOD_CLAMP, 0x10443720, 0x10443760, False),
    ]
    ok = True
    for label, src, addr, end, expect_fail in tests:
        errs = check_c_source(src, addr, end, func_addrs, rom)
        got_fail = bool(errs)
        if got_fail != expect_fail:
            print(f"SELF-TEST FAIL [{label}]: expect_fail={expect_fail} got={errs}")
            ok = False
        else:
            print(f"SELF-TEST PASS [{label}]: fail={got_fail}")
    return 0 if ok else 1


def main() -> int:
    ap = argparse.ArgumentParser(description="Check -funsigned-char vs stock sign-sensitive extsb")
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

    checked = 0
    failures = []
    for i, (addr, name, path, txt) in enumerate(funcs):
        end_addr = funcs[i + 1][0] if i + 1 < len(funcs) else ROM_BASE + len(rom)
        off0 = addr - ROM_BASE
        off1 = min(end_addr - ROM_BASE, off0 + 0x8000)
        if b"\x97" not in rom[off0:off1]:
            continue
        checked += 1
        errs = check_c_source(txt, addr, min(end_addr, addr + 0x8000), func_addrs, rom)
        for e in errs:
            rel = os.path.relpath(path, REPO_ROOT)
            failures.append((rel, name, addr, e))

    if failures:
        print(f"FAIL: {len(failures)} -funsigned-char signedness mismatch(es) (scanned {len(funcs)} ROM funcs):")
        for rel, name, addr, e in failures:
            print(f"  {rel} ({name} @ 0x{addr:08x}): {e}")
        return 1

    print(f"PASS: 0 -funsigned-char signedness mismatches across {len(funcs)} ROM funcs ({checked} with 0x97 bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
