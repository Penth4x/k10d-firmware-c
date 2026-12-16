#!/usr/bin/env python3
"""check_io_write_counts.py -- lost-write guard for fixed non-RAM/SDRAM addresses (on-chip I/O, NOR flash, MMIO).

Two modes:
  1. Gate / ELF mode (`--elf ELF`):
     Compares candidate ELF disassembly (via `fr30-elf-nm -nS` + `fr30-elf-objdump -d`) against stock FWDC162B.BIN
     across ALL 42 RAM-flasher routines (`cpu/src/000_ram_flasher/ramflash_*.c`) AND all ~16,000 main-ROM C
     functions (`cpu/src/*/*.c`).

     Why ELF mode? It catches BOTH Ghidra dead-store elimination (dropped writes in C source, e.g. AMD flash
     erase `AA 55 80 AA 55 30` collapsed to `AA 55 30`) AND GCC `-Os` collapsing non-volatile writes in codegen.
     Never requires a literal `ldi` on the GCC side (GCC often hoists base registers or uses `@(r13,rX)`):
     - For RAM-flasher routines: compares total non-frame stores per routine (same boundaries as
       `check_flasher_stores.py`, excluding `DEAD_IN_STOCK` and the 0x800019fc switch offset table).
     - For main-ROM functions: follows stock control flow stopped at other catalogued function entries (excluding
       data/jump tables), identifies fixed non-RAM/SDRAM stores (`0x10..0x0fff` on-chip I/O, `0x10000000..0x1fffffff`
       NOR flash command regs, `0x40000000..0x5fffffff` ASIC/GPIO/SD/OSDC/keyport, `0x66000000..0x68ffffff` external
       peripherals; explicitly excluding lowram `0x1000..0xfffff`, SDRAM `0x6a..`, SRAM `0x6b..`, WRAM `0x80..`), and
       compares Tarjan-SCC condensation DAG max-path non-frame stores on both sides. Using the condensation DAG
       credits both loop-body and post-loop exit stores while taking `max()` across mutually exclusive branches so
       GCC tail-merging of `if/else`/`switch` stores produces zero false positives.

     Exits 0 on PASS, 1 on any lost-write violation, 2 on missing inputs/tools.

  2. Self-test mode (`--self-test [--known-bad-elf ELF]`):
     Verifies Tarjan-SCC DAG logic (including AMD flash erase/program/autoselect lost-write fixtures and
     tail-merged if/else zero-FP fixture) and, when `--known-bad-elf` is supplied, asserts that a pre-fix ELF
     triggers violations on the expected flasher / ROM routines.

  3. Legacy C-source mode (no `--elf`, e.g. `K10D_TREE=companion python3 scripts/check_io_write_counts.py [min]`):
     Preserved for companion-tree source-only inspection.
"""
import argparse
import bisect
import glob
import os
import re
import subprocess
import sys
import tempfile
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

FLASHER_ROM = 0x10008154
FLASHER_VMA = 0x80000448
FLASHER_LEN = 0x1a00
FLASHER_CODE_END = 0x800019fa
DEAD_IN_STOCK = (0x80000574, 0x80000596)

BITOPS = frozenset(("borl", "borh", "bandl", "bandh", "beorl", "beorh"))
STORE_OP = frozenset(("st", "sth", "stb"))
DMOV_OP = frozenset(("dmov", "dmovh", "dmovb"))

IOLHS = re.compile(
    r"(?:\b_?DAT_00000[0-9a-f]{3}|\b[bcu]Ram00000[0-9a-f]{3}|"
    r"\bIO(?:8|16|32)\(0x[0-9a-f]{1,3}\)|\bBITS8\(0x[0-9a-f]{1,3}\)\.b\d)\s*(?:[|&^+-]?=)(?!=)"
)


def is_non_ram_fixed(a: int) -> bool:
    """True for K10D fixed non-RAM/SDRAM addresses (on-chip I/O, NOR flash cmd space, external peripherals)."""
    return (
        (0x10 <= a < 0x1000)
        or (0x10000000 <= a < 0x20000000)
        or (0x40000000 <= a < 0x60000000)
        or (0x66000000 <= a < 0x69000000)
    )


