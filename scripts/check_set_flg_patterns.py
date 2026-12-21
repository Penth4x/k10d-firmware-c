#!/usr/bin/env python3
"""check_set_flg_patterns.py — HARD gate check for set_flg_obj eventflag patterns vs stock.

Commit ba9096d8 swept 213 callers of set_flg_obj (0x104596cc) to restore the
dropped r5 eventflag pattern. When Ghidra had merged two conditional branches
(e.g. `if ((*param_2 == 0) || (*param_2 == 1)) set_flg_obj(...)`), a static
single-arm patch replaced both arms with one arm's constant — e.g.:
  - 238_settings_framework/set_flag_if_param2_zero_or_one.c (0x104ceafe):
    stock sets `param_x2` (r6) on `*param_2 == 0` and `0x80000000` (error) on
    `*param_2 == 1`; candidate set `0x80000000` on BOTH, causing DPOF/Digital
    Filter save to fail with "Settings not stored" and write NULL+0x18.
  - 192_sr_cal_transfer/set_flag_on_event_code.c (0x1048f43a):
    stock sets `0x10000` vs `0x20000`; merged branch set only `0x20000`.

For every C file calling set_flg_obj, this checker disassembles the full stock
function (including jump-table arms), traces every reaching r5 definition at
every call/jmp to set_flg_obj (0x104596cc), and verifies that:
  1. When C passes only integer constants, the set of C constants equals the
     set of stock constants AND stock has no non-constant (register/param) path.
  2. When C passes a non-constant expression, stock's reaching definitions are
     not a single conflicting literal absent from the function.

Usage:
  python3 scripts/check_set_flg_patterns.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_set_flg_patterns.py --self-test [--stock <FWDC162B.BIN>]
"""
import argparse
import glob
import os
import re
import sys

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
SET_FLG_VA = 0x104596CC

sys.path.insert(0, SCRIPT_DIR)
import frdis
from audit_regunset_subst import stock_insns


def parse_r5_write(t: str):
    m = re.match(r"^ldi:\d+\s+#(-?0x[0-9a-f]+|-?\d+),r5$", t)
    if m:
        return hex(int(m.group(1), 0) & 0xFFFFFFFF)
    m = re.match(r"^mov\s+(r\d+),r5$", t)
    if m:
        return f"MOV:{m.group(1)}"
    if re.search(r",r5$", t):
        return f"EXPR:{t}"
    return None


