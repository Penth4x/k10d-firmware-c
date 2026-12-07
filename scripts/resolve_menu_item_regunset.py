#!/usr/bin/env python3
"""resolve_menu_item_regunset.py — analyze and (with --apply) rewrite
menu_item_register(..., __frv_reg_unset(N)) call sites from stock disassembly.

Design rules (conservative, zero-guesswork):
1. Strip C comments before scanning calls so header comments never skew call counts.
2. Require exact call-count match between C calls to menu_item_register and stock
   calls to 0x10491efc, AND verify monotone anchor order: every already-resolved
   literal 2nd arg in C must match the corresponding stock call's constant r5 in the
   exact same order. If any anchor disagrees (e.g. inverted if/else branches like
   poll_display_state_and_dispatch.c), the file is marked ORDER_MISMATCH and NOT
   blindly index-matched.
3. For each aligned __frv_reg_unset(5) call site, inspect the stock CFG of the
   caller (via frdis) to classify r5 at the call:
     - DIRECT_CONST       : single immediate ldi #K, r5 before the call (no other reaching def)
     - STACK_CONST        : ld @(r14, -N), r5 whose stack slot has a single constant store
     - CONST_PLUS_PARAM   : ldi #K, r5 + addn rP, r5 where rP is an unmodified incoming param
     - MOV_SINGLE_CONST   : mov rX, r5 where rX has a single constant reaching def
     - BRANCH_CONST       : mov rX, r5 where rX has >=2 constant reaching defs across branches
                            (Ghidra dead-code-eliminated the per-branch assignments when
                            menu_item_register was 1-arg -> needs branch restoration / redecomp)
     - RETVAL_CALL        : mov rX, r5 where rX holds a preceding call's return value (r4)
     - CONST_PLUS_VAR     : ldi #K, r5 + addn rX, r5 where rX is a loop/computed register
     - MEM_LOAD           : ld @(r13, rX), r5 (struct field or ROM table load)
     - OTHER              : anything else (reported with stock instruction)
4. Cross-check against a stock .etr trace (--trace <path>): for every executed call
   site, verify that the recovered constant (or branch-constant set) contains every
   r5 actually observed in stock execution.
5. With --apply: ONLY rewrites sites that are 100% determined single-expression
   substitutions (DIRECT_CONST, STACK_CONST, CONST_PLUS_PARAM, MOV_SINGLE_CONST)
   whose file passes anchor verification and (when executed) stock trace cross-check.
"""
import bisect, glob, os, re, struct, sys
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import etr
from c_args import split_args

MENU_ITEM_REG_VA = 0x10491efc
DEFAULT_ROM = "/home/memorai/k10d-re/FWDC162B.BIN"
DEFAULT_TRACE = "/home/memorai/k10d-re/traces/harness_stock_196cdbb317.etr"
DEFAULT_ARITY = "/home/memorai/k10d-re/traces/harness_stock_196cdbb317.arity"


def strip_comments(s):
    return re.sub(r"/\*.*?\*/", lambda m: " " * len(m.group(0)), s, flags=re.S)


def parse_c_params(src_nocomment, fn_name):
    m = re.search(r"\b" + re.escape(fn_name) + r"\s*\(([^)]*)\)\s*\{", src_nocomment, flags=re.S)
    if not m:
        return []
    raw = m.group(1).strip()
    if raw in ("", "void"):
        return []
    out = []
    for p in split_args(raw):
        nm = re.search(r"([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?$", p.strip())
        out.append(nm.group(1) if nm else None)
    return out


def find_c_calls(src_nocomment):
    """Return list of (call_start, arg2_start, arg2_end, arg2_text, line_no) for menu_item_register(...)."""
    out = []
    for m in re.finditer(r"\bmenu_item_register\s*\(", src_nocomment):
        i = m.end()
        d = 1
        comma_pos = None
        while i < len(src_nocomment) and d > 0:
            ch = src_nocomment[i]
            if ch == "(":
                d += 1
            elif ch == ")":
                d -= 1
            elif ch == "," and d == 1 and comma_pos is None:
                comma_pos = i
            i += 1
        if d != 0 or comma_pos is None:
            continue
        a2_start = comma_pos + 1
        a2_end = i - 1
        while a2_start < a2_end and src_nocomment[a2_start].isspace():
            a2_start += 1
        while a2_end > a2_start and src_nocomment[a2_end - 1].isspace():
            a2_end -= 1
        ln = src_nocomment[:m.start()].count("\n") + 1
        out.append((m.start(), a2_start, a2_end, src_nocomment[a2_start:a2_end], ln))
    return out