def dag_max_counts(entry, edges, bb_nf, bb_fixed):
    """Compute max non-frame stores and per-address max fixed stores along any path via Tarjan SCC condensation DAG."""
    reach = set()
    stk = [entry]
    while stk:
        u = stk.pop()
        if u in reach:
            continue
        reach.add(u)
        for v in edges.get(u, ()):
            if v not in reach:
                stk.append(v)

    index_counter = 0
    index = {}
    lowlink = {}
    on_stack = set()
    tstack = []
    sccs = []
    node_to_scc = {}

    for start in list(reach):
        if start in index:
            continue
        call_stk = [(start, 0)]
        index[start] = lowlink[start] = index_counter
        index_counter += 1
        tstack.append(start)
        on_stack.add(start)
        while call_stk:
            u, i = call_stk[-1]
            nbrs = [v for v in edges.get(u, ()) if v in reach]
            if i < len(nbrs):
                call_stk[-1] = (u, i + 1)
                v = nbrs[i]
                if v not in index:
                    index[v] = lowlink[v] = index_counter
                    index_counter += 1
                    tstack.append(v)
                    on_stack.add(v)
                    call_stk.append((v, 0))
                elif v in on_stack:
                    if index[v] < lowlink[u]:
                        lowlink[u] = index[v]
            else:
                call_stk.pop()
                if call_stk:
                    parent = call_stk[-1][0]
                    if lowlink[u] < lowlink[parent]:
                        lowlink[parent] = lowlink[u]
                if lowlink[u] == index[u]:
                    cid = len(sccs)
                    comp = []
                    while True:
                        w = tstack.pop()
                        on_stack.remove(w)
                        node_to_scc[w] = cid
                        comp.append(w)
                        if w == u:
                            break
                    sccs.append(comp)

    all_addrs = set()
    for u in reach:
        all_addrs.update(bb_fixed.get(u, ()))

    def internal_dag_max(comp):
        if len(comp) == 1:
            u = comp[0]
            uf = bb_fixed.get(u, {})
            return bb_nf.get(u, 0), sum(uf.values()), dict(uf)
        cset = set(comp)
        centry = comp[0]
        if entry in cset:
            centry = entry
        else:
            for u in reach:
                if u not in cset:
                    for v in edges.get(u, ()):
                        if v in cset:
                            centry = v
                            break
        col = defaultdict(int)
        dedges = defaultdict(list)
        ord_ = []
        dfs = [(centry, 0)]
        col[centry] = 1
        while dfs:
            u, idx = dfs[-1]
            nbrs = [v for v in edges.get(u, ()) if v in cset]
            if idx < len(nbrs):
                dfs[-1] = (u, idx + 1)
                v = nbrs[idx]
                if col[v] == 0:
                    col[v] = 1
                    dedges[u].append(v)
                    dfs.append((v, 0))
                elif col[v] == 2:
                    dedges[u].append(v)
            else:
                col[u] = 2
                ord_.append(u)
                dfs.pop()
        dpn, dpf = {}, {}
        caddrs = set()
        for u in ord_:
            caddrs.update(bb_fixed.get(u, ()))
        dpa = {a: {} for a in caddrs}
        for u in ord_:
            sc = dedges.get(u, ())
            dpn[u] = bb_nf.get(u, 0) + (max(dpn[v] for v in sc) if sc else 0)
            uf = bb_fixed.get(u, {})
            dpf[u] = sum(uf.values()) + (max(dpf[v] for v in sc) if sc else 0)
            for a in caddrs:
                dpa[a][u] = uf.get(a, 0) + (max(dpa[a][v] for v in sc) if sc else 0)
        return (
            dpn.get(centry, 0),
            dpf.get(centry, 0),
            {a: dpa[a][centry] for a in caddrs if dpa[a].get(centry, 0) > 0},
        )

    scc_nf = {}
    scc_fix = {}
    scc_addr = {}
    scc_edges = defaultdict(set)
    for cid, comp in enumerate(sccs):
        scc_nf[cid], scc_fix[cid], scc_addr[cid] = internal_dag_max(comp)
        for u in comp:
            for v in edges.get(u, ()):
                if v in node_to_scc:
                    vc = node_to_scc[v]
                    if vc != cid:
                        scc_edges[cid].add(vc)

    dp_nf = {}
    dp_fix = {}
    dp_addr = {a: {} for a in all_addrs}
    for cid in range(len(sccs)):
        sc = scc_edges.get(cid, ())
        dp_nf[cid] = scc_nf[cid] + (max(dp_nf[v] for v in sc) if sc else 0)
        dp_fix[cid] = scc_fix[cid] + (max(dp_fix[v] for v in sc) if sc else 0)
        sa = scc_addr[cid]
        for a in all_addrs:
            dp_addr[a][cid] = sa.get(a, 0) + (max(dp_addr[a][v] for v in sc) if sc else 0)

    ecid = node_to_scc[entry]
    max_addr = {a: dp_addr[a][ecid] for a in all_addrs if dp_addr[a].get(ecid, 0) > 0}
    return dp_nf[ecid], dp_fix[ecid], max_addr


def _width_mask(op: str) -> int:
    if op in ("stb", "dmovb"):
        return 0xff
    if op in ("sth", "dmovh"):
        return 0xffff
    return 0xffffffff


