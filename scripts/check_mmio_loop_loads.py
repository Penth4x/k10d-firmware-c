#!/usr/bin/env python3
"""check_mmio_loop_loads.py -- HARD gate guard for non-volatile MMIO & lost loop-repeated loads.

Checks both source and binary-vs-stock (stock FWDC162B.BIN vs compiled candidate ELF/BIN):
  1. [MMIO_NONVOLATILE_GLOBAL] Every extern declaration in cpu/include/globals.h whose
     address falls in a K10D MMIO window (0x00000000..0x00000fff on-chip I/O,
     0x40000000..0x5fffffff ASIC/ports/5c00, 0x66000000..0x68ffffff peripherals) must be
     qualified volatile.
  2. [MMIO_NONVOLATILE_DEREF] Every direct literal MMIO pointer dereference *(type *)0x...
     in cpu/src/*/*.c must be qualified volatile.
  3. [DELAY_LOOP_DELETED] Every non-call pure stack-counter busy-wait delay loop in stock
     (stack load+store, no calls, no non-stack memory ops) must be preserved as a non-call
     loop in the compiled candidate (catches gcc -Os deleting non-volatile busy-wait loops
     like read_eeprom_bytes_via_bitbang and transmit_bytes_with_retry).
  4. [POLL_LOOP_DELETED] Every non-call fixed-address read-only poll/timeout-poll loop in
     stock (must-invariant load address, no stores, no varying loads) must not be deleted in
     the compiled candidate (catches Ghidra/gcc deleting hardware polls like
     initialize_control_block and check_flag_match_in_array).
  5. [MMIO_LOOP_LOAD_HOISTED] Every stock loop (including loops with calls or stores) that
     loads a direct MMIO address (dmov* @<0x1000 or ldi 0x40..0x5f/0x66..0x68 + load) must
     retain a loop with a non-stack load in the compiled candidate.

Zero allowlist. Resolves __abi_body symbols for in-place linked ELFs.
Exit 0 on PASS, 1 on any violation or missing required input.
"""
import argparse
import glob
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis  # noqa: E402

BR_RE = re.compile(
    r"^(b(?:ra|eq|ne|c|nc|n|p|v|nv|lt|ge|le|gt|ls|hi))(:d)?[:\s]+0x([0-9a-fA-F]+)"
)
LDI_RE = re.compile(r"^ldi:(?:8|20|32)\s+#(-?0x[0-9a-fA-F]+|-?\d+),(r\d+)$")
JMP_RE = re.compile(r"^jmp(?::d)?\s+@(r\d+)$")
UNCOND_OPS = {"bra", "bra:d", "ret", "ret:d", "jmp", "jmp:d", "reti"}
ALLREGS = frozenset(f"r{i}" for i in range(16))

GLOB_ADDR_RE = re.compile(
    r"\b_?(?:DAT|uRam|iRam|bRam|sRam|cRam|auRam|abRam|aiRam|asRam|"
    r"puRam|piRam|pbRam|pRam|PTR_DAT)_?([0-9a-fA-F]{8})\b"
)
LIT_DEREF_RE = re.compile(
    r"\*\s*\(\s*([^()]*\*)\s*\)\s*(?:\(\s*)?(0x[0-9a-fA-F]{3,8})\b"
)


def is_mmio_addr(a: int) -> bool:
    return (
        (0 <= a < 0x1000)
        or (0x40000000 <= a < 0x60000000)
        or (0x66000000 <= a < 0x69000000)
        or (0x6b000000 <= a < 0x6c000000)
    )


def is_hi_mmio_addr(a: int) -> bool:
    return (0x40000000 <= a < 0x60000000) or (0x66000000 <= a < 0x69000000)


def parse_insn(txt: str):
    t = re.sub(r" <[^>]*>", "", txt).strip()
    bm = BR_RE.match(t)
    if bm:
        op = bm.group(1) + (bm.group(2) or "")
        return op, f"0x{bm.group(3)}", int(bm.group(3), 16), t
    parts = t.split(None, 1)
    return parts[0], (parts[1] if len(parts) > 1 else ""), None, t