def disasm_fn(va, end_va, rom_len):
    insns = []
    pc = va
    while pc < end_va and (pc - 0x10000000) + 2 <= rom_len:
        t, sz = frdis.dis1(pc)
        insns.append((pc, t, sz))
        pc += sz
    return insns


def parse_imm(s):
    m = re.match(r"ldi:(?:32|20|8)\s+#(-?0x[0-9a-fA-F]+|-?\d+),r(\d+)$", s)
    if not m:
        return None
    val = int(m.group(1), 0) & 0xffffffff
    return val, int(m.group(2))


def find_stock_calls(insns):
    """Return list of (call_idx, call_pc, ret_pc) for calls to 0x10491efc."""
    out = []
    for k, (pc, t, sz) in enumerate(insns):
        if "0x10491efc" in t and "ldi:32" in t:
            mreg = re.search(r",r(\d+)$", t)
            if not mreg:
                continue
            treg = mreg.group(1)
            for kk in range(k + 1, min(k + 8, len(insns))):
                ct = insns[kk][1]
                if re.match(rf"call(?::d)?\s+@r{treg}\b", ct):
                    ret_pc = insns[kk][0] + insns[kk][2] + (insns[kk + 1][2] if ":d" in ct and kk + 1 < len(insns) else 0)
                    out.append((kk, insns[kk][0], ret_pc))
                    break
                if ct.startswith(("call", "ret", "jmp")):
                    break
    return out


def build_cfg(insns):
    """Build basic-instruction predecessor map (handling FR delay slots cleanly)."""
    pc_to_idx = {pc: i for i, (pc, _, _) in enumerate(insns)}
    preds = defaultdict(set)
    for i, (pc, t, sz) in enumerate(insns):
        kind, tgt, delayed, _ = frdis.flow(pc)
        if kind == "other":
            if i + 1 < len(insns):
                preds[i + 1].add(i)
        elif kind in ("call", "callr"):
            # call returns to instruction after delay slot (if delayed) or next
            nxt = i + 2 if delayed else i + 1
            if delayed and i + 1 < len(insns):
                preds[i + 1].add(i)
                if nxt < len(insns):
                    preds[nxt].add(i + 1)
            elif nxt < len(insns):
                preds[nxt].add(i)
        elif kind == "bra":
            if delayed and i + 1 < len(insns):
                preds[i + 1].add(i)
                if tgt in pc_to_idx:
                    preds[pc_to_idx[tgt]].add(i + 1)
            elif tgt in pc_to_idx:
                preds[pc_to_idx[tgt]].add(i)
        elif kind == "bcc":
            if delayed and i + 1 < len(insns):
                preds[i + 1].add(i)
                if i + 2 < len(insns):
                    preds[i + 2].add(i + 1)
                if tgt in pc_to_idx:
                    preds[pc_to_idx[tgt]].add(i + 1)
            else:
                if i + 1 < len(insns):
                    preds[i + 1].add(i)
                if tgt in pc_to_idx:
                    preds[pc_to_idx[tgt]].add(i)
        elif kind in ("ret", "jmp"):
            if delayed and i + 1 < len(insns):
                preds[i + 1].add(i)
    # Note: jump tables (jmp @rX) won't have explicit edges from jmp, so we also inspect
    # all writers in the function when CFG predecessors stop at a switch target.
    return pc_to_idx, preds


def writes_reg(mnem, reg):
    """Return True if FR instruction mnem writes register r<reg>."""
    r = f"r{reg}"
    # Most FR instructions have destination as last operand `,rN`
    if re.search(rf",{r}\b$", mnem):
        # Exclude stores `st rN,@...`, `cmp rX,rN`, `btst`
        if mnem.startswith(("st ", "sth ", "stb ", "cmp", "btst", "tst")):
            return False
        return True
    if mnem.startswith(("extsb ", "extub ", "extsh ", "extuh ")) and mnem.endswith(f" {r}"):
        return True
    if mnem.startswith("ldm"):
        return False
    return False