def parse_cand_elf_dag(elf_path: str, nm_path: str, objdump_path: str):
    """Parse candidate ELF via nm -nS + objdump -d -> {sym: (tot_nf, tot_fix, max_nf, max_fix, max_addr, imms)}."""
    nm_out = subprocess.run([nm_path, "-nS", elf_path], capture_output=True, text=True, check=True).stdout
    fn_ranges = []
    for line in nm_out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t", "W", "w"):
            va, sz = int(p[0], 16), int(p[1], 16)
            if sz > 0:
                fn_ranges.append((va, va + sz, p[3]))
    fn_ranges.sort()
    starts = [r[0] for r in fn_ranges]

    out = subprocess.run([objdump_path, "-d", elf_path], capture_output=True, text=True, check=True).stdout
    insn_re = re.compile(r"^\s*([0-9a-f]+):\s+(?:[0-9a-f]{2}\s+)+(\S+)(?:\s+(.*))?$")
    frame_re = re.compile(r"r1[45]\b")

    fn_insns = defaultdict(list)
    cur_name = None
    cur_start = cur_end = -1
    for line in out.splitlines():
        im = insn_re.match(line)
        if not im:
            continue
        pc = int(im.group(1), 16)
        if not (cur_name is not None and cur_start <= pc < cur_end):
            idx = bisect.bisect_right(starts, pc) - 1
            if idx >= 0 and fn_ranges[idx][0] <= pc < fn_ranges[idx][1]:
                cur_name = fn_ranges[idx][2]
                cur_start, cur_end = fn_ranges[idx][0], fn_ranges[idx][1]
            else:
                cur_name = None
                cur_start = cur_end = -1
                continue
        op = im.group(2)
        rest = re.sub(r"\s*<[^>]*>", "", (im.group(3) or "").split(";")[0]).strip()
        fn_insns[cur_name].append((pc, op, rest))

    res = {}
    for _, _, name in fn_ranges:
        insns = fn_insns.get(name)
        if not insns:
            res[name] = (0, Counter(), 0, 0, {}, set())
            continue
        insns.sort()
        total_nf = 0
        total_fixed = Counter()
        imms = set()
        regs = {}
        leaders = {insns[0][0]}
        pc_to_idx = {pc: i for i, (pc, _, _) in enumerate(insns)}
        insn_nf = {}
        insn_fix = {}
        for i, (pc, op, rest) in enumerate(insns):
            base_op = op.split(":")[0]
            delayed = op.endswith(":d")
            if base_op != "call" and base_op not in BITOPS and not op.startswith("btst"):
                if op.startswith(("b", "ret", "reti", "jmp")):
                    m_hex = re.search(r"\b([0-9a-f]{4,8})$", rest)
                    if m_hex:
                        tgt = int(m_hex.group(1), 16)
                        if tgt in pc_to_idx:
                            leaders.add(tgt)
                    nxt_i = i + (2 if delayed else 1)
                    if nxt_i < len(insns):
                        leaders.add(insns[nxt_i][0])

            if op in STORE_OP:
                parts = rest.split(",", 1)
                if len(parts) == 2 and not frame_re.search(parts[1]):
                    total_nf += 1
                    insn_nf[pc] = 1
                    addr_op = parts[1].strip()
                    m1 = re.fullmatch(r"@(r\d+)", addr_op)
                    m2 = re.fullmatch(r"@\((r13),(r\d+)\)", addr_op)
                    a = None
                    if m1 and m1.group(1) in regs:
                        a = regs[m1.group(1)]
                    elif m2 and m2.group(1) in regs and m2.group(2) in regs and regs[m2.group(2)] != 0:
                        a = (regs[m2.group(1)] + regs[m2.group(2)]) & 0xffffffff
                    if a is not None and is_non_ram_fixed(a):
                        total_fixed[a] += 1
                        insn_fix[pc] = a
            elif op in DMOV_OP:
                parts = rest.split(",", 1)
                if len(parts) == 2 and parts[1].strip().startswith("@0x"):
                    total_nf += 1
                    insn_nf[pc] = 1
                    a = int(parts[1].strip()[1:], 16)
                    if is_non_ram_fixed(a):
                        total_fixed[a] += 1
                        insn_fix[pc] = a
                elif len(parts) == 2 and parts[0].strip().startswith("@"):
                    regs.pop("r13", None)
            elif op in BITOPS:
                total_nf += 1
                insn_nf[pc] = 1
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    m1 = re.fullmatch(r"@(r\d+)", parts[1].strip())
                    if m1 and m1.group(1) in regs and is_non_ram_fixed(regs[m1.group(1)]):
                        total_fixed[regs[m1.group(1)]] += 1
                        insn_fix[pc] = regs[m1.group(1)]
            elif op == "xchb":
                total_nf += 1
                insn_nf[pc] = 1

            if op.startswith("ldi:"):
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    try:
                        v = int(parts[0].strip().lstrip("#"), 0) & 0xffffffff
                        regs[parts[1].strip()] = v
                        imms.add(v)
                        imms.add(v & 0xff)
                        imms.add(v & 0xffff)
                    except ValueError:
                        regs.pop(parts[1].strip(), None)
            elif op in ("cmp", "cmp2"):
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    src = parts[0].strip().lstrip("#")
                    if re.fullmatch(r"-?(?:0x[0-9a-f]+|\d+)", src):
                        try:
                            v = int(src, 0)
                            if op == "cmp2":
                                v -= 16
                            v &= 0xffffffff
                            imms.add(v)
                            imms.add(v & 0xff)
                            imms.add(v & 0xffff)
                        except ValueError:
                            pass
            elif op in ("lsl", "lsl2", "lsr", "lsr2", "asr", "asr2"):
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    src, dst = parts[0].strip().lstrip("#"), parts[1].strip()
                    if re.fullmatch(r"(?:0x[0-9a-f]+|\d+)", src):
                        sh = int(src, 0) + (16 if op.endswith("2") else 0)
                        if op.startswith("lsl") and sh < 32:
                            bitv = (1 << sh) & 0xffffffff
                            imms.add(bitv)
                            imms.add(bitv & 0xff)
                            imms.add(bitv & 0xffff)
                        if dst in regs:
                            if op.startswith("lsl"):
                                v = (regs[dst] << sh) & 0xffffffff
                            elif op.startswith("lsr"):
                                v = (regs[dst] & 0xffffffff) >> sh
                            else:
                                sv = regs[dst] if regs[dst] < 0x80000000 else regs[dst] - 0x100000000
                                v = (sv >> sh) & 0xffffffff
                            regs[dst] = v
                            imms.add(v)
                            imms.add(v & 0xff)
                            imms.add(v & 0xffff)
                    elif dst in regs:
                        regs.pop(dst, None)
            elif op in ("eor", "sub") and "," in rest:
                p2 = [x.strip() for x in rest.split(",", 1)]
                if len(p2) == 2 and p2[0] == p2[1]:
                    regs[p2[1]] = 0
                    imms.add(0)
                elif len(p2) == 2:
                    regs.pop(p2[1], None)
            elif op == "mov":
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    src, dst = parts[0].strip(), parts[1].strip()
                    if src in regs:
                        regs[dst] = regs[src]
                    else:
                        regs.pop(dst, None)
            elif op in ("add", "addn", "add2"):
                parts = rest.split(",", 1)
                if len(parts) == 2:
                    src, dst = parts[0].strip(), parts[1].strip()
                    if (src.startswith("#") or re.fullmatch(r"-?(?:0x[0-9a-f]+|\d+)", src)) and dst in regs:
                        try:
                            val = int(src.lstrip("#"), 0)
                            if op == "add2":
                                val -= 16
                            v = (regs[dst] + val) & 0xffffffff
                            regs[dst] = v
                            imms.add(v)
                            imms.add(v & 0xff)
                            imms.add(v & 0xffff)
                        except ValueError:
                            regs.pop(dst, None)
                    elif src in regs and dst in regs:
                        v = (regs[dst] + regs[src]) & 0xffffffff
                        regs[dst] = v
                        imms.add(v)
                        imms.add(v & 0xff)
                        imms.add(v & 0xffff)
                    else:
                        regs.pop(dst, None)
            elif op.startswith("call"):
                for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                    regs.pop(r, None)
            elif op not in STORE_OP and op not in BITOPS and op != "cmp":
                if "," in rest:
                    dst = rest.rsplit(",", 1)[1].strip()
                    if re.fullmatch(r"r\d+", dst):
                        regs.pop(dst, None)

        sorted_leaders = sorted(leaders)
        bb_nf = {}
        bb_fixed = {}
        edges = defaultdict(list)
        for bi, bstart in enumerate(sorted_leaders):
            si = pc_to_idx[bstart]
            ei = pc_to_idx[sorted_leaders[bi + 1]] if bi + 1 < len(sorted_leaders) else len(insns)
            nf_b = 0
            fix_b = Counter()
            for j in range(si, ei):
                jpc = insns[j][0]
                if jpc in insn_nf:
                    nf_b += 1
                if jpc in insn_fix:
                    fix_b[insn_fix[jpc]] += 1
            bb_nf[bstart] = nf_b
            bb_fixed[bstart] = fix_b
            ctrl_i = ei - 2 if (ei - 2 >= si and insns[ei - 2][1].endswith(":d")) else ei - 1
            _, cop, crest = insns[ctrl_i]
            cbase = cop.split(":")[0]
            fall = sorted_leaders[bi + 1] if bi + 1 < len(sorted_leaders) else None
            if cop.startswith(("ret", "reti")):
                pass
            elif cop.startswith("jmp"):
                for lb in sorted_leaders:
                    if lb > bstart:
                        edges[bstart].append(lb)
            elif cop.startswith("bra"):
                m_hex = re.search(r"\b([0-9a-f]{4,8})$", crest)
                if m_hex and int(m_hex.group(1), 16) in leaders:
                    edges[bstart].append(int(m_hex.group(1), 16))
            elif cop.startswith("b") and cbase not in BITOPS and not cop.startswith("btst"):
                m_hex = re.search(r"\b([0-9a-f]{4,8})$", crest)
                if m_hex and int(m_hex.group(1), 16) in leaders:
                    edges[bstart].append(int(m_hex.group(1), 16))
                if fall is not None:
                    edges[bstart].append(fall)
            else:
                if fall is not None:
                    edges[bstart].append(fall)

        c_max_nf, c_max_fix, c_max_addr = dag_max_counts(insns[0][0], edges, bb_nf, bb_fixed)
        res[name] = (total_nf, total_fixed, c_max_nf, c_max_fix, c_max_addr, imms)
    return res


