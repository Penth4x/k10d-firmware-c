#!/usr/bin/env python3
"""check_reg_unset_subst.py — HARD gate check for bad __frv_reg_unset(4..7) -> param_K substitutions.

Historical sweeps (e.g. 5dce103a / 8873ea2e and follow-ups) replaced Ghidra's
`__frv_reg_unset(N)` call-argument placeholders with the caller's incoming
parameter `param_{N-3}` (r4..r7). That substitution is ONLY valid when stock's
machine code still holds the incoming parameter in rN at that call site (never
clobbered by an earlier call or overwritten with another value).

Caught live by runtime scenarios:
  - render_exposure_value_digits_103b27c6 (Av/USER INFO BADPC -> 0x0 crash)
  - format_and_register_menu_item_103b1ed8 (ISO rendered as "5" instead of "100")
  - 167_settings_manager DCF file lookup/delete (RAW+ shown as JPEG, delete skipped)

Algorithm:
  For every C call site in `cpu/src/` that was touched by a historical
  `__frv_reg_unset` resolution commit (or explicitly passed via `--file`) and
  passes a bare/cast `param_K` (not mutated by `param_K = ...` in the C body):
    1. Disassemble the caller in stock FWDC162B.BIN and run converged forward
       basic-block CFG dataflow on r0..r13 + frame spills (`stm0`, `st @(r14/r15)`),
       modeling delay slots, switch jump tables, and `this || (this = heap_alloc)`
       C++ constructor joins.
    2. At the matching k-th stock call to the callee, verify that argument
       register `r{4+arg_idx}` actually holds `("PARAM", K)`.
    3. If not, check whether the callee actually uses `param_{arg_idx+1}` in a
       non-varargs role (excluding `sprintf` / `console_printf` dummy padding).
       If yes, report FAIL with the exact stock producer instruction!

Usage:
  python3 scripts/check_reg_unset_subst.py [--stock <FWDC162B.BIN>]
  python3 scripts/check_reg_unset_subst.py --self-test
"""
import argparse
import os
import re
import subprocess
import sys
from collections import defaultdict

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")

sys.path.insert(0, SCRIPT_DIR)
import frdis
import k10d_headers as K
from audit_regunset_subst import calls, mask_comments, stock_calls, stock_insns

TOP = ("TOP", None)
BARE_PARAM_RE = re.compile(
    r"\(?\s*(?:\([A-Za-z0-9_ *]+\)\s*)*\(?\s*param_([1-4])\s*\)?\s*\)?"
)
VARARGS_CALLEES = frozenset({
    "format_string_to_buffer_10545140",
    "console_printf",
    "sprintf",
})

# Pre-fix snippet of render_exposure_value_digits_103b27c6 @ 0x103b27c6 (known-bad fixture)
KNOWN_BAD_RENDER_EXPOSURE = """/* @k10d render_exposure_value_digits_103b27c6 @ 0x103b27c6 */
void render_exposure_value_digits_103b27c6(int param_1,uint32_t param_2,int param_3,uint32_t param_4,char param_5)
{
  int iVar2 = lookup_shutter_speed_value(*(uint32_t *)(param_1 + 0x28),param_2);
  int iVar3 = check_buffer_size_by_type(*(uint32_t *)(param_1 + 0x28),param_2);
  int iVar8 = iVar2 % 10;
  uint uVar5 = map_mode_index_to_constant_103b2b3a((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
}
"""

KNOWN_GOOD_RENDER_EXPOSURE = """/* @k10d render_exposure_value_digits_103b27c6 @ 0x103b27c6 */
void render_exposure_value_digits_103b27c6(int param_1,uint32_t param_2,int param_3,uint32_t param_4,char param_5)
{
  int iVar2 = lookup_shutter_speed_value(*(uint32_t *)(param_1 + 0x28),param_2);
  int iVar3 = check_buffer_size_by_type(*(uint32_t *)(param_1 + 0x28),param_2);
  int iVar8 = iVar2 % 10;
  int iVar6 = 0;
  uint uVar5 = map_mode_index_to_constant_103b2b3a(param_1, iVar8, iVar6);
}
"""


def extract_sig_param_map(text: str) -> dict:
    """Map the first 4 declared C parameter names to 1-based FR60 ABI slots (r4..r7)."""
    code = mask_comments(text)
    b = code.find("{")
    if b < 0:
        return {f"param_{i}": i for i in range(1, 5)}
    sig_area = code[:b].strip()
    m = re.search(r"\(([^()]*)\)\s*$", sig_area)
    if not m:
        return {f"param_{i}": i for i in range(1, 5)}
    params = [x.strip() for x in m.group(1).split(",") if x.strip() and x.strip() != "void"]
    out = {}
    for i, prm in enumerate(params[:4]):
        id_m = re.search(r"([A-Za-z_][A-Za-z0-9_]*)\s*(?:\[[^\]]*\])?$", prm)
        if id_m:
            out[id_m.group(1)] = i + 1
    return out


def param_is_mutated_before(text: str, pname: str, pnum: int, call_offset: int) -> bool:
    code = mask_comments(text)
    b = code.find("{")
    if b < 0 or call_offset <= b:
        return False
    pre = code[b:call_offset]
    # Direct reassignment of pname (not `*pname =`, not `pname->f =`, not `param_1 = heap_alloc(...)`)
    esc = re.escape(pname)
    for m in re.finditer(rf"(?<![*\.>])\b{esc}\s*(?:[+\-*/&|^]?=(?!=)|\+\+|--)", pre):
        # Check preceding non-space char is not '*' or '>' (deref / arrow)
        prev_idx = m.start() - 1
        while prev_idx >= 0 and pre[prev_idx].isspace():
            prev_idx -= 1
        if prev_idx >= 0 and pre[prev_idx] in ("*", ">", "."):
            continue
        # Ignore C++ constructor `param_1 = (...)heap_alloc(...)`
        rhs = pre[m.end() : m.end() + 60]
        if pnum == 1 and "heap_alloc" in rhs:
            continue
        return True
    # Direct prefix ++/-- on pname
    if re.search(rf"(?:\+\+|--)\s*{esc}\b", pre):
        return True
    return False