def reaching_defs_of_reg(insns, preds, start_idx, reg, stop_at_calls=False):
    """Backward BFS from start_idx to collect all instructions writing r<reg>."""
    visited = set()
    stack = list(preds[start_idx])
    defs = []
    hits_entry = False
    while stack:
        idx = stack.pop()
        if idx in visited:
            continue
        visited.add(idx)
        pc, t, _ = insns[idx]
        # Skip delay-slot clobber of r4..r7 from a prior call if stop_at_calls
        if writes_reg(t, reg):
            defs.append((idx, pc, t))
            continue
        if stop_at_calls and t.startswith("call") and reg in (0, 1, 2, 3, 4, 5, 6, 7, 12, 13):
            defs.append((idx, pc, f"CLOBBER_BY_CALL:{t}"))
            continue
        if idx == 0:
            hits_entry = True
            continue
        if not preds[idx]:
            # Unconnected jump-table target or entry
            hits_entry = True
            continue
        for p in preds[idx]:
            if p not in visited:
                stack.append(p)
    return defs, hits_entry


def trace_incoming_param(insns, reg):
    """Check if callee-saved reg (r8..r11) is copied from an incoming param r4..r7 in prologue
    and never overwritten elsewhere in the function."""
    # Look in first 12 insns for `mov r(4|5|6|7),r<reg>`
    src_param = None
    for idx in range(min(14, len(insns))):
        t = insns[idx][1]
        m = re.match(rf"mov r([4567]),r{reg}$", t)
        if m:
            src_param = int(m.group(1)) - 4  # 0-based param index
            init_idx = idx
            break
    if src_param is None:
        return None
    # Verify no other instruction after init_idx writes r<reg>
    for idx in range(init_idx + 1, len(insns)):
        if writes_reg(insns[idx][1], reg):
            return None
    return src_param