def analyze_stock_dag(frdis_mod, entry: int, lo: int, hi: int, other_entries: set, limit: int = 0x10000):
    """Build stock CFG + register propagation -> (total_nf, total_fixed, max_nf, max_fix, max_addr, imm_writes)."""
    succs = defaultdict(list)
    nf_insns = set()
    fixed_insns = {}
    imm_writes = set()  # (addr, val, width_mask)
    todo = [(entry, {})]
    visited = set()
    bound = None

    while todo:
        pc, regs = todo.pop()
        tables = {}
        while lo <= pc <= hi and pc not in visited and len(visited) < limit:
            if pc != entry and pc in other_entries:
                break
            visited.add(pc)
            try:
                t, L = frdis_mod.dis1(pc)
            except Exception:
                break
            t_clean = re.sub(r" <[^>]*>", "", t).strip()
            parts = t_clean.split(None, 1)
            op = parts[0]
            rest = parts[1] if len(parts) > 1 else ""
            base_op = op.split(":")[0]
            delayed = op.endswith(":d")

            def check_st(spc, st_txt, rmap):
                sc = re.sub(r" <[^>]*>", "", st_txt).strip()
                sp = sc.split(None, 1)
                sop, srest = sp[0], (sp[1] if len(sp) > 1 else "")
                if sop in STORE_OP:
                    ops = [x.strip() for x in srest.split(",", 1)]
                    if len(ops) == 2 and not re.search(r"r1[45]\b", ops[1]):
                        nf_insns.add(spc)
                        m1 = re.fullmatch(r"@(r\d+)", ops[1])
                        m2 = re.fullmatch(r"@\((r13),(r\d+)\)", ops[1])
                        a = None
                        if m1 and m1.group(1) in rmap:
                            a = rmap[m1.group(1)]
                        elif m2 and m2.group(1) in rmap and m2.group(2) in rmap and rmap[m2.group(2)] != 0:
                            a = (rmap[m2.group(1)] + rmap[m2.group(2)]) & 0xffffffff
                        if a is not None and is_non_ram_fixed(a):
                            fixed_insns[spc] = a
                            if ops[0] in rmap:
                                wm = _width_mask(sop)
                                imm_writes.add((a, rmap[ops[0]] & wm, wm))
                elif sop in DMOV_OP:
                    ops = [x.strip() for x in srest.split(",", 1)]
                    if len(ops) == 2 and ops[1].startswith("@0x"):
                        nf_insns.add(spc)
                        a = int(ops[1][1:], 16)
                        if is_non_ram_fixed(a):
                            fixed_insns[spc] = a
                elif sop in BITOPS:
                    nf_insns.add(spc)
                    ops = [x.strip() for x in srest.split(",", 1)]
                    if len(ops) == 2:
                        m1 = re.fullmatch(r"@(r\d+)", ops[1])
                        if m1 and m1.group(1) in rmap and is_non_ram_fixed(rmap[m1.group(1)]):
                            fixed_insns[spc] = rmap[m1.group(1)]
                elif sop == "xchb":
                    nf_insns.add(spc)

            def upd_regs(st_txt, rmap):
                sc = re.sub(r" <[^>]*>", "", st_txt).strip()
                sp = sc.split(None, 1)
                sop, srest = sp[0], (sp[1] if len(sp) > 1 else "")
                lm = re.match(r"ldi:(?:8|20|32) #(-?0x[0-9a-f]+|-?\d+),(r\d+)$", sc)
                if lm:
                    rmap[lm.group(2)] = int(lm.group(1), 0) & 0xffffffff
                    return
                if sop == "mov":
                    ops = [x.strip() for x in srest.split(",", 1)]
                    if len(ops) == 2 and re.fullmatch(r"r\d+", ops[1]):
                        if ops[0] in rmap:
                            rmap[ops[1]] = rmap[ops[0]]
                        else:
                            rmap.pop(ops[1], None)
                        return
                if sop in ("add", "addn", "add2"):
                    ops = [x.strip() for x in srest.split(",", 1)]
                    if len(ops) == 2 and re.fullmatch(r"r\d+", ops[1]):
                        if ops[0].startswith("#") and ops[1] in rmap:
                            try:
                                v = int(ops[0][1:], 0)
                                if sop == "add2":
                                    v -= 16
                                rmap[ops[1]] = (rmap[ops[1]] + v) & 0xffffffff
                            except ValueError:
                                rmap.pop(ops[1], None)
                        elif ops[0] in rmap and ops[1] in rmap:
                            rmap[ops[1]] = (rmap[ops[1]] + rmap[ops[0]]) & 0xffffffff
                        else:
                            rmap.pop(ops[1], None)
                        return
                if sop in DMOV_OP and srest.startswith("@"):
                    rmap.pop("r13", None)
                    return
                if sop not in STORE_OP and sop not in BITOPS and sop != "cmp":
                    m_dst = re.search(r",(r\d+)$", sc)
                    if m_dst:
                        rmap.pop(m_dst.group(1), None)

            check_st(pc, t, regs)

            dL = 0
            if delayed:
                try:
                    dt, dL = frdis_mod.dis1(pc + L)
                    check_st(pc + L, dt, regs)
                    upd_regs(dt, regs)
                    if (pc + L) in nf_insns:
                        nf_insns.add(pc)
                    if (pc + L) in fixed_insns and pc not in fixed_insns:
                        fixed_insns[pc] = fixed_insns[pc + L]
                except Exception:
                    dL = 0

            if op.startswith(("ret", "reti")):
                break

            cm = re.match(r"cmp #(\d+|0x[0-9a-f]+),(r\d+)$", t_clean) or re.match(r"cmp (r\d+),(r\d+)$", t_clean)
            if cm:
                v = cm.group(1)
                bound = int(v, 0) if not v.startswith("r") else regs.get(v)
            tm = re.match(r"ld @\((r\d+),(r\d+)\),(r\d+)$", t_clean)
            if tm and tm.group(1) in regs:
                tables[tm.group(3)] = regs[tm.group(1)]

            nxt = pc + L + dL
            if base_op == "call":
                for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                    regs.pop(r, None)
                succs[pc].append(nxt)
                pc = nxt
                continue

            jm = re.match(r"jmp(?::d)? @(r\d+)$", t_clean)
            if jm and jm.group(1) in tables:
                tb = tables[jm.group(1)]
                if bound is not None and 0 < bound <= 1024:
                    for i in range(bound + 1):
                        try:
                            e = frdis_mod.r32(tb + 4 * i)
                        except Exception:
                            break
                        if lo <= e <= hi and e % 2 == 0 and e not in other_entries:
                            succs[pc].append(e)
                            todo.append((e, dict(regs)))
                else:
                    for i in range(512):
                        try:
                            e = frdis_mod.r32(tb + 4 * i)
                        except Exception:
                            break
                        if not (lo <= e <= hi and e % 2 == 0 and entry <= e < hi and e not in other_entries):
                            break
                        succs[pc].append(e)
                        todo.append((e, dict(regs)))
                break
            if jm and jm.group(1) in regs:
                tgt = regs[jm.group(1)]
                if tgt not in other_entries and lo <= tgt <= hi:
                    succs[pc].append(tgt)
                    todo.append((tgt, dict(regs)))
                break
            if op.startswith("jmp") or (
                op.startswith("b") and "@" in t_clean and base_op not in BITOPS and not op.startswith("btst")
            ):
                break

            bm = re.search(r"0x([0-9a-f]+)$", t_clean)
            if op.startswith("bra") and bm:
                tgt = int(bm.group(1), 16)
                if tgt not in other_entries and lo <= tgt <= hi:
                    succs[pc].append(tgt)
                    todo.append((tgt, dict(regs)))
                break
            if op.startswith("b") and bm and base_op not in BITOPS and not op.startswith("btst"):
                tgt = int(bm.group(1), 16)
                if tgt not in other_entries and lo <= tgt <= hi:
                    succs[pc].append(tgt)
                    todo.append((tgt, dict(regs)))
                succs[pc].append(nxt)
                pc = nxt
                continue

            upd_regs(t, regs)
            succs[pc].append(nxt)
            pc = nxt

    bb_nf = {pc: (1 if pc in nf_insns else 0) for pc in visited}
    bb_fix = {pc: ({fixed_insns[pc]: 1} if pc in fixed_insns else {}) for pc in visited}
    clean_edges = {u: [v for v in vs if v in visited] for u, vs in succs.items()}
    s_max_nf, s_max_fix, s_max_addr = dag_max_counts(entry, clean_edges, bb_nf, bb_fix)
    return len(nf_insns), Counter(fixed_insns.values()), s_max_nf, s_max_fix, s_max_addr, imm_writes