def callee_uses_param_non_varargs(callee_path: str, pnum: int, cache: dict, callee_name: str = "") -> bool:
    """Return True if the callee C body uses its pnum-th parameter outside varargs printf/sprintf padding."""
    key = (callee_path, callee_name, pnum)
    if key in cache:
        return cache[key]
    if not callee_path or not os.path.exists(callee_path):
        cache[key] = True
        return True
    if callee_name and callee_path.endswith(".c"):
        matched = [fn.text for fn in K.iter_c_functions(callee_path) if fn.c_name == callee_name or fn.orig_name == callee_name]
        raw = matched[0] if matched else open(callee_path, "r", errors="replace").read()
    else:
        raw = open(callee_path, "r", errors="replace").read()
    code = mask_comments(raw)
    b = code.find("{")
    if b < 0:
        cache[key] = False
        return False
    # Extract actual N-th parameter identifier from signature before '{'
    sig_head = code[:b]
    rp = sig_head.rfind(")")
    lp = sig_head.rfind("(", 0, rp) if rp >= 0 else -1
    pname = f"param_{pnum}"
    if lp >= 0 and rp > lp:
        plist = [p.strip() for p in sig_head[lp + 1 : rp].split(",") if p.strip()]
        if pnum - 1 < len(plist):
            toks = re.findall(r"[A-Za-z_][A-Za-z0-9_]*", plist[pnum - 1])
            if toks:
                pname = toks[-1]
    body = code[b:]
    if not re.search(rf"\b{re.escape(pname)}\b", body):
        cache[key] = False
        return False
    # Check if EVERY occurrence of pname is purely as an arg to a varargs printf/sprintf
    masked = body
    for vc in VARARGS_CALLEES:
        for a, e, _ in calls(masked, vc):
            masked = masked[:a] + (" " * (e - a)) + masked[e:]
    used = re.search(rf"\b{re.escape(pname)}\b", masked) is not None
    cache[key] = used
    return used