def dest_and_srcs(op: str, rest: str):
    if op in (
        "st", "sth", "stb", "cmp", "cmp2", "btstl", "btsth", "nop",
        "call", "call:d", "jmp", "jmp:d", "ret", "ret:d", "reti",
    ):
        return None, []
    if op.startswith("b") and op not in ("bandl", "bandh", "borl", "borh", "beorl", "beorh"):
        return None, []
    if op in ("dmov", "dmovh", "dmovb"):
        return ("r13", []) if rest.lstrip().startswith("@") else (None, [])
    if "," in rest:
        lhs, rhs = rest.rsplit(",", 1)
        dst = rhs.strip()
        if not re.fullmatch(r"r\d+", dst):
            return None, []
        srcs = re.findall(r"\br\d+\b", lhs)
        if op not in ("mov", "ldi:8", "ldi:20", "ldi:32", "ld", "lduh", "ldub", "ldsb", "ldsh"):
            srcs.append(dst)
        return dst, srcs
    dst = rest.strip()
    if re.fullmatch(r"r\d+", dst):
        return dst, [dst]
    return None, []


def build_cfg_and_sccs(va: int, lo: int, hi: int, fw_len: int):
    insns = {}
    q = [(va, {})]
    visited = set()
    jmp_targets = {}
    dslot_owner = {}
    direct_entry = {va}
    reg_consts = {}

    while q:
        pc, rmap = q.pop()
        if pc < lo or pc >= hi or pc - 0x10000000 + 2 > fw_len:
            continue
        if pc not in insns:
            txt, sz = frdis.dis1(pc)
            op, rest, tgt, full = parse_insn(txt)
            insns[pc] = (op, rest, sz, tgt, full)
        else:
            op, rest, sz, tgt, full = insns[pc]

        if pc not in reg_consts:
            reg_consts[pc] = dict(rmap)
        else:
            prev = reg_consts[pc]
            reg_consts[pc] = {k: v for k, v in prev.items() if rmap.get(k) == v}

        new_rmap = dict(rmap)
        lm = LDI_RE.match(full)
        if lm:
            new_rmap[lm.group(2)] = int(lm.group(1), 0) & 0xFFFFFFFF
        elif op == "addn" and "," in rest:
            a, b = [x.strip() for x in rest.split(",", 1)]
            if a.startswith("#") and b in new_rmap:
                new_rmap[b] = (new_rmap[b] + int(a[1:], 0)) & 0xFFFFFFFF
            elif a in new_rmap and b in new_rmap:
                new_rmap[b] = (new_rmap[b] + new_rmap[a]) & 0xFFFFFFFF
            else:
                new_rmap.pop(b, None)
        elif op == "mov" and "," in rest:
            a, b = [x.strip() for x in rest.split(",", 1)]
            if a in new_rmap:
                new_rmap[b] = new_rmap[a]
            else:
                new_rmap.pop(b, None)
        elif op in ("call", "call:d"):
            for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                new_rmap.pop(r, None)
        elif "," in rest:
            new_rmap.pop(rest.rsplit(",", 1)[1].strip(), None)

        jm = JMP_RE.match(full)
        if jm and jm.group(1) in rmap:
            jt = rmap[jm.group(1)]
            if lo <= jt < hi:
                jmp_targets.setdefault(pc, set()).add(jt)

        if pc in visited:
            continue
        visited.add(pc)

        has_d = op.endswith(":d")
        if has_d and pc + sz < hi and pc + sz - 0x10000000 + 2 <= fw_len:
            dpc = pc + sz
            if dpc not in insns:
                dtxt, dsz = frdis.dis1(dpc)
                dop, drest, dtgt, dfull = parse_insn(dtxt)
                insns[dpc] = (dop, drest, dsz, dtgt, dfull)
            dslot_owner[dpc] = pc
            reg_consts.setdefault(dpc, dict(new_rmap))
            nxt = dpc + insns[dpc][2]
        else:
            nxt = pc + sz

        if tgt is not None:
            if lo <= tgt < hi:
                direct_entry.add(tgt)
                q.append((tgt, new_rmap))
            if not op.startswith("bra"):
                direct_entry.add(nxt)
                q.append((nxt, new_rmap))
        elif pc in jmp_targets:
            for jt in jmp_targets[pc]:
                direct_entry.add(jt)
                q.append((jt, {}))
        elif op not in UNCOND_OPS:
            direct_entry.add(nxt)
            q.append((nxt, new_rmap))

    adj = {pc: [] for pc in insns}
    for pc, (op, rest, sz, tgt, full) in insns.items():
        if pc in dslot_owner and pc not in direct_entry:
            continue
        has_d = op.endswith(":d")
        if has_d and (pc + sz) in insns:
            dpc = pc + sz
            adj[pc].append(dpc)
            nxt = dpc + insns[dpc][2]
            if tgt is not None:
                if tgt in insns:
                    adj[dpc].append(tgt)
                if not op.startswith("bra") and nxt in insns:
                    adj[dpc].append(nxt)
            elif pc in jmp_targets:
                for jt in jmp_targets[pc]:
                    if jt in insns:
                        adj[dpc].append(jt)
            elif op not in UNCOND_OPS and nxt in insns:
                adj[dpc].append(nxt)
        else:
            nxt = pc + sz
            if tgt is not None:
                if tgt in insns:
                    adj[pc].append(tgt)
                if not op.startswith("bra") and nxt in insns:
                    adj[pc].append(nxt)
            elif pc in jmp_targets:
                for jt in jmp_targets[pc]:
                    if jt in insns:
                        adj[pc].append(jt)
            elif op not in UNCOND_OPS and nxt in insns:
                adj[pc].append(nxt)

    idx = {}
    low = {}
    on = set()
    st = []
    c = 0
    sccs = []
    for start in insns:
        if start in idx:
            continue
        callst = [(start, 0)]
        idx[start] = low[start] = c
        c += 1
        st.append(start)
        on.add(start)
        while callst:
            u, i = callst[-1]
            if i < len(adj[u]):
                callst[-1] = (u, i + 1)
                v = adj[u][i]
                if v not in idx:
                    idx[v] = low[v] = c
                    c += 1
                    st.append(v)
                    on.add(v)
                    callst.append((v, 0))
                elif v in on and idx[v] < low[u]:
                    low[u] = idx[v]
            else:
                callst.pop()
                if callst:
                    p = callst[-1][0]
                    if low[u] < low[p]:
                        low[p] = low[u]
                if low[u] == idx[u]:
                    comp = []
                    while True:
                        w = st.pop()
                        on.remove(w)
                        comp.append(w)
                        if w == u:
                            break
                    if len(comp) > 1 or u in adj[u]:
                        sccs.append(comp)
    return insns, adj, sccs, reg_consts