def check_elf(elf_path: str, stock_path: str, root: str, nm_path: str, objdump_path: str):
    """Run firmware-wide ELF lost-write check. Returns (flasher_violations, rom_violations, n_flasher, n_rom)."""
    import frdis  # noqa: E402

    cand = parse_cand_elf_dag(elf_path, nm_path, objdump_path)

    # 1. RAM flasher (exact same 42 routines as check_flasher_stores.py)
    flasher_dir = os.path.join(root, "cpu", "src", "000_ram_flasher")
    named = sorted(
        int(re.search(r"ramflash_([0-9a-f]{8})\.c$", f).group(1), 16)
        for f in glob.glob(os.path.join(flasher_dir, "ramflash_*.c"))
    )
    bounds = sorted(set(named) | set(DEAD_IN_STOCK)) + [FLASHER_CODE_END]
    rom = open(stock_path, "rb").read()
    off = FLASHER_ROM - 0x10000000
    with tempfile.NamedTemporaryFile(suffix=".bin") as tf:
        tf.write(rom[off : off + FLASHER_LEN])
        tf.flush()
        sdis = subprocess.run(
            [objdump_path, "-D", "-b", "binary", "-m", "fr30", "-EB", f"--adjust-vma={FLASHER_VMA:#x}", tf.name],
            capture_output=True,
            text=True,
            check=True,
        ).stdout
    by_addr = {}
    for line in sdis.splitlines():
        m = re.match(r"\s*([0-9a-f]{8}):", line)
        if m:
            by_addr.setdefault(int(m.group(1), 16), line)

    store_re = re.compile(r"\t(st|sth|stb)\s+(r\d+|rp|ps),(@\S+)")
    frame_re = re.compile(r"r1[45]\b")
    flasher_viols = []
    for addr in named:
        end = bounds[bounds.index(addr) + 1]
        s_cnt = sum(
            1
            for k, l in by_addr.items()
            if addr <= k < end and (m := store_re.search(l)) and not frame_re.search(m.group(3))
        )
        sym = f"_ramflash_{addr:08x}__abi_body" if f"_ramflash_{addr:08x}__abi_body" in cand else f"_ramflash_{addr:08x}"
        if sym not in cand:
            flasher_viols.append((f"ramflash_{addr:08x}", addr, s_cnt, 0))
            continue
        c_cnt = cand[sym][0]
        if c_cnt < s_cnt:
            flasher_viols.append((f"ramflash_{addr:08x}", addr, s_cnt, c_cnt))

    # 2. Main ROM (~16,000 functions)
    all_entries = set()
    c_funcs = []
    for p in sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c"))):
        if "/000_ram_flasher/" in p:
            continue
        head = open(p, errors="replace").read(400)
        m = re.search(r"@k10d (\w+) @ 0x([0-9a-fA-F]+)", head)
        if not m:
            continue
        name, va = m.group(1), int(m.group(2), 16)
        if 0x10000000 <= va < 0x10840000:
            all_entries.add(va)
            c_funcs.append((va, name, os.path.relpath(p, root)))

    tsv = os.path.join(HERE, "data", "stock_functions.tsv")
    if os.path.isfile(tsv):
        for line in open(tsv):
            if not line.startswith("#"):
                parts = line.split()
                if len(parts) >= 2:
                    all_entries.add(int(parts[1], 16))

    rom_viols = []
    val_viols = []
    checked = 0
    for va, name, rel in c_funcs:
        sym = f"_{name}__abi_body" if f"_{name}__abi_body" in cand else f"_{name}"
        if sym not in cand:
            continue
        checked += 1
        c_tot_nf, _, c_max_nf, c_max_fix, c_max_addr, c_imms = cand[sym]
        s_tot_nf, _, s_max_nf, s_max_fix, s_max_addr, s_imm_writes = analyze_stock_dag(
            frdis, va, 0x10000000, 0x10840000, all_entries
        )
        if s_max_fix > 0 and c_max_nf < s_max_nf:
            rom_viols.append((s_max_nf - c_max_nf, s_max_nf, c_max_nf, name, va, rel, s_max_addr, c_max_addr))
        if s_imm_writes:
            missing_vals = sorted(
                {(a, v) for (a, v, _wm) in s_imm_writes if v not in c_imms}
            )
            if missing_vals:
                val_viols.append((len(missing_vals), s_tot_nf, c_tot_nf, name, va, rel, missing_vals))

    rom_viols.sort(reverse=True)
    val_viols.sort(reverse=True)
    return flasher_viols, rom_viols, val_viols, len(named), checked