def build_cfg_and_solve(va: int):
    insns = stock_insns(va, 0x4000)
    if not insns:
        return insns, {}
    n = len(insns)
    pc2idx = {pc: i for i, (pc, _, _) in enumerate(insns)}
    flows = [frdis.flow(pc) for pc, _, _ in insns]

    leaders = {0}
    jmp_targets = {}
    for i, (pc, t, L) in enumerate(insns):
        kind, tgt, delayed, _ = flows[i]
        if kind in ("bra", "bcc"):
            if tgt in pc2idx:
                leaders.add(pc2idx[tgt])
            nxt = i + 2 if delayed else i + 1
            if nxt < n:
                leaders.add(nxt)
        elif kind == "jmp":
            tgts = []
            if "@r12" in t:
                for j in range(i - 1, max(-1, i - 5), -1):
                    mm = re.match(r"ldi:32 #0x([0-9a-f]{8}),r12", insns[j][1])
                    if mm:
                        tva = int(mm.group(1), 16)
                        if tva in pc2idx:
                            tgts.append(pc2idx[tva])
                        break
            if not tgts:
                for j in range(i - 1, max(-1, i - 14), -1):
                    mm = re.match(r"ldi:32 #0x([0-9a-f]{8}),r\d+", insns[j][1])
                    if mm:
                        tbl = int(mm.group(1), 16)
                        if 0x10000000 <= tbl < 0x10800000:
                            off = tbl - frdis.BASE
                            cnt = 0
                            cand_tgts = []
                            while off + 4 <= len(frdis.FW) and cnt < 128:
                                w = int.from_bytes(frdis.FW[off : off + 4], "big")
                                if w in pc2idx:
                                    cand_tgts.append(pc2idx[w])
                                    off += 4
                                    cnt += 1
                                else:
                                    break
                            if cnt >= 2:
                                tgts = cand_tgts
                                break
            jmp_targets[i] = tgts
            for tg in tgts:
                leaders.add(tg)
            nxt = i + 2 if delayed else i + 1
            if nxt < n:
                leaders.add(nxt)
        elif kind == "ret":
            nxt = i + 2 if delayed else i + 1
            if nxt < n:
                leaders.add(nxt)

    lead_list = sorted(leaders)
    idx2bb = {}
    bbs = []
    for bi, s in enumerate(lead_list):
        e = lead_list[bi + 1] if bi + 1 < len(lead_list) else n
        bbs.append((s, e))
        idx2bb[s] = bi

    # Detect prologue `enter #N` + `stm0` to know if r4..r7 were saved at positive @(r14, off)
    # In FR30/FR60, varargs/std prologues do `stm0 (r4..r7)` BEFORE `enter`, so positive r14 offsets hold r4..r7.
    def exec_one(st, t, pc):
        parts = t.split(None, 1)
        op = parts[0].split(":")[0]
        ops = parts[1].strip() if len(parts) > 1 else ""
        if op in ("st", "sth", "stb"):
            a = ops.split(",", 1)
            if len(a) == 2:
                src, dst = a[0].strip(), a[1].strip()
                if dst.startswith(("@(r14,", "@(r15,")):
                    if op == "st" and src in st:
                        st[dst] = st[src]
                    else:
                        st[dst] = ("WRITE", f"0x{pc:x}:{t}")
            return
        if op in (
            "cmp", "btst", "bra", "beq", "bne", "blt", "bge", "ble", "bgt",
            "bl", "bls", "bh", "bhi", "bc", "bnc", "bn", "bp", "bv", "bnv",
            "jmp", "ret", "reti", "nop", "stm0", "stm1", "enter", "leave",
            "ldm0", "ldm1", "call",
        ):
            return
        if "," in ops:
            src, dst = ops.rsplit(",", 1)
            src, dst = src.strip(), dst.strip()
            if re.fullmatch(r"r\d+", dst):
                if op == "mov" and re.fullmatch(r"r\d+", src):
                    st[dst] = st.get(src, ("WRITE", f"0x{pc:x}:{t}"))
                elif op == "ld" and src.startswith(("@(r14,", "@(r15,")):
                    st[dst] = st.get(src, ("WRITE", f"0x{pc:x}:{t}"))
                elif op == "ldi":
                    m = re.match(r"#(-?0x[0-9a-f]+|-?\d+)", src)
                    st[dst] = ("LIT", int(m.group(1), 0)) if m else ("WRITE", f"0x{pc:x}:{t}")
                else:
                    st[dst] = ("WRITE", f"0x{pc:x}:{t}")
        elif re.fullmatch(r"r\d+", ops):
            if op in ("extub", "extuh", "extsb", "extsh"):
                prev = st.get(ops)
                if not (prev and prev[0] == "PARAM"):
                    st[ops] = ("WRITE", f"0x{pc:x}:{t}")
            else:
                st[ops] = ("WRITE", f"0x{pc:x}:{t}")

    def merge(a, b):
        if a is None:
            return dict(b)
        changed = False
        out = dict(a)
        for k in set(a) | set(b):
            va_, vb_ = a.get(k), b.get(k)
            if va_ != vb_:
                # C++ constructor pattern: `this || (this = heap_alloc(...))` preserves PARAM 1
                pair = {va_, vb_}
                if ("PARAM", 1) in pair and any(
                    isinstance(x, tuple) and x[0] == "HEAP_THIS" for x in pair
                ):
                    nv = ("PARAM", 1)
                else:
                    nv = TOP
                if out.get(k) != nv:
                    out[k] = nv
                    changed = True
        return out if changed else None

    init = {
        "r4": ("PARAM", 1),
        "r5": ("PARAM", 2),
        "r6": ("PARAM", 3),
        "r7": ("PARAM", 4),
    }
    in_bb = [None] * len(bbs)
    in_bb[0] = init
    wl = [0]
    in_wl = {0}
    call_states = {}

    iters = 0
    while wl and iters < 20000:
        iters += 1
        bi = wl.pop(0)
        in_wl.discard(bi)
        st = dict(in_bb[bi])
        s, e = bbs[bi]
        i = s
        succs = []
        while i < e:
            pc, t, L = insns[i]
            kind, tgt, delayed, _ = flows[i]
            if kind in ("call", "callr"):
                if delayed and i + 1 < n:
                    exec_one(st, insns[i + 1][1], insns[i + 1][0])
                prev_cs = call_states.get(i)
                if prev_cs is None:
                    call_states[i] = dict(st)
                else:
                    m_cs = merge(prev_cs, st)
                    if m_cs is not None:
                        call_states[i] = m_cs
                for cr in ("r0", "r1", "r2", "r3", "r5", "r6", "r7", "r12", "r13"):
                    st[cr] = ("CLOBBER", f"call@0x{pc:x}")
                if "<heap_alloc>" in (insns[i - 1][1] if i > 0 else "") or "<heap_alloc>" in (insns[i - 2][1] if i > 1 else ""):
                    st["r4"] = ("HEAP_THIS", f"call@0x{pc:x}")
                else:
                    st["r4"] = ("RETVAL", f"call@0x{pc:x}")
                i += 2 if delayed else 1
            elif kind == "bra":
                if delayed and i + 1 < n:
                    exec_one(st, insns[i + 1][1], insns[i + 1][0])
                if tgt in pc2idx and pc2idx[tgt] in idx2bb:
                    succs.append(idx2bb[pc2idx[tgt]])
                break
            elif kind == "bcc":
                if delayed and i + 1 < n:
                    exec_one(st, insns[i + 1][1], insns[i + 1][0])
                nxt = i + 2 if delayed else i + 1
                if nxt in idx2bb:
                    succs.append(idx2bb[nxt])
                if tgt in pc2idx and pc2idx[tgt] in idx2bb:
                    succs.append(idx2bb[pc2idx[tgt]])
                break
            elif kind == "jmp":
                if delayed and i + 1 < n:
                    exec_one(st, insns[i + 1][1], insns[i + 1][0])
                for tg in jmp_targets.get(i, ()):
                    if tg in idx2bb:
                        succs.append(idx2bb[tg])
                break
            elif kind == "ret":
                break
            else:
                exec_one(st, t, pc)
                i += 1
        else:
            if e in idx2bb:
                succs.append(idx2bb[e])
        for sb in succs:
            m = merge(in_bb[sb], st)
            if m is not None:
                in_bb[sb] = m
                if sb not in in_wl:
                    wl.append(sb)
                    in_wl.add(sb)
    return insns, call_states