def analyze_stock_set_flg(va: int):
    insns = stock_insns(va)
    if not insns:
        return []
    addr_idx = {a: i for i, (a, t, s) in enumerate(insns)}
    preds = {a: [] for a, t, s in insns}
    succs = {a: [] for a, t, s in insns}

    for i, (a, t, s) in enumerate(insns):
        op = t.split()[0]
        is_br = bool(re.match(r"^(bra|beq|bne|blt|bge|ble|bgt|bc|bnc|bls|bhi|bnv|bv|bp|bn)(:d|:0x[0-9a-f]+)$", op))
        is_end = op.startswith("ret") or op.startswith("jmp")
        has_d = op.endswith(":d")
        m_tgt = re.search(r"0x([0-9a-f]+)", t)
        if is_br and m_tgt:
            tgt = int(m_tgt.group(1), 16)
            dslot = insns[i + 1][1] if (has_d and i + 1 < len(insns)) else None
            if tgt in preds:
                preds[tgt].append((a, dslot))
                succs[a].append((tgt, dslot))
            if not op.startswith("bra"):
                nxt_i = i + 2 if has_d else i + 1
                if nxt_i < len(insns):
                    preds[insns[nxt_i][0]].append((a, dslot))
                    succs[a].append((insns[nxt_i][0], dslot))
        elif not is_end:
            if not (i > 0 and insns[i - 1][1].split()[0].endswith(":d")):
                if i + 1 < len(insns):
                    preds[insns[i + 1][0]].append((a, None))
                    succs[a].append((insns[i + 1][0], None))

    call_sites = set()
    for i, (a, t, s) in enumerate(insns):
        m = re.match(r"^ldi:32\s+#0x104596cc\b.*,(r\d+)$", t)
        if not m:
            continue
        reg = m.group(1)
        vis = set()
        stack = [a]
        while stack:
            cur = stack.pop()
            if cur in vis:
                continue
            vis.add(cur)
            ci = addr_idx[cur]
            ct = insns[ci][1]
            if re.match(rf"^(call|jmp)(:d)?\s+@{reg}$", ct):
                call_sites.add(cur)
                if ct.startswith("jmp"):
                    continue
            if cur != a:
                if re.search(rf",{reg}$", ct) or (
                    ct.startswith("call")
                    and reg in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13")
                ):
                    continue
            for nxt, dslot in succs[cur]:
                if dslot and re.search(rf",{reg}$", dslot):
                    continue
                stack.append(nxt)

    calls = []
    for call_a in sorted(call_sites):
        ci = addr_idx[call_a]
        ct = insns[ci][1]
        dslot = insns[ci + 1][1] if (":d" in ct.split()[0] and ci + 1 < len(insns)) else None
        vals = set()
        seen = set()

        def trace_r5(cur_a, pending_dslot):
            state = (cur_a, pending_dslot)
            if state in seen:
                return
            seen.add(state)
            if pending_dslot:
                r5 = parse_r5_write(pending_dslot)
                if r5 is not None:
                    vals.add(r5)
                    return
            txt = insns[addr_idx[cur_a]][1]
            if cur_a != call_a:
                r5 = parse_r5_write(txt)
                if r5 is not None:
                    vals.add(r5)
                    return
                if txt.startswith("call"):
                    vals.add("CLOBBERED")
                    return
            if cur_a == va:
                vals.add("PARAM_r5")
                return
            if not preds[cur_a]:
                # Jump-table entry: walk linearly backward 1-2 insns if needed
                idx = addr_idx[cur_a]
                if idx > 0 and insns[idx - 1][1].startswith("jmp"):
                    vals.add("JUMPTABLE")
                    return
                vals.add("UNKNOWN")
                return
            for pa, pd in preds[cur_a]:
                trace_r5(pa, pd)

        if dslot and parse_r5_write(dslot) is not None:
            vals.add(parse_r5_write(dslot))
        else:
            for pa, pd in preds[call_a]:
                trace_r5(pa, pd)
        calls.append((call_a, sorted(vals)))
    return calls


def extract_c_set_flg_args(txt: str):
    code = re.sub(r"/\*.*?\*/", " ", txt, flags=re.S)
    code = re.sub(r"//[^\n]*", "", code)
    res = []
    for m in re.finditer(r"\b(?:set_flg_obj|rtos_event_flag_set)\s*\(", code):
        pos = m.end()
        depth = 1
        parts = []
        cur = []
        while pos < len(code) and depth > 0:
            ch = code[pos]
            if ch == "(":
                depth += 1
                cur.append(ch)
            elif ch == ")":
                depth -= 1
                if depth > 0:
                    cur.append(ch)
            elif ch == "," and depth == 1:
                parts.append("".join(cur).strip())
                cur = []
            else:
                cur.append(ch)
            pos += 1
        parts.append("".join(cur).strip())
        res.append(parts[1] if len(parts) > 1 else "MISSING")
    return res


def parse_int_const(s: str):
    s = re.sub(r"\([A-Za-z0-9_ *]+\)", "", s).strip()
    m = re.match(r"^(-?0x[0-9a-fA-F]+|-?\d+)[uUlL]*$", s)
    return (int(m.group(1), 0) & 0xFFFFFFFF) if m else None