def run_self_test(known_bad_elf, stock_path, root, nm_path, objdump_path) -> int:
    # 1. Synthetic DAG unit tests:
    # (a) Straight-line AMD flash erase AA 55 80 AA 55 30 (6 stores) vs collapsed AA 55 30 (3 stores)
    s_edges = {0: [1], 1: [2], 2: [3], 3: [4], 4: [5]}
    s_nf = {i: 1 for i in range(6)}
    s_fix = {0: {0x10000aaa: 1}, 1: {0x10000554: 1}, 2: {0x10000aaa: 1}, 3: {0x10000aaa: 1}, 4: {0x10000554: 1}, 5: {}}
    sm_nf, sm_fix, sm_addr = dag_max_counts(0, s_edges, s_nf, s_fix)
    assert (sm_nf, sm_fix, sm_addr[0x10000aaa], sm_addr[0x10000554]) == (6, 5, 3, 2), (sm_nf, sm_fix, sm_addr)

    c_edges = {0: [1], 1: [2]}
    c_nf = {0: 1, 1: 1, 2: 1}
    c_fix = {0: {0x10000aaa: 1}, 1: {0x10000554: 1}, 2: {}}
    cm_nf, cm_fix, _ = dag_max_counts(0, c_edges, c_nf, c_fix)
    assert cm_nf < sm_nf and (cm_nf, cm_fix) == (3, 2)

    # (b) Tail-merged if/else (stock has 2 mutually-exclusive stores; GCC has 1 shared store) -> MUST NOT fail
    if_edges = {0: [1, 2], 1: [3], 2: [3]}
    if_nf = {0: 0, 1: 1, 2: 1, 3: 0}
    if_fix = {0: {}, 1: {0x40030000: 1}, 2: {0x40030000: 1}, 3: {}}
    im_nf, im_fix, _ = dag_max_counts(0, if_edges, if_nf, if_fix)
    assert (im_nf, im_fix) == (1, 1), (im_nf, im_fix)

    # (c) GCC while-loop layout (entry -> hdr -> body -> hdr, hdr -> exit) credits BOTH body and exit stores
    lp_edges = {0: [1], 1: [2, 3], 2: [1]}
    lp_nf = {0: 3, 1: 0, 2: 1, 3: 1}
    lp_fix = {0: {0x48: 1, 0x4e: 2}, 1: {}, 2: {0x4e: 1}, 3: {0x4e: 1}}
    lm_nf, lm_fix, lm_addr = dag_max_counts(0, lp_edges, lp_nf, lp_fix)
    assert (lm_nf, lm_fix, lm_addr[0x4e]) == (5, 5, 4), (lm_nf, lm_fix, lm_addr)

    # (d) Address classifier: non-RAM vs RAM/SDRAM
    assert is_non_ram_fixed(0x4e) and is_non_ram_fixed(0x10000aaa) and is_non_ram_fixed(0x50000106)
    assert is_non_ram_fixed(0x401c0000) and is_non_ram_fixed(0x67000000)
    assert not is_non_ram_fixed(0x0) and not is_non_ram_fixed(0x80004000)
    assert not is_non_ram_fixed(0x6a001000) and not is_non_ram_fixed(0x6b001000)

    # 2. Optional known-BAD pre-f012e1a6 ELF fixture verification
    if known_bad_elf:
        f_viols, r_viols, v_viols, _, _ = check_elf(known_bad_elf, stock_path, root, nm_path, objdump_path)
        got_flash = {v[0] for v in f_viols}
        need_flash = {"ramflash_800004e6", "ramflash_80000508", "ramflash_800005e4"}
        if not need_flash.issubset(got_flash):
            print(f"FAIL self-test: known-BAD ELF missed flasher routines: expected {sorted(need_flash)}, got {sorted(got_flash)}")
            return 1
        got_rom = {v[3] for v in r_viols}
        need_rom = {"FUN_100f074e", "FUN_100f0770", "FUN_100f07dc"}
        if not need_rom.issubset(got_rom):
            print(f"FAIL self-test: known-BAD ELF missed main-ROM flash routines: expected {sorted(need_rom)}, got {sorted(got_rom)}")
            return 1
        got_val = {v[3] for v in v_viols}
        need_val = {"initialize_peripheral_register_block", "init_spi_register_table_15"}
        if not need_val.issubset(got_val):
            print(f"FAIL self-test: known-BAD ELF missed deleted strap-branch routines: expected {sorted(need_val)}, got {sorted(got_val)}")
            return 1
        print(
            f"PASS self-test: synthetic DAG/addr tests OK + known-BAD ELF flagged "
            f"flasher={sorted(got_flash)}, rom={sorted(got_rom)}, dropped-const={sorted(got_val)}"
        )
    else:
        print("PASS self-test: synthetic DAG/addr tests OK")
    return 0