def check_text_sites(text: str, rel_path: str, site_specs, name2va: dict, name2path: dict, use_cache: dict):
    """Check specified (reg_n, callee_name) sites in `text` against stock CFG."""
    hm = re.search(r"@k10d (\S+) @ 0x([0-9a-f]+)", text)
    if not hm:
        return 0, []
    caller_fn = hm.group(1)
    caller_va = int(hm.group(2), 16)
    pmap = extract_sig_param_map(text)
    if not pmap:
        return 0, []
    bare_param_re = re.compile(
        r"\(?\s*(?:\([A-Za-z0-9_ *]+\)\s*)*\(?\s*("
        + "|".join(re.escape(k) for k in pmap)
        + r")\s*\)?\s*\)?"
    )
    insns = None
    call_states = None
    checked = 0
    bad = []
    for reg_n, cm in sorted(site_specs):
        if reg_n < 4 or reg_n > 7 or cm not in name2va:
            continue
        ai = reg_n - 4
        cva = name2va[cm]
        cpath = name2path.get(cm)
        for k, (a, b, args) in enumerate(calls(text, cm)):
            if ai >= len(args):
                continue
            arg = args[ai].strip()
            m_p = bare_param_re.fullmatch(arg)
            if not m_p:
                continue
            pname = m_p.group(1)
            pnum = pmap[pname]
            if param_is_mutated_before(text, pname, pnum, a):
                continue
            checked += 1
            if insns is None:
                insns, call_states = build_cfg_and_solve(caller_va)
            sc = stock_calls(insns, cva)
            if k >= len(sc):
                continue
            ci = sc[k]
            cst = call_states.get(ci)
            if cst is None:
                continue
            val = cst.get(f"r{4+ai}")
            if val == ("PARAM", pnum):
                continue
            if not callee_uses_param_non_varargs(cpath, ai + 1, use_cache, callee_name=cm):
                continue
            bad.append((rel_path, caller_fn, cm, k, ai, arg, val, insns[ci][0]))
    return checked, bad


def collect_sweep_sites(repo_root: str, name2va: dict):
    commits = subprocess.check_output(
        ["git", "-C", repo_root, "log", "--format=%H", "-S", "__frv_reg_unset", "--", "cpu/src"],
        text=True,
    ).splitlines()
    by_file = {}
    for c in commits:
        diff = subprocess.check_output(
            ["git", "-C", repo_root, "show", "-U0", "--format=", c, "--", "cpu/src"],
            text=True,
            errors="replace",
        )
        cur = None
        for l in diff.splitlines():
            if l.startswith("+++ b/"):
                cur = l[6:]
                continue
            if l.startswith("-") and not l.startswith("---") and "__frv_reg_unset(" in l:
                old = l[1:]
                for m in re.finditer(r"__frv_reg_unset\((\d)\)", old):
                    reg_n = int(m.group(1))
                    cm = None
                    for cm_m in re.finditer(r"\b([A-Za-z_]\w*)\s*\(", old):
                        if cm_m.group(1) in name2va and f"__frv_reg_unset({reg_n})" in old[cm_m.end() :]:
                            cm = cm_m.group(1)
                    if cm and cur:
                        by_file.setdefault(cur, set()).add((reg_n, cm))
    return by_file


KNOWN_BAD_COMPUTE_PIXEL_OFFSET = """/* @k10d compute_and_dispatch_pixel_offset @ 0x1051ba92 */
void compute_and_dispatch_pixel_offset(void *param_1, uint32_t param_2, uint32_t param_3)
{
  allocate_and_process_buffer((uint32_t)param_1, (uint32_t)param_2, (uint32_t)param_3);
}
"""

KNOWN_GOOD_COMPUTE_PIXEL_OFFSET = """/* @k10d compute_and_dispatch_pixel_offset @ 0x1051ba92 */
void compute_and_dispatch_pixel_offset(void *param_1, uint32_t param_2, uint32_t param_3)
{
  allocate_and_process_buffer((int)param_1, 0, 0);
}
"""


KNOWN_BAD_INIT_FIFTEEN = """/* @k10d init_fifteen_subobjects @ 0x10387aba */
void init_fifteen_subobjects(cls_105595a8 *menu_mgr, uint32_t unused_param2, void *match_lo, void *match_hi)
{
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0000, (void *)0, (void *)0);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0001, (void *)0, (void *)0);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0002, (void *)0xe0, (void *)0x78);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0003, (void *)0x20, (void *)0x18);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0004, (void *)0x110, (void *)0x30);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0005, (void *)0x1b8, (void *)0xb4);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0006, (void *)0x68, (void *)0xb4);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0007, (void *)0xc8, (void *)0x138);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0008, (void *)0x128, (void *)0x138);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e0009, (void *)0x158, (void *)0x138);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000a, (void *)0x128, (void *)0x78);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000b, (void *)0x170, (void *)0xc0);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000c, (void *)0xe0, (void *)0xc0);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000d, (void *)0x128, (void *)0x108);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000e, (void *)0x1b8, (void *)0x198);
  app_obj_factory((int *)menu_mgr->field_0x24, (void *)0x30e000f, (void *)(uint32_t)match_lo, (void *)(uint32_t)match_hi);
}
"""

KNOWN_GOOD_INIT_FIFTEEN = KNOWN_BAD_INIT_FIFTEEN.replace(
    "(void *)(uint32_t)match_lo, (void *)(uint32_t)match_hi",
    "(void *)0x200, (void *)0x198",
)

KNOWN_BAD_INIT_SENSOR = """/* @k10d initialize_sensor_object_from_config @ 0x1050c472 */
bool initialize_sensor_object_from_config(int param_1,int param_2,int param_3,int param_4,int param_5)
{
  uint32_t *puVar1;
  puVar1 = (uint32_t *)alloc_first_ring_entry(*(uint32_t *)(param_1 + 0x2c),param_1 + 4);
  if (param_2 == 0) {
    remove_node_from_list(*(int *)(param_1 + 0x2c),puVar1);
  }
  else {
    puVar1 = (uint32_t *)(param_1 + 0x68);
    *(uint8_t *)(param_1 + 0x80) = 0;
    eventflag_clr_flg(puVar1,0x200000);
    call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x28),(uint)puVar1);
    eventflag_wai_flg(puVar1,0x200000,(uint32_t *)0x0,_DAT_105a2af0);
  }
  return true;
}
"""