def summarize_sccs(insns, adj, sccs, reg_consts):
    out = []
    for comp in sccs:
        cset = set(comp)
        has_call = any(insns[pc][0] in ("call", "call:d") for pc in comp)
        written = set()
        for pc in comp:
            dr, _ = dest_and_srcs(insns[pc][0], insns[pc][1])
            if dr:
                written.add(dr)
        base_inv = ALLREGS - written
        preds = {pc: [] for pc in comp}
        for u in comp:
            for v in adj[u]:
                if v in cset:
                    preds[v].append(u)
        headers = set()
        for u in insns:
            if u not in cset:
                for v in adj[u]:
                    if v in cset:
                        headers.add(v)

        inv_in = {pc: (set(base_inv) if pc in headers else set(ALLREGS)) for pc in comp}
        inv_out = {pc: set(ALLREGS) for pc in comp}
        changed = True
        iters = 0
        while changed and iters < 30:
            changed = False
            iters += 1
            for pc in comp:
                if pc in headers:
                    cur = set(base_inv)
                elif preds[pc]:
                    cur = set.intersection(*(inv_out[p] for p in preds[pc]))
                else:
                    cur = set(base_inv)
                inv_in[pc] = cur
                op, rest, _, _, _ = insns[pc]
                nxt = set(cur)
                dr, srcs = dest_and_srcs(op, rest)
                if dr:
                    if op in ("ldi:8", "ldi:20", "ldi:32"):
                        nxt.add(dr)
                    elif op in ("ld", "lduh", "ldub", "ldsb", "ldsh", "dmov", "dmovh", "dmovb"):
                        nxt.discard(dr)
                    elif all(s in cur for s in srcs):
                        nxt.add(dr)
                    else:
                        nxt.discard(dr)
                if op in ("call", "call:d"):
                    nxt -= {"r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"}
                if nxt != inv_out[pc]:
                    inv_out[pc] = nxt
                    changed = True

        fixed_loads = 0
        varying_loads = 0
        stack_loads = 0
        nonstk_stores = 0
        stack_stores = 0
        direct_mmio_loads = set()

        # Track registers holding stack-frame addresses inline along sorted(comp)
        sp_regs = {"r14", "r15"}
        for pc in sorted(comp):
            op, rest, _, _, _ = insns[pc]
            cur = inv_in[pc]
            rm = reg_consts.get(pc, {})
            if op in ("ld", "lduh", "ldub", "ldsb", "ldsh") and "@r15+" not in rest:
                m1 = re.match(r"@(r\d+),", rest)
                m2 = re.match(r"@\(r13,(r\d+)\),", rest)
                if "@(r14," in rest or "@(r15," in rest or "@r15" in rest or (m1 and m1.group(1) in sp_regs):
                    stack_loads += 1
                else:
                    if m1:
                        rb = m1.group(1)
                        if rb in cur:
                            fixed_loads += 1
                        else:
                            varying_loads += 1
                        if rb in rm and is_hi_mmio_addr(rm[rb]):
                            direct_mmio_loads.add(rm[rb])
                    elif m2:
                        rb = m2.group(1)
                        if rb in cur and "r13" in cur:
                            fixed_loads += 1
                        else:
                            varying_loads += 1
                        if "r13" in rm and rb in rm:
                            ea = (rm["r13"] + rm[rb]) & 0xFFFFFFFF
                            if is_hi_mmio_addr(ea):
                                direct_mmio_loads.add(ea)
                    else:
                        varying_loads += 1
            elif op in ("dmov", "dmovh", "dmovb"):
                if rest.lstrip().startswith("@"):
                    fixed_loads += 1
                    m = re.search(r"@0x([0-9a-fA-F]+)", rest)
                    if m:
                        a = int(m.group(1), 16)
                        if is_mmio_addr(a):
                            direct_mmio_loads.add(a)
                else:
                    nonstk_stores += 1
            elif op in ("st", "sth", "stb") and "@-r15" not in rest:
                ms = re.search(r",@(r\d+)$", rest.replace(" ", ""))
                if "@(r14," in rest or "@(r15," in rest or "@r15" in rest or (ms and ms.group(1) in sp_regs):
                    stack_stores += 1
                else:
                    nonstk_stores += 1
            # Update sp_regs AFTER classifying this instruction's memory operand
            if op == "mov" and "," in rest:
                a, b = [x.strip() for x in rest.split(",", 1)]
                if a in sp_regs:
                    sp_regs.add(b)
                else:
                    sp_regs.discard(b)
            elif op in ("addn", "addn2") and "," in rest:
                a, b = [x.strip() for x in rest.split(",", 1)]
                if not a.startswith("#"):
                    sp_regs.discard(b)
            else:
                dr, _ = dest_and_srcs(op, rest)
                if dr and dr not in ("r14", "r15"):
                    sp_regs.discard(dr)

        out.append({
            "size": len(comp),
            "has_call": has_call,
            "fixed_loads": fixed_loads,
            "varying_loads": varying_loads,
            "stack_loads": stack_loads,
            "nonstk_stores": nonstk_stores,
            "stack_stores": stack_stores,
            "direct_mmio_loads": direct_mmio_loads,
        })
    return out