def classify_site(insns, preds, call_idx, c_params):
    """Classify r5 at stock call_idx.
    Returns (category, expr_or_None, detail_dict)."""
    pc, ct, _ = insns[call_idx]
    # Effective point where r5 is read: if call:d delay slot writes r5, that's the def;
    # otherwise search predecessors of call_idx itself (NOT call_idx+1, which would hit call_idx!).
    dslot_idx = call_idx + 1 if (":d" in ct and call_idx + 1 < len(insns)) else None

    r5_defs = []
    if dslot_idx is not None and writes_reg(insns[dslot_idx][1], 5):
        r5_defs = [(dslot_idx, insns[dslot_idx][0], insns[dslot_idx][1])]
        hits_entry = False
    else:
        r5_defs, hits_entry = reaching_defs_of_reg(insns, preds, call_idx, 5, stop_at_calls=True)

    if len(r5_defs) != 1 or hits_entry:
        # Check if ALL reaching defs are immediate constants (e.g. merged call tail)
        imms = []
        ok_all_imm = bool(r5_defs) and not hits_entry
        for _, _, dt in r5_defs:
            pi = parse_imm(dt)
            if pi:
                imms.append(pi[0])
            else:
                ok_all_imm = False
        if ok_all_imm and len(set(imms)) == 1:
            return ("DIRECT_CONST", f"0x{imms[0]:x}", {"vals": [imms[0]], "r5w": r5_defs[0][2]})
        if ok_all_imm and len(set(imms)) > 1:
            return ("BRANCH_CONST", None, {"vals": sorted(set(imms)), "r5w": "multi-ldi"})
        return ("OTHER", None, {"r5w": [d[2] for d in r5_defs], "entry": hits_entry})

    d_idx, d_pc, d_t = r5_defs[0]

    # Case 1: direct immediate `ldi:* #K, r5`
    pi = parse_imm(d_t)
    if pi:
        return ("DIRECT_CONST", f"0x{pi[0]:x}", {"vals": [pi[0]], "r5w": d_t})

    # Case 2: `ld @(r14, -N), r5` (stack local initialized to constant)
    mstk = re.match(r"ld @\(r14,(-\d+)\),r5$", d_t)
    if mstk:
        off = mstk.group(1)
        # Find ALL stores to @(r14, off) in this function
        stores = []
        for idx, (spc, st, _) in enumerate(insns):
            ms = re.match(rf"st r(\d+),@\(r14,{re.escape(off)}\)$", st)
            if ms:
                sreg = int(ms.group(1))
                # trace immediate loaded into sreg immediately before
                sdefs, sentry = reaching_defs_of_reg(insns, preds, idx, sreg, stop_at_calls=True)
                stores.append((idx, spc, sreg, sdefs, sentry))
        if len(stores) == 1 and len(stores[0][3]) == 1 and not stores[0][4]:
            pi2 = parse_imm(stores[0][3][0][2])
            if pi2:
                return ("STACK_CONST", f"0x{pi2[0]:x}", {"vals": [pi2[0]], "r5w": d_t})
        return ("STACK_VAR", None, {"r5w": d_t, "n_stores": len(stores)})

    # Case 3: `addn rX, r5` (base + offset)
    madd = re.match(r"addn r(\d+),r5$", d_t)
    if madd:
        oreg = int(madd.group(1))
        # Find base in r5 before addn
        bdefs, bentry = reaching_defs_of_reg(insns, preds, d_idx, 5, stop_at_calls=True)
        if len(bdefs) == 1 and not bentry:
            pi_base = parse_imm(bdefs[0][2])
            if pi_base:
                base_val = pi_base[0]
                # Check if oreg is an incoming parameter (or copied from one)
                pidx = None
                if oreg in (4, 5, 6, 7):
                    # check unmodified since entry
                    odefs, oentry = reaching_defs_of_reg(insns, preds, d_idx, oreg, stop_at_calls=True)
                    if not odefs and oentry:
                        pidx = oreg - 4
                elif oreg in (8, 9, 10, 11):
                    pidx = trace_incoming_param(insns, oreg)
                if pidx is not None and pidx < len(c_params) and c_params[pidx]:
                    return ("CONST_PLUS_PARAM", f"0x{base_val:x} + (uint32_t){c_params[pidx]}",
                            {"base": base_val, "param": c_params[pidx], "r5w": d_t})
                return ("CONST_PLUS_VAR", None, {"base": base_val, "oreg": f"r{oreg}", "r5w": d_t})
        return ("CONST_PLUS_VAR", None, {"r5w": d_t})

    # Case 4: `mov rX, r5`
    mmov = re.match(r"mov r(\d+),r5$", d_t)
    if mmov:
        sreg = int(mmov.group(1))
        # Also check ALL writes to sreg in the function (needed when switch jump tables
        # disconnect CFG predecessors!)
        all_sreg_writes = [(i, p, t) for i, (p, t, _) in enumerate(insns) if i < d_idx and writes_reg(t, sreg)]
        sdefs, sentry = reaching_defs_of_reg(insns, preds, d_idx, sreg, stop_at_calls=(sreg < 8))

        # Check if sreg is a pure incoming param
        pidx = trace_incoming_param(insns, sreg) if sreg in (8, 9, 10, 11) else None
        if pidx is not None and pidx < len(c_params) and c_params[pidx]:
            return ("MOV_PARAM", f"(uint32_t){c_params[pidx]}", {"param": c_params[pidx], "r5w": d_t})

        # Check if all writes to sreg before d_idx are constants or mov r4, rX (call retval)
        # Use union of CFG reaching defs + any jump-table disconnected writes if sentry
        cand_defs = all_sreg_writes if sentry else sdefs
        imms = []
        has_retval = False
        other_defs = []
        for idx2, pc2, t2 in cand_defs:
            pi2 = parse_imm(t2)
            if pi2:
                imms.append(pi2[0])
            elif t2 == f"mov r4,r{sreg}":
                has_retval = True
            else:
                other_defs.append(t2)

        nonzero_imms = sorted(set(v for v in imms if v != 0))
        all_imms = sorted(set(imms))
        if not other_defs and not has_retval and nonzero_imms:
            if len(all_imms) == 1:
                return ("MOV_SINGLE_CONST", f"0x{all_imms[0]:x}", {"vals": all_imms, "r5w": d_t})
            else:
                return ("BRANCH_CONST", None, {"vals": nonzero_imms, "has_zero": 0 in all_imms, "sreg": f"r{sreg}", "r5w": d_t})
        if has_retval and not other_defs:
            return ("RETVAL_CALL", None, {"sreg": f"r{sreg}", "r5w": d_t, "imms": nonzero_imms})
        return ("MOV_OTHER", None, {"sreg": f"r{sreg}", "r5w": d_t, "defs": [x[2] for x in cand_defs[:6]]})

    # Case 5: `ld @(r13, rX), r5` or other memory load
    if d_t.startswith("ld"):
        return ("MEM_LOAD", None, {"r5w": d_t})

    return ("OTHER", None, {"r5w": d_t})


def load_stock_trace_r5(trace_path, fn_vas_sorted, fn_names):
    """Scan ETR1 trace for all CALLs to 0x10491efc -> map ret_pc -> sorted set of observed r5."""
    data = open(trace_path, "rb").read()
    n = len(data)
    i = 4
    u = struct.unpack_from
    LEN = etr.LEN
    by_ret = defaultdict(set)
    while i < n:
        t = data[i]
        L = LEN.get(t)
        if L is None or i + L > n:
            break
        if t == 0x20:
            tg = u("<I", data, i + 1)[0]
            if tg == MENU_ITEM_REG_VA:
                _, rt, r4, r5, r6, r7 = u("<6I", data, i + 1)
                by_ret[rt].add(r5)
        i += L
    return by_ret