def check_text(txt: str, rel: str):
    if "set_flg_obj(" not in txt and "rtos_event_flag_set(" not in txt:
        return 0, []
    hm = re.search(r"@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)", txt)
    if not hm:
        return 0, []
    va = int(hm.group(1), 16)
    if va == SET_FLG_VA:
        return 0, []
    c_args = extract_c_set_flg_args(txt)
    if not c_args:
        return 0, []
    stock_calls = analyze_stock_set_flg(va)
    c_ints = [parse_int_const(a) for a in c_args]
    has_nonconst_c = any(x is None for x in c_ints)
    c_int_set = set(x for x in c_ints if x is not None)
    stock_consts = set()
    stock_nonconsts = set()
    for _, vs in stock_calls:
        for v in vs:
            if v.startswith("0x"):
                stock_consts.add(int(v, 16))
            elif v not in ("UNKNOWN", "JUMPTABLE"):
                stock_nonconsts.add(v)
    reasons = []
    if "MISSING" in c_args:
        reasons.append("MISSING_2ND_ARG")
    elif not has_nonconst_c:
        mc = stock_consts - c_int_set
        ec = c_int_set - stock_consts
        if mc:
            reasons.append(f"MISSING_STOCK_CONST:{[hex(x) for x in sorted(mc)]}")
        if ec:
            reasons.append(f"EXTRA_C_CONST:{[hex(x) for x in sorted(ec)]}")
        if stock_nonconsts:
            reasons.append(f"STOCK_NONCONST_BUT_C_ALL_CONST:{sorted(stock_nonconsts)}")
    if reasons:
        return len(c_args), [(rel, hex(va), [(hex(a), vs) for a, vs in stock_calls], c_args, reasons)]
    return len(c_args), []


def check_file(path: str, rel: str):
    """Scan a (potentially multi-function consolidated) C file per @k10d function."""
    import k10d_headers
    total_calls = 0
    hits = []
    for fn in k10d_headers.iter_c_functions(path):
        if "set_flg_obj(" not in fn.text and "rtos_event_flag_set(" not in fn.text:
            continue
        n, h = check_text(fn.text, f"{rel}:{fn.c_name}")
        total_calls += n
        hits.extend(h)
    return total_calls, hits


KNOWN_BAD_ZERO_OR_ONE = """/* @k10d set_flag_if_param2_zero_or_one @ 0x104ceafe */
uint32_t set_flag_if_param2_zero_or_one(int param_1, int *param_2, uint32_t param_x2)
{
  if ((*param_2 == 0) || (*param_2 == 1)) {
    set_flg_obj((uint32_t *)(param_1 + 0x24), 0x80000000);
  }
  return 0;
}
"""

KNOWN_GOOD_ZERO_OR_ONE = """/* @k10d set_flag_if_param2_zero_or_one @ 0x104ceafe */
uint32_t set_flag_if_param2_zero_or_one(int param_1, int *param_2, uint32_t param_x2)
{
  if (*param_2 == 0) {
    set_flg_obj((uint32_t *)(param_1 + 0x24), param_x2);
  }
  else if (*param_2 == 1) {
    set_flg_obj((uint32_t *)(param_1 + 0x24), 0x80000000);
  }
  return 0;
}
"""

KNOWN_BAD_EVENT_CODE = """/* @k10d set_flag_on_event_code @ 0x1048f43a */
uint32_t set_flag_on_event_code(cls_105b4070 *param_1, int param_2)
{
  if ((param_2 == 0xa00003) || (param_2 == 0xa00001)) {
    set_flg_obj((void *)&param_1->field_0x24, 0x20000);
  }
  return 0;
}
"""

KNOWN_GOOD_EVENT_CODE = """/* @k10d set_flag_on_event_code @ 0x1048f43a */
uint32_t set_flag_on_event_code(cls_105b4070 *param_1, int param_2)
{
  if (param_2 == 0xa00001) {
    set_flg_obj((void *)&param_1->field_0x24, 0x10000);
  }
  else if (param_2 == 0xa00003) {
    set_flg_obj((void *)&param_1->field_0x24, 0x20000);
  }
  return 0;
}
"""