KNOWN_GOOD_INIT_SENSOR = """/* @k10d initialize_sensor_object_from_config @ 0x1050c472 */
bool initialize_sensor_object_from_config(int param_1,int param_2,int param_3,int param_4,int param_5)
{
  uint32_t *puVar1;
  puVar1 = (uint32_t *)alloc_first_ring_entry(*(uint32_t *)(param_1 + 0x2c),param_1 + 4);
  if (param_2 == 0) {
    remove_node_from_list(*(int *)(param_1 + 0x2c),puVar1);
  }
  else {
    uint32_t *evflg = (uint32_t *)(param_1 + 0x68);
    *(uint8_t *)(param_1 + 0x80) = 0;
    eventflag_clr_flg(evflg,0x200000);
    call_two_helpers_on_object_10514cfa(*(int *)(param_1 + 0x28),(uint)puVar1);
    eventflag_wai_flg(evflg,0x200000,(uint32_t *)0x0,_DAT_105a2af0);
  }
  return true;
}
"""

BARE_IDENT_RE = re.compile(
    r"^\(?\s*(?:\([A-Za-z0-9_ *]+\)\s*)*\(?\s*([A-Za-z_][A-Za-z0-9_]*)\s*\)?\s*\)?$"
)
CALL_IDENT_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(")
LOCAL_ASSIGN_RE = re.compile(r"(?<![A-Za-z0-9_.*>])\b([A-Za-z_][A-Za-z0-9_]*)\s*=(?!=)\s*([^;]+);")
C_KEYWORDS = frozenset({"if", "while", "for", "return", "else", "switch"})


def _stock_call_target_name(insns, call_pc: int, va2name: dict) -> str:
    for i, (pc, t, _) in enumerate(insns):
        if pc == call_pc:
            m = re.search(r"<([A-Za-z_][A-Za-z0-9_]*)>", t)
            if m:
                return m.group(1)
            m0 = re.search(r"0x([0-9a-f]{8})", t)
            if m0:
                tva = int(m0.group(1), 16)
                return va2name.get(tva, f"0x{tva:08x}")
            for j in range(i - 1, max(-1, i - 6), -1):
                m2 = re.search(r"ldi:32 #0x([0-9a-f]{8})[^,]*,r12", insns[j][1])
                if m2:
                    tva = int(m2.group(1), 16)
                    return va2name.get(tva, f"0x{tva:08x}")
            return "INDIRECT"
    return "UNKNOWN"


def check_text_reassigned_locals(text: str, rel_path: str, name2va: dict, name2path: dict, va2name: dict, use_cache: dict):
    """Detect locals previously assigned a call result, overwritten by a non-call
    assignment in the same straight-line block, then passed where stock passes
    the earlier call's RETVAL (e.g. initialize_sensor_object_from_config)."""
    hm = re.search(r"@k10d (\S+) @ 0x([0-9a-f]+)", text)
    if not hm:
        return []
    caller_fn = hm.group(1)
    caller_va = int(hm.group(2), 16)
    if not (frdis.BASE <= caller_va < frdis.BASE + len(frdis.FW) - 4):
        return []
    code = mask_comments(text)
    b = code.find("{")
    if b < 0:
        return []
    body = code[b:]
    assigns_by_var = {}
    for m in LOCAL_ASSIGN_RE.finditer(body):
        v = m.group(1)
        if v in C_KEYWORDS:
            continue
        assigns_by_var.setdefault(v, []).append((m.start(), m.end(), m.group(2).strip()))
    sig_params = extract_sig_param_map(text)
    sus = []
    for v, alist in assigns_by_var.items():
        if len(alist) < 2 or v in sig_params:
            continue
        call_fns = set()
        for idx, (_, e, rhs) in enumerate(alist):
            rhs_fns = {cm.group(1) for cm in CALL_IDENT_RE.finditer(rhs) if cm.group(1) in name2va}
            if rhs_fns:
                call_fns |= rhs_fns
            elif call_fns:
                nxt_a = alist[idx + 1][0] if idx + 1 < len(alist) else len(body)
                seg = body[e:nxt_a]
                stop = re.search(r"[{}]|LAB_[0-9a-fA-F]+:", seg)
                if stop:
                    seg = seg[: stop.start()]
                if re.search(rf"\b{re.escape(v)}\b", seg):
                    sus.append((v, rhs, call_fns.copy(), e, e + len(seg)))
    if not sus:
        return []
    try:
        insns, call_states = build_cfg_and_solve(caller_va)
    except Exception:
        return []
    if not insns:
        return []
    bad = []
    for v, rhs, prev_fns, seg_s, seg_e in sus:
        seg = code[b + seg_s : b + seg_e]
        callees_in_seg = {cm.group(1) for cm in CALL_IDENT_RE.finditer(seg) if cm.group(1) in name2va}
        for callee in sorted(callees_in_seg):
            cva = name2va[callee]
            c_calls = calls(code, callee)
            s_idxs = stock_calls(insns, cva)
            if len(c_calls) != len(s_idxs) or not c_calls:
                continue
            for k, (ca, _, args) in enumerate(c_calls):
                if not (b + seg_s <= ca < b + seg_e):
                    continue
                for ai, arg in enumerate(args[:4]):
                    mi = BARE_IDENT_RE.match(arg.strip())
                    if not mi or mi.group(1) != v:
                        continue
                    cst = call_states.get(s_idxs[k], {})
                    val = cst.get(f"r{4 + ai}")
                    if val and val[0] == "RETVAL":
                        call_pc = int(val[1].split("@0x")[1], 16)
                        src_fn = _stock_call_target_name(insns, call_pc, va2name)
                        if src_fn in prev_fns and callee_uses_param_non_varargs(
                            name2path.get(callee, ""), ai + 1, use_cache, callee_name=callee
                        ):
                            bad.append((
                                rel_path, caller_fn, callee, k, ai, arg.strip(),
                                ("STALE_LOCAL_RETVAL", f"overwritten={rhs[:40]} vs stock={src_fn}()"),
                                insns[s_idxs[k]][0],
                            ))
    return bad


KNOWN_BAD_ACCUMULATE_LOOP = """/* @k10d accumulate_loop_values @ 0x10474410 */
int accumulate_loop_values(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  iVar3 = 0;
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  iVar2 = iVar1;
  do {
    iVar2 = compute_difference_of_two_values(param_1,iVar2);
    iVar3 = iVar2 + iVar3;
    iVar2 = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),iVar3);
  } while (iVar2 != iVar1);
  return iVar3;
}
"""

KNOWN_GOOD_ACCUMULATE_LOOP = """/* @k10d accumulate_loop_values @ 0x10474410 */
int accumulate_loop_values(int param_1)
{
  int iVar1;
  int iVar2;
  int iVar3;
  int cur;
  iVar3 = 0;
  iVar1 = call_function_at_offset_8_104767d4(*(int *)(param_1 + 8));
  cur = iVar1;
  do {
    iVar2 = compute_difference_of_two_values(param_1,cur);
    iVar3 = iVar2 + iVar3;
    cur = call_helper_on_field_at_offset_8_1047681c(*(int *)(param_1 + 8),cur);
  } while (cur != iVar1);
  return iVar3;
}
"""

KNOWN_BAD_ITERATE_LIST = """/* @k10d iterate_list_until_error @ 0x104749c0 */
uint32_t iterate_list_until_error(int param_1,uint32_t param_2,uint32_t param_3)
{
  int iVar1, iVar2, iVar4;
  uint32_t uVar3;
  bool bVar5;
  uVar3 = 0;
  iVar2 = call_vtable_slot_at_offset_c(*(int *)(param_1 + 8));
  iVar4 = 0;
  iVar1 = iVar2;
  if (iVar2 != 0) {
    do {
      iVar4 = process_event_with_retry_10474a2e(param_1,iVar1,param_3);
      iVar1 = call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),uVar3);
      bVar5 = iVar4 == 0;
      if (iVar1 == iVar2) goto LAB_10474a1a;
    } while (bVar5);
  }
LAB_10474a1a:
  return 1;
}
"""

KNOWN_GOOD_ITERATE_LIST = KNOWN_BAD_ITERATE_LIST.replace(
    "call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),uVar3)",
    "call_with_offset_c_field_1047668a(*(int *)(param_1 + 8),iVar1)",
)

KNOWN_BAD_ASM_REGUNSET = """/* @k10d init_object_with_heap_blocks_104b4b44 @ 0x104b4b44 */
void init_object_with_heap_blocks_104b4b44(int param_1, uint32_t param_x1)
{
  call_two_helpers_on_field_104b59c8(*(uint32_t *)(param_1 + 0x5c),__frv_reg_unset(5),__frv_reg_unset(6));
}
"""

KNOWN_GOOD_ASM_REGUNSET = """/* @k10d init_object_with_heap_blocks_104b4b44 @ 0x104b4b44 */
void init_object_with_heap_blocks_104b4b44(int param_1, uint32_t param_x1)
{
  call_two_helpers_on_field_104b59c8(*(uint32_t *)(param_1 + 0x5c),*(uint32_t *)(param_1 + 0x70),0);
}
"""


def check_text_loop_wrong_cursor(text: str, rel_path: str, name2va: dict):
    """Pass 3: Detect circular `do { ... } while (cur != init)` / `if (cur == init)` loops
    where the next-cursor call `cur = next_fn(..., w)` passes a zero-local or running
    accumulator `w != cur` instead of the loop cursor `cur` (e.g. 7c572d7b bugs in
    accumulate_loop_values, accumulate_until_pointer_matches, accumulate_values_in_range,
    iterate_list_until_error)."""
    if "do {" not in text:
        return []
    hm = re.search(r"@k10d (\S+) @ 0x([0-9a-f]+)", text)
    if not hm:
        return []
    caller_fn = hm.group(1)
    caller_va = int(hm.group(2), 16)
    code = mask_comments(text)
    b = code.find("{")
    if b < 0:
        return []
    body = code[b:]
    bad = []
    for dm in re.finditer(r"\bdo\s*\{", body):
        pre = body[: dm.start()]
        # Find matching '}' of this do-block
        depth = 0
        end_idx = -1
        for i in range(dm.end() - 1, len(body)):
            if body[i] == "{":
                depth += 1
            elif body[i] == "}":
                depth -= 1
                if depth == 0:
                    end_idx = i
                    break
        if end_idx < 0:
            continue
        lbody = body[dm.end() : end_idx]
        tail = body[end_idx : end_idx + 120]
        # Find circular exit comparisons `cur != init` or `cur == init`
        cond_pairs = set()
        for cm in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:!=|==)\s*([A-Za-z_]\w*)\b", lbody + " " + tail):
            v1, v2 = cm.group(1), cm.group(2)
            if v1 != v2 and v1 not in C_KEYWORDS and v2 not in C_KEYWORDS:
                cond_pairs.add((v1, v2))
                cond_pairs.add((v2, v1))
        for cur, init_v in sorted(cond_pairs):
            # Must have `cur = init_v;` before `do {`
            if not re.search(rf"\b{re.escape(cur)}\s*=\s*{re.escape(init_v)}\s*;", pre):
                continue
            # Find calls `cur = next_fn(a0, a1, ...)` inside the loop
            for am in re.finditer(rf"\b{re.escape(cur)}\s*=\s*([A-Za-z_]\w*)\s*\(", lbody):
                fn = am.group(1)
                if fn not in name2va:
                    continue
                # Extract argument list of this call
                for ca, _, args in calls(lbody[am.start() :], fn):
                    if len(args) >= 2:
                        # Check whether `cur` is NOT passed in args[1:], while another local `w` is
                        if any(re.search(rf"\b{re.escape(cur)}\b", a) for a in args[1:]):
                            break
                        for ai, a in enumerate(args[1:], 1):
                            mi = BARE_IDENT_RE.match(a.strip())
                            if not mi:
                                continue
                            w = mi.group(1)
                            if w == cur or w == init_v:
                                continue
                            # Is `w` a zero-constant before loop (never modified inside loop)
                            # OR a running accumulator `w = ... + w;` inside loop?
                            is_acc = re.search(rf"\b{re.escape(w)}\s*=\s*[^;]*\+\s*{re.escape(w)}\b", lbody) or re.search(
                                rf"\b{re.escape(w)}\s*=\s*{re.escape(w)}\s*\+", lbody
                            )
                            is_zero_const = (
                                re.search(rf"\b{re.escape(w)}\s*=\s*0\s*;", pre)
                                and not re.search(rf"\b{re.escape(w)}\s*=(?!=)", lbody)
                            )
                            if is_acc or is_zero_const:
                                why = "ACCUMULATOR_AS_CURSOR" if is_acc else "ZERO_LOCAL_AS_CURSOR"
                                bad.append((
                                    rel_path, caller_fn, fn, 0, ai, a.strip(),
                                    (why, f"passed `{w}` instead of cursor `{cur}` (init `{init_v}`)"),
                                    caller_va,
                                ))
                    break
    return bad