def check_source_mmio_volatile(root: str):
    hits = []
    # 1. globals.h MMIO externs
    gh_path = os.path.join(root, "cpu", "include", "globals.h")
    with open(gh_path, encoding="utf-8", errors="replace") as f:
        for lineno, line in enumerate(f, 1):
            s = line.strip()
            if not s.startswith("extern "):
                continue
            m = GLOB_ADDR_RE.search(s)
            if not m:
                continue
            addr = int(m.group(1), 16)
            if is_mmio_addr(addr) and "volatile" not in s:
                hits.append(
                    f"[MMIO_NONVOLATILE_GLOBAL] cpu/include/globals.h:{lineno} "
                    f"(0x{addr:08x}): {s}"
                )

    # 2. Direct literal MMIO dereferences in cpu/src/*/*.c
    for p in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        rel = os.path.relpath(p, root)
        with open(p, encoding="utf-8", errors="replace") as f:
            for lineno, line in enumerate(f, 1):
                s = line.strip()
                if s.startswith(("//", "/*", "*")):
                    continue
                for m in LIT_DEREF_RE.finditer(line):
                    ty, hs = m.group(1), m.group(2)
                    a = int(hs, 16)
                    if is_mmio_addr(a) and "volatile" not in ty:
                        hits.append(
                            f"[MMIO_NONVOLATILE_DEREF] {rel}:{lineno} "
                            f"(0x{a:08x}): {m.group(0)}"
                        )
    return hits