def main():
    apply_mode = "--apply" in sys.argv
    no_trace = "--no-trace" in sys.argv
    rom_len = os.path.getsize(DEFAULT_ROM)

    executed = set()
    if os.path.exists(DEFAULT_ARITY):
        for l in open(DEFAULT_ARITY):
            executed.add(int(l.split()[0], 16))

    entries = []
    for p in sorted(glob.glob(os.path.join(ROOT, "cpu", "src", "*", "*.c"))):
        head = open(p, encoding="latin-1").read(450)
        m = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", head)
        if m:
            entries.append((int(m.group(2), 16), m.group(1), p))
    entries.sort()
    vas = [x[0] for x in entries]
    nms = [x[1] for x in entries]
    end_va = {
        entries[i][0]: min(entries[i + 1][0] if i + 1 < len(entries) else entries[i][0] + 0x2000,
                           entries[i][0] + 0x4000)
        for i in range(len(entries))
    }

    trace_r5 = {}
    if not no_trace and os.path.exists(DEFAULT_TRACE):
        trace_r5 = load_stock_trace_r5(DEFAULT_TRACE, vas, nms)

    counts = Counter()
    exec_counts = Counter()
    rewritable_sites = []
    unresolved_sites = []
    trace_checks = []
    files_to_edit = defaultdict(list)  # path -> [(a2_start, a2_end, new_expr, info)]

    AUTO_CATS = {"DIRECT_CONST", "STACK_CONST", "CONST_PLUS_PARAM", "MOV_SINGLE_CONST", "MOV_PARAM"}

    for va, name, p in entries:
        raw = open(p, encoding="latin-1").read()
        if "menu_item_register" not in raw or "__frv_reg_unset(" not in raw:
            continue
        rel = os.path.relpath(p, ROOT)
        src_nc = strip_comments(raw)
        c_calls = find_c_calls(src_nc)
        unset_idxs = [idx for idx, c in enumerate(c_calls) if "__frv_reg_unset(" in c[3]]
        if not unset_idxs:
            continue
        is_ex = va in executed

        insns = disasm_fn(va, end_va[va], rom_len)
        s_calls = find_stock_calls(insns)
        if len(c_calls) != len(s_calls):
            for idx in unset_idxs:
                counts["COUNT_MISMATCH"] += 1
                if is_ex: exec_counts["COUNT_MISMATCH"] += 1
                unresolved_sites.append((rel, c_calls[idx][4], "COUNT_MISMATCH",
                                         f"c_calls={len(c_calls)} s_calls={len(s_calls)}", is_ex))
            continue

        _, preds = build_cfg(insns)
        c_params = parse_c_params(src_nc, name)

        # Anchor verification: every already-resolved constant literal in C must match
        # the stock call at the SAME index (catches inverted branches like poll_display_state_and_dispatch!)
        anchor_ok = True
        anchor_mismatches = []
        site_results = []
        for idx, (cstart, a2s, a2e, a2txt, ln) in enumerate(c_calls):
            cidx, cpc, ret_pc = s_calls[idx]
            cat, expr, info = classify_site(insns, preds, cidx, c_params)
            site_results.append((idx, a2s, a2e, a2txt, ln, cpc, ret_pc, cat, expr, info))
            if "__frv_reg_unset(" not in a2txt:
                mhex = re.fullmatch(r"(?:\([^)]+\))?\s*(0x[0-9a-fA-F]+|\d+)[uU]?", a2txt)
                if mhex:
                    c_val = int(mhex.group(1), 0) & 0xffffffff
                    s_vals = info.get("vals")
                    if s_vals is not None and c_val not in s_vals:
                        anchor_ok = False
                        anchor_mismatches.append((ln, f"C=0x{c_val:x}", f"S={[hex(v) for v in s_vals]}"))

        if not anchor_ok:
            for idx in unset_idxs:
                counts["ORDER_MISMATCH"] += 1
                if is_ex: exec_counts["ORDER_MISMATCH"] += 1
                unresolved_sites.append((rel, c_calls[idx][4], "ORDER_MISMATCH",
                                         f"anchors={anchor_mismatches[:3]}", is_ex))
            continue

        for idx, a2s, a2e, a2txt, ln, cpc, ret_pc, cat, expr, info in site_results:
            if "__frv_reg_unset(" not in a2txt:
                continue
            # Only handle __frv_reg_unset(5)
            if "__frv_reg_unset(5)" not in a2txt:
                counts["NON_R5_UNSET"] += 1
                if is_ex: exec_counts["NON_R5_UNSET"] += 1
                unresolved_sites.append((rel, ln, "NON_R5_UNSET", a2txt, is_ex))
                continue

            # Cross-check against stock trace if this exact call site executed
            obs_r5 = trace_r5.get(ret_pc)
            if obs_r5 is not None:
                s_vals = set(info.get("vals") or [])
                if cat in ("DIRECT_CONST", "STACK_CONST", "MOV_SINGLE_CONST"):
                    ok_tr = obs_r5 <= s_vals
                elif cat == "BRANCH_CONST":
                    ok_tr = obs_r5 <= s_vals
                else:
                    ok_tr = None  # dynamic (param/retval/mem)
                trace_checks.append((rel, ln, cpc, cat, sorted(hex(x) for x in obs_r5),
                                     sorted(hex(x) for x in s_vals), ok_tr))
                if ok_tr is False:
                    counts["TRACE_MISMATCH"] += 1
                    if is_ex: exec_counts["TRACE_MISMATCH"] += 1
                    unresolved_sites.append((rel, ln, "TRACE_MISMATCH",
                                             f"obs={[hex(x) for x in obs_r5]} vs static={[hex(x) for x in s_vals]}", is_ex))
                    continue

            counts[cat] += 1
            if is_ex: exec_counts[cat] += 1

            if cat in AUTO_CATS and expr is not None:
                rewritable_sites.append((rel, ln, cpc, cat, expr, is_ex))
                files_to_edit[p].append((a2s, a2e, expr, ln, cat))
            else:
                unresolved_sites.append((rel, ln, cat, str(info), is_ex))

    total = sum(counts.values())
    total_auto = len(rewritable_sites)
    print(f"=== M2 menu_item_register(..., __frv_reg_unset) DRY-RUN CENSUS ({'APPLY' if apply_mode else 'DRY-RUN'}) ===")
    print(f"Total sites analyzed: {total}  |  Auto-rewritable (single-expr): {total_auto} across {len(files_to_edit)} files  |  Unresolved: {len(unresolved_sites)}")
    print("\nBreakdown by category (all / executed in first_boot):")
    for cat, cnt in counts.most_common():
        tag = "AUTO" if cat in AUTO_CATS else "MANUAL"
        print(f"  [{tag:6s}] {cat:20s}: {cnt:4d}  (executed: {exec_counts.get(cat, 0):2d})")

    print(f"\nStock trace cross-checks ({len(trace_checks)} executed call sites observed in ETR):")
    mism = [x for x in trace_checks if x[6] is False]
    ver = [x for x in trace_checks if x[6] is True]
    dyn = [x for x in trace_checks if x[6] is None]
    print(f"  VERIFIED_MATCH={len(ver)}  DYNAMIC(retval/var)={len(dyn)}  MISMATCH={len(mism)}")
    for x in trace_checks:
        st = "MATCH" if x[6] is True else ("MISMATCH!" if x[6] is False else "DYNAMIC")
        print(f"    [{st:8s}] {x[0]}:{x[1]} @0x{x[2]:08x} {x[3]:15s} trace_r5={x[4]} static={x[5][:6]}")

    print(f"\nExecuted unresolved sites ({sum(1 for x in unresolved_sites if x[4])}):")
    for x in unresolved_sites:
        if x[4]:
            print(f"  [EXEC] {x[0]}:{x[1]}  {x[2]:16s}  {x[3][:110]}")

    if apply_mode:
        n_files = 0
        n_sites = 0
        for p, edits in sorted(files_to_edit.items()):
            txt = open(p, encoding="latin-1").read()
            for a2s, a2e, expr, ln, cat in sorted(edits, key=lambda e: -e[0]):
                assert "__frv_reg_unset(5)" in txt[a2s:a2e], f"mismatch in {p}:{ln}"
                txt = txt[:a2s] + expr + txt[a2e:]
                n_sites += 1
            open(p, "w", encoding="latin-1").write(txt)
            n_files += 1
        print(f"\nAPPLIED: rewrote {n_sites} sites across {n_files} files.")


if __name__ == "__main__":
    main()