def run_legacy_source_mode(minmiss: int) -> int:
    from k10d_tree import TREE, FUNCS_TSV  # noqa: E402
    import frdis  # noqa: E402

    def stock_io_writes(va, end):
        n = 0
        R = {}
        pc = va
        while pc < end:
            try:
                t, L = frdis.dis1(pc)
            except Exception:
                break
            k, _, _, _ = frdis.flow(pc)
            op = t.split(None, 1)[0].split(":")[0]
            ops = [x.strip() for x in t.split(None, 1)[1].split(",", 1)] if " " in t else []
            if op == "ldi" and len(ops) == 2:
                m = re.match(r"#(0x[0-9a-f]+|\d+)", ops[0])
                R[ops[1]] = int(m.group(1), 0) if m else None
            elif op in DMOV_OP and len(ops) == 2 and ops[1].startswith("@0x"):
                n += 1
            elif op in STORE_OP and len(ops) == 2:
                m = re.fullmatch(r"@(r\d+)", ops[1])
                if m and R.get(m.group(1)) is not None and R[m.group(1)] < 0x1000:
                    n += 1
            elif op in BITOPS and len(ops) == 2:
                m = re.fullmatch(r"@(r\d+)", ops[1])
                if m and R.get(m.group(1)) is not None and R[m.group(1)] < 0x1000:
                    n += 1
            if k in ("ret", "jmp") and pc + L >= end:
                break
            pc += L
        return n

    S = sorted({int(l.split()[1], 16) for l in open(os.path.join(HERE, "data", FUNCS_TSV)) if not l.startswith("#")})
    nxt = {a: b for a, b in zip(S, S[1:])}
    rows = []
    for p in sorted(glob.glob(os.path.join(DEFAULT_ROOT, TREE, "src", "*", "*.c"))):
        t = open(p, errors="replace").read()
        m = re.search(r"@k10d (\w+) @ 0x([0-9a-f]+)", t[:600])
        if not m:
            continue
        va = int(m.group(2), 16)
        s = stock_io_writes(va, nxt.get(va, va + 0x400))
        body = re.sub(r"/\*.*?\*/", "", t[t.find("{") :], flags=re.S)
        c = len(IOLHS.findall(body))
        if s - c >= minmiss:
            rows.append((s - c, s, c, os.path.relpath(p, DEFAULT_ROOT)))
    rows.sort(reverse=True)
    for d, s, c, p in rows:
        print("%4d missing  stock %4d  C %4d  %s" % (d, s, c, p))
    print("%d functions with fewer I/O writes in C than in stock" % len(rows))
    return 0