def check_text_regunset_to_asm_harvest(text: str, rel_path: str, name2va: dict, name2path: dict):
    """Pass 4: Ban ANY `__frv_reg_unset(...)` argument passed to a `cpu/gen/*.asm`
    harvested function (whose hand-harvested assembly reads the real register r5..r7
    directly, so passing `__frv_reg_unset(N)` silently passes 0 and breaks runtime)."""
    if "__frv_reg_unset(" not in text:
        return []
    hm = re.search(r"@k10d (\S+) @ 0x([0-9a-f]+)", text)
    if not hm:
        return []
    caller_fn = hm.group(1)
    caller_va = int(hm.group(2), 16)
    code = mask_comments(text)
    bad = []
    for cm_m in CALL_IDENT_RE.finditer(code):
        fn = cm_m.group(1)
        p = name2path.get(fn, "")
        if not p.endswith(".asm"):
            continue
        for k, (_, _, args) in enumerate(calls(code, fn)):
            for ai, a in enumerate(args):
                if "__frv_reg_unset(" in a:
                    bad.append((
                        rel_path, caller_fn, fn, k, ai, a.strip(),
                        ("REGUNSET_TO_ASM_HARVEST", f"{os.path.basename(p)} reads real r{4+ai}"),
                        caller_va,
                    ))
    # Deduplicate (CALL_IDENT_RE may match multiple calls to same fn)
    return sorted(set(bad))