def load_stock_bounds(root: str):
    bounds = {}
    tsv = os.path.join(root, "scripts", "data", "stock_functions.tsv")
    with open(tsv, encoding="utf-8") as f:
        for line in f:
            if line.startswith("#") or not line.strip():
                continue
            p = line.rstrip("\n").split("\t")
            if len(p) >= 3:
                va = int(p[0], 16)
                s = int(p[1], 16)
                e = int(p[2], 16) + 1
                if va in bounds:
                    bounds[va] = (min(bounds[va][0], s), max(bounds[va][1], e))
                else:
                    bounds[va] = (s, e)
    return bounds


def load_elf_bounds(elf: str, nm: str):
    c_bounds = {}
    abi_bodies = {}
    out = subprocess.check_output([nm, "-S", "--defined-only", elf], text=True)
    for line in out.splitlines():
        parts = line.split()
        if len(parts) == 4 and parts[2] in ("T", "t"):
            a = int(parts[0], 16)
            sz = int(parts[1], 16)
            sym = parts[3]
            if sym.startswith("_"):
                sym = sym[1:]
            if sym.endswith("__abi_body"):
                abi_bodies[sym[:-10]] = (a, a + sz)
            else:
                c_bounds[sym] = (a, a + sz)
    c_bounds.update(abi_bodies)
    return c_bounds