def main() -> int:
    tc = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
    ap = argparse.ArgumentParser(description="Firmware-wide lost-write check for fixed non-RAM/SDRAM addresses.")
    ap.add_argument("--elf", help="Candidate ELF path (enables HARD gate ELF mode)")
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN", help="Stock firmware binary")
    ap.add_argument("--root", default=DEFAULT_ROOT, help="Repository root")
    ap.add_argument("--nm", default=os.path.join(tc, "bin", "fr30-elf-nm"))
    ap.add_argument("--objdump", default=os.path.join(tc, "bin", "fr30-elf-objdump"))
    ap.add_argument("--self-test", action="store_true", help="Run built-in synthetic + optional known-BAD ELF self-test")
    ap.add_argument("--known-bad-elf", help="Pre-fix ELF fixture for --self-test")
    ap.add_argument("min_missing", nargs="?", type=int, default=1, help="Legacy C-source mode threshold")
    args = ap.parse_args()

    if args.self_test:
        return run_self_test(args.known_bad_elf, args.stock, os.path.abspath(args.root), args.nm, args.objdump)

    if not args.elf:
        return run_legacy_source_mode(args.min_missing)

    for label, path in [("ELF", args.elf), ("stock", args.stock), ("nm", args.nm), ("objdump", args.objdump)]:
        if not os.path.isfile(path):
            print(f"FAIL: check_io_write_counts.py: {label} not found: {path}")
            return 2

    flasher_viols, rom_viols, val_viols, n_flasher, n_rom = check_elf(
        args.elf, args.stock, os.path.abspath(args.root), args.nm, args.objdump
    )
    total_viols = len(flasher_viols) + len(rom_viols) + len(val_viols)
    for name, addr, s_cnt, c_cnt in flasher_viols:
        print(f"FAIL [FLASHER] {name} (0x{addr:08x}): stock {s_cnt} non-frame stores, candidate {c_cnt} (missing {s_cnt - c_cnt})")
    for diff, sm, cm, name, va, rel, sa, ca in rom_viols:
        sa_s = ", ".join(f"{a:#x}x{n}" for a, n in sorted(sa.items()))
        ca_s = ", ".join(f"{a:#x}x{n}" for a, n in sorted(ca.items()))
        print(
            f"FAIL [ROM] {rel} ({name} @ 0x{va:08x}): max-path non-frame stores stock={sm} cand={cm} "
            f"(missing {diff}; stock_fixed=[{sa_s}] cand_fixed=[{ca_s}])"
        )
    for nmiss, st, ct, name, va, rel, mvals in val_viols:
        mv_s = ", ".join(f"{a:#x}={v:#x}" for a, v in mvals)
        print(
            f"FAIL [DROPPED-CONST] {rel} ({name} @ 0x{va:08x}): total non-frame stores stock={st} cand={ct} "
            f"and candidate never materializes stored constant(s) [{mv_s}]"
        )

    if total_viols:
        print(
            f"FAIL: check_io_write_counts.py: {total_viols} lost-write violation(s) "
            f"({len(flasher_viols)}/{n_flasher} flasher, {len(rom_viols)}/{n_rom} main-ROM path, {len(val_viols)}/{n_rom} dropped-const)"
        )
        return 1
    print(
        f"PASS: check_io_write_counts.py: 0 lost-write violations "
        f"(checked {n_flasher} flasher routines + {n_rom} main-ROM functions)"
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())