def run_self_test(name2va, name2path, va2name):
    specs = [(5, "map_mode_index_to_constant_103b2b3a"), (6, "map_mode_index_to_constant_103b2b3a")]
    use_cache = {}
    _, bad_hits = check_text_sites(
        KNOWN_BAD_RENDER_EXPOSURE, "fixture/render_exposure_bad.c", specs, name2va, name2path, use_cache
    )
    _, good_hits = check_text_sites(
        KNOWN_GOOD_RENDER_EXPOSURE, "fixture/render_exposure_good.c", specs, name2va, name2path, use_cache
    )
    if len(bad_hits) != 2:
        print(f"SELF-TEST FAIL: expected 2 hits on pre-fix render_exposure_value_digits, got {len(bad_hits)}: {bad_hits}")
        return 1
    if len(good_hits) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits on fixed render_exposure_value_digits, got {len(good_hits)}")
        return 1
    specs2 = [(5, "allocate_and_process_buffer"), (6, "allocate_and_process_buffer")]
    _, bad2 = check_text_sites(
        KNOWN_BAD_COMPUTE_PIXEL_OFFSET, "fixture/pixel_offset_bad.c", specs2, name2va, name2path, use_cache
    )
    _, good2 = check_text_sites(
        KNOWN_GOOD_COMPUTE_PIXEL_OFFSET, "fixture/pixel_offset_good.c", specs2, name2va, name2path, use_cache
    )
    if len(bad2) != 2:
        print(f"SELF-TEST FAIL: expected 2 hits on pre-fix compute_and_dispatch_pixel_offset, got {len(bad2)}: {bad2}")
        return 1
    if len(good2) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits on fixed compute_and_dispatch_pixel_offset, got {len(good2)}")
        return 1
    # Resolve stock VA 0x104957de (historically app_obj_factory -> gui_factory_create_component)
    factory_fn = va2name.get(0x104957de, "app_obj_factory")
    specs3 = [(6, factory_fn), (7, factory_fn)]
    _, bad3 = check_text_sites(
        KNOWN_BAD_INIT_FIFTEEN.replace("app_obj_factory", factory_fn),
        "fixture/init_fifteen_bad.c", specs3, name2va, name2path, use_cache
    )
    _, good3 = check_text_sites(
        KNOWN_GOOD_INIT_FIFTEEN.replace("app_obj_factory", factory_fn),
        "fixture/init_fifteen_good.c", specs3, name2va, name2path, use_cache
    )
    if len(bad3) != 2:
        print(f"SELF-TEST FAIL: expected 2 hits on pre-fix init_fifteen_subobjects, got {len(bad3)}: {bad3}")
        return 1
    if len(good3) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits on fixed init_fifteen_subobjects, got {len(good3)}")
        return 1
    alloc_fn = va2name.get(0x10513404, "alloc_first_ring_entry")
    rel_fn = va2name.get(0x105134fc, "remove_node_from_list")
    bad4 = check_text_reassigned_locals(
        KNOWN_BAD_INIT_SENSOR.replace("alloc_first_ring_entry", alloc_fn).replace("remove_node_from_list", rel_fn),
        "fixture/init_sensor_bad.c", name2va, name2path, va2name, use_cache
    )
    good4 = check_text_reassigned_locals(
        KNOWN_GOOD_INIT_SENSOR.replace("alloc_first_ring_entry", alloc_fn).replace("remove_node_from_list", rel_fn),
        "fixture/init_sensor_good.c", name2va, name2path, va2name, use_cache
    )
    if len(bad4) != 1:
        print(f"SELF-TEST FAIL: expected 1 hit on pre-fix initialize_sensor_object_from_config, got {len(bad4)}: {bad4}")
        return 1
    if len(good4) != 0:
        print(f"SELF-TEST FAIL: expected 0 hits on fixed initialize_sensor_object_from_config, got {len(good4)}")
        return 1
    bad5 = check_text_loop_wrong_cursor(KNOWN_BAD_ACCUMULATE_LOOP, "fixture/acc_loop_bad.c", name2va)
    good5 = check_text_loop_wrong_cursor(KNOWN_GOOD_ACCUMULATE_LOOP, "fixture/acc_loop_good.c", name2va)
    if len(bad5) != 1 or len(good5) != 0:
        print(f"SELF-TEST FAIL: accumulate_loop_values bad={len(bad5)} good={len(good5)}")
        return 1
    bad6 = check_text_loop_wrong_cursor(KNOWN_BAD_ITERATE_LIST, "fixture/iter_list_bad.c", name2va)
    good6 = check_text_loop_wrong_cursor(KNOWN_GOOD_ITERATE_LIST, "fixture/iter_list_good.c", name2va)
    if len(bad6) != 1 or len(good6) != 0:
        print(f"SELF-TEST FAIL: iterate_list_until_error bad={len(bad6)} good={len(good6)}")
        return 1
    bad7 = check_text_regunset_to_asm_harvest(KNOWN_BAD_ASM_REGUNSET, "fixture/asm_regunset_bad.c", name2va, name2path)
    good7 = check_text_regunset_to_asm_harvest(KNOWN_GOOD_ASM_REGUNSET, "fixture/asm_regunset_good.c", name2va, name2path)
    if len(bad7) != 2 or len(good7) != 0:
        print(f"SELF-TEST FAIL: regunset_to_asm_harvest bad={len(bad7)} good={len(good7)}")
        return 1
    print(
        "check_reg_unset_subst --self-test: PASS (14/14: "
        "render_exposure_value_digits, compute_and_dispatch_pixel_offset, "
        "init_fifteen_subobjects, initialize_sensor_object_from_config, "
        "accumulate_loop_values, iterate_list_until_error & regunset_to_asm_harvest BAD/GOOD)"
    )
    return 0


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=REPO_ROOT)
    ap.add_argument("--stock", default=DEFAULT_STOCK)
    ap.add_argument("--self-test", action="store_true")
    args = ap.parse_args()

    # Load stock binary into frdis if non-default
    if args.stock and os.path.exists(args.stock):
        frdis.FW = open(args.stock, "rb").read()

    name2va = {}
    name2path = {}
    va2name = {}
    src_root = os.path.join(args.repo, "cpu", "src")
    for fn in K.all_c_functions(src_root):
        name2va[fn.c_name] = fn.orig_va
        name2path[fn.c_name] = fn.path
        va2name[fn.orig_va] = fn.c_name
        if fn.orig_name not in name2va:
            name2va[fn.orig_name] = fn.orig_va
            name2path[fn.orig_name] = fn.path
    for n, va, p in K.all_entries(asm=True):
        if p.endswith(".asm"):
            name2va.setdefault(n, va)
            name2path.setdefault(n, p)
            va2name.setdefault(va, n)

    if args.self_test:
        sys.exit(run_self_test(name2va, name2path, va2name))

    by_file = collect_sweep_sites(args.repo, name2va)
    use_cache = {}
    total_checked = 0
    all_bad = []
    for rel, specs in sorted(by_file.items()):
        full = os.path.join(args.repo, rel)
        if not os.path.exists(full):
            continue
        for fn in K.iter_c_functions(full):
            chk, bad = check_text_sites(fn.text, rel, specs, name2va, name2path, use_cache)
            total_checked += chk
            all_bad.extend(bad)

    # Pass 2/3/4: tree-wide stale reassigned-local RETVAL, wrong-cursor loop & asm-harvest __frv_reg_unset scans
    local_files = 0
    for fn in K.all_c_functions(src_root):
        rel = os.path.relpath(fn.path, args.repo)
        local_files += 1
        all_bad.extend(check_text_reassigned_locals(fn.text, rel, name2va, name2path, va2name, use_cache))
        all_bad.extend(check_text_loop_wrong_cursor(fn.text, rel, name2va))
        all_bad.extend(check_text_regunset_to_asm_harvest(fn.text, rel, name2va, name2path))

    nfiles = len({b[0] for b in all_bad})
    print(
        f"check_reg_unset_subst: {total_checked} sweep-substituted param_K arg(s) across "
        f"{len(by_file)} file(s) + stale-local/wrong-cursor/asm-regunset scans across {local_files} file(s), "
        f"{len(all_bad)} violation(s) in {nfiles} file(s)"
    )
    for rel, caller_fn, cm, k, ai, arg, val, cpc in all_bad:
        print(f"  FAIL {rel}: {cm}()#{k} arg{ai+1}={arg} @0x{cpc:x} stock={val}")
    sys.exit(1 if all_bad else 0)


if __name__ == "__main__":
    main()