def main():
    ap = argparse.ArgumentParser(
        description="HARD gate guard for non-volatile MMIO and lost loop-repeated loads."
    )
    ap.add_argument("--root", default=DEFAULT_ROOT)
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN")
    ap.add_argument("--cand", required=True, help="Candidate firmware binary (.BIN)")
    ap.add_argument("--elf", required=True, help="Candidate linked ELF (inplace.elf or firmware_gnu.elf)")
    ap.add_argument(
        "--nm",
        default=os.environ.get(
            "FR30_NM",
            os.path.join(
                os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"),
                "bin",
                "fr30-elf-nm",
            ),
        ),
    )
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    for label, path in [("stock", args.stock), ("cand", args.cand), ("elf", args.elf), ("nm", args.nm)]:
        if not os.path.exists(path):
            print(f"FAIL: check_mmio_loop_loads: missing {label}: {path}")
            return 1

    hits = check_source_mmio_volatile(root)

    bounds = load_stock_bounds(root)
    c_bounds = load_elf_bounds(args.elf, args.nm)

    name_to_src = {}
    for p in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        head = open(p, encoding="utf-8", errors="replace").read(2000)
        m = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", head)
        if m:
            nm, va = m.group(1), int(m.group(2), 16)
            if va in bounds and nm in c_bounds:
                name_to_src[nm] = (os.path.relpath(p, root), va)

    fw_s = open(args.stock, "rb").read()
    frdis.FW = fw_s
    stock_loops = {}
    for nm, (rel, va) in name_to_src.items():
        lo, hi = bounds[va]
        insns, adj, sccs, rc = build_cfg_and_sccs(va, lo, hi, len(fw_s))
        if sccs:
            stock_loops[nm] = summarize_sccs(insns, adj, sccs, rc)

    fw_c = open(args.cand, "rb").read()
    frdis.FW = fw_c
    for nm, sl in sorted(stock_loops.items()):
        cva, chi = c_bounds[nm]
        c_insns, c_adj, c_sccs, c_rc = build_cfg_and_sccs(cva, cva, chi, len(fw_c))
        cl = summarize_sccs(c_insns, c_adj, c_sccs, c_rc)
        rel = name_to_src[nm][0]

        # 3. Pure stack-counter busy-wait delay loops
        s_delay = [
            x for x in sl
            if (not x["has_call"]) and x["fixed_loads"] == 0 and x["varying_loads"] == 0
            and x["nonstk_stores"] == 0 and x["stack_loads"] > 0 and x["stack_stores"] > 0
        ]
        c_delay = [
            x for x in cl
            if (not x["has_call"]) and x["fixed_loads"] == 0 and x["varying_loads"] == 0
            and x["nonstk_stores"] == 0
        ]
        if len(s_delay) > len(c_delay):
            hits.append(
                f"[DELAY_LOOP_DELETED] {rel}: stock has {len(s_delay)} pure stack busy-wait "
                f"delay loop(s), candidate has {len(c_delay)}"
            )

        # 4. Fixed-address read-only poll/timeout-poll loops deleted
        s_poll = [
            x for x in sl
            if (not x["has_call"]) and x["fixed_loads"] > 0
            and x["varying_loads"] == 0 and x["nonstk_stores"] == 0
        ]
        c_poll = [
            x for x in cl
            if (not x["has_call"]) and x["fixed_loads"] > 0
        ]
        if len(s_poll) > len(c_poll) and len(cl) < len(sl):
            hits.append(
                f"[POLL_LOOP_DELETED] {rel}: stock has {len(s_poll)} fixed-addr read-only "
                f"poll loop(s) (total loops={len(sl)}), candidate has {len(c_poll)} "
                f"(total loops={len(cl)})"
            )

        # 5. Direct MMIO loads inside any stock loop
        s_mmio = set()
        for x in sl:
            s_mmio |= x["direct_mmio_loads"]
        if s_mmio:
            c_has_nonstk_loop_load = any(
                (x["fixed_loads"] + x["varying_loads"]) > 0 for x in cl
            )
            if not c_has_nonstk_loop_load:
                hits.append(
                    f"[MMIO_LOOP_LOAD_HOISTED] {rel}: stock repeats direct MMIO load(s) "
                    f"{[hex(a) for a in sorted(s_mmio)]} in a loop, candidate has no non-stack loop load"
                )

    if hits:
        print(
            f"FAIL: check_mmio_loop_loads: {len(hits)} violation(s) "
            f"(checked {len(name_to_src)} functions, {len(stock_loops)} with stock loops)"
        )
        for h in hits:
            print("  " + h)
        return 1

    print(
        f"PASS: check_mmio_loop_loads: 0 non-volatile MMIO / lost loop-load violations "
        f"(checked {len(name_to_src)} functions, {len(stock_loops)} with stock loops)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