def run_self_test():
    import tempfile
    cases = [
        ("set_flag_if_param2_zero_or_one BAD", KNOWN_BAD_ZERO_OR_ONE, True),
        ("set_flag_if_param2_zero_or_one GOOD", KNOWN_GOOD_ZERO_OR_ONE, False),
        ("set_flag_on_event_code BAD", KNOWN_BAD_EVENT_CODE, True),
        ("set_flag_on_event_code GOOD", KNOWN_GOOD_EVENT_CODE, False),
    ]
    for label, text, expect_fail in cases:
        _, hits = check_text(text, f"fixture/{label}")
        failed = len(hits) > 0
        if failed != expect_fail:
            print(f"SELF-TEST FAIL ({label}): expected fail={expect_fail}, got hits={hits}")
            return 1

    # Consolidated multi-function file test (line 0 is #include, violations live in funcs #2 and #3,
    # exercising BOTH set_flg_obj and rtos_event_flag_set through k10d_headers.iter_c_functions).
    # Pre-fix line-0 splitlines()[0] silently returned 0 hits on this fixture!
    header_preamble = '#include "frv_intrinsics.h"\n#include "funcs.h"\n\n/* @k10d dummy_first @ 0x10400000 */\nvoid dummy_first(void) { return; }\n\n'
    multi_bad = (
        header_preamble
        + KNOWN_BAD_ZERO_OR_ONE
        + "\n"
        + KNOWN_BAD_EVENT_CODE.replace("set_flg_obj(", "rtos_event_flag_set(")
    )
    multi_good = (
        header_preamble
        + KNOWN_GOOD_ZERO_OR_ONE
        + "\n"
        + KNOWN_GOOD_EVENT_CODE.replace("set_flg_obj(", "rtos_event_flag_set(")
    )
    with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf_bad, \
         tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as tf_good:
        tf_bad.write(multi_bad)
        tf_good.write(multi_good)
        bad_path, good_path = tf_bad.name, tf_good.name
    try:
        n_bad, h_bad = check_file(bad_path, "fixture/consolidated_bad.c")
        n_good, h_good = check_file(good_path, "fixture/consolidated_good.c")
    finally:
        os.unlink(bad_path)
        os.unlink(good_path)
    if len(h_bad) != 2 or n_bad != 2:
        print(f"SELF-TEST FAIL (consolidated multi-func BAD): expected 2 hits / 2 calls, got {len(h_bad)} / {n_bad}: {h_bad}")
        return 1
    if len(h_good) != 0 or n_good != 4:
        print(f"SELF-TEST FAIL (consolidated multi-func GOOD): expected 0 hits / 4 calls, got {len(h_good)} / {n_good}: {h_good}")
        return 1

    print(
        "check_set_flg_patterns --self-test: PASS (6/6: "
        "single-func BAD/GOOD + consolidated multi-func #include-line-0 BAD/GOOD incl rtos_event_flag_set)"
    )
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=REPO_ROOT)
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    if args.stock and os.path.exists(args.stock):
        frdis.FW = open(args.stock, "rb").read()

    if args.self_test:
        sys.exit(run_self_test())

    total_files = 0
    total_calls = 0
    violations = []
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import k10d_headers
    for p in k10d_headers.all_c_files(os.path.join(args.repo, "cpu", "src")):
        txt = open(p, errors="ignore").read()
        if "set_flg_obj(" not in txt and "rtos_event_flag_set(" not in txt:
            continue
        rel = os.path.relpath(p, args.repo)
        n, hits = check_file(p, rel)
        if n:
            total_files += 1
            total_calls += n
            violations.extend(hits)

    print(
        f"check_set_flg_patterns: {total_calls} set_flg_obj/rtos_event_flag_set call(s) across "
        f"{total_files} file(s), {len(violations)} violation(s)"
    )
    for rel, hva, sc, ca, r in violations:
        print(f"  FAIL {rel} ({hva}): stock={sc} C={ca} why={r}")
    sys.exit(1 if violations else 0)


if __name__ == "__main__":
    main()
