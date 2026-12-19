#!/usr/bin/env python3
"""Binary-vs-stock base+imm struct/pointer offset checker (Task #33, HARD gate).

Compares candidate ELF disassembly against stock FWDC162B.BIN across all
catalogued main-ROM functions using 2-phase converged-fixpoint CFG dataflow:
  Phase 1: Forward dataflow tracking pointer parameters r4..r7 ('p4'..'p7') +
           constant offsets, frame spills @(r14/r15, disp), delay slots, and
           C++ constructor `this || (this = heap_alloc(...))` merges until
           fixpoint convergence (so loop-induction registers naturally widen
           to TOP instead of emitting spurious first-iteration offsets).
  Phase 2: Single collection pass over the converged per-block states to
           record constant (param + off) values passed in call arguments
           (r4..r7) and accessed by memory loads/stores (with byte-width
           coverage so GCC store/load widening of adjacent fields is handled).

Flags any function where candidate passes or accesses a scaled/shifted offset
(param_k + cand_off) whose stock counterpart (param_k + stock_off) is missing
and cand_off does not appear as a stock immediate (and stock has no unresolved
indirect switch jump hiding post-switch blocks):
  1. Scaled call-arg offsets: cand_off == k * stock_off or stock_off == k * cand_off (k >= 2)
  2. Close-delta call-arg offsets (1..8 B): struct-padding shift (e.g. +0x6e -> +0x70)
  3. Scaled memory-access offsets: cand_off == k * stock_off (k >= 2, stock_off >= 4)
     where stock_off is not covered by a wider candidate access.

Usage:
  python3 scripts/check_ptr_offsets.py --elf <inplace.elf> [--stock <FWDC162B.BIN>]
  python3 scripts/check_ptr_offsets.py --self-test --known-bad-elf <pre_fix.elf>
"""
import argparse
import bisect
import os
import re
import subprocess
import sys
from collections import defaultdict

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
REPO_ROOT = os.path.dirname(SCRIPT_DIR)
DEFAULT_STOCK = "/home/memorai/k10d-re/FWDC162B.BIN"
DEFAULT_TOOLCHAIN = "/home/memorai/fr30-toolchain/bin"

INSN_RE = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f ]+\t(\S+)\s*(.*)")

MEM_WIDTH = {
    "ld": 4, "st": 4,
    "lduh": 2, "ldh": 2, "sth": 2,
    "ldub": 1, "ldb": 1, "stb": 1,
}

NON_BRANCH_B = frozenset({
    "bandl", "bandh", "borl", "borh", "beorl", "beorh", "btstl", "btsth",
})


def tool_path(name):
    cand = os.path.join(DEFAULT_TOOLCHAIN, name)
    return cand if os.path.exists(cand) else name


def load_catalogue(src_root):
    cat = {}
    for dp, _, fns in os.walk(src_root):
        for fn in fns:
            if not fn.endswith(".c"):
                continue
            name = fn[:-2]
            with open(os.path.join(dp, fn), "r", errors="replace") as f:
                head = f.read(400)
            m = re.search(r"@k10d\s+\S+\s+@\s+0x([0-9a-fA-F]+)", head)
            if m:
                va = int(m.group(1), 16)
                if 0x10000000 <= va < 0x10840000:
                    cat[name] = va
    return cat


def parse_insns(text):
    out = []
    for l in text.splitlines():
        m = INSN_RE.match(l)
        if m:
            out.append((int(m.group(1), 16), m.group(2), m.group(3).strip()))
    return out


def branch_target(rest):
    m = re.match(r"(?:0x)?([0-9a-fA-F]+)", rest)
    return int(m.group(1), 16) if m else None


def apply_insn(regs, spills, op, rest, mem_accesses=None):
    w = MEM_WIDTH.get(op)
    if w is not None and "," in rest:
        is_st = op.startswith("st")
        if is_st:
            src, addr = rest.split(",", 1)
            src, addr = src.strip(), addr.strip()
            dst = None
            if addr.startswith("@(r14,") and "r14" not in regs:
                if src in regs:
                    spills[addr] = regs[src]
                else:
                    spills.pop(addr, None)
                return
            if addr.startswith("@(r15,"):
                if src in regs:
                    spills[addr] = regs[src]
                else:
                    spills.pop(addr, None)
                return
        else:
            addr, dst = rest.rsplit(",", 1)
            addr, dst = addr.strip(), dst.strip()
            if addr.startswith("@(r14,") and "r14" not in regs:
                if addr in spills:
                    regs[dst] = spills[addr]
                else:
                    regs.pop(dst, None)
                return
            if addr.startswith("@(r15,"):
                if addr in spills:
                    regs[dst] = spills[addr]
                else:
                    regs.pop(dst, None)
                return

        if mem_accesses is not None:
            if addr.startswith("@(r14,") and addr.endswith(")") and "r14" in regs:
                r14 = regs["r14"]
                if r14[0].startswith("p"):
                    try:
                        disp = int(addr[6:-1].strip().lstrip("#"), 0)
                        mem_accesses.add((r14[0], r14[1] + disp, w))
                    except ValueError:
                        pass
            elif addr.startswith("@(r13,") and addr.endswith(")"):
                idx = addr[6:-1].strip()
                r13 = regs.get("r13")
                rx = regs.get(idx)
                if r13 and rx:
                    if r13[0].startswith("p") and rx[0] == "imm":
                        mem_accesses.add((r13[0], r13[1] + rx[1], w))
                    elif rx[0].startswith("p") and r13[0] == "imm":
                        mem_accesses.add((rx[0], rx[1] + r13[1], w))
            elif addr.startswith("@r") and not addr.startswith("@r15"):
                rx_name = addr[1:].rstrip("+")
                if rx_name != "r14" or "r14" in regs:
                    rx = regs.get(rx_name)
                    if rx and rx[0].startswith("p"):
                        mem_accesses.add((rx[0], rx[1], w))
        if addr.startswith("@r") and addr.endswith("+"):
            regs.pop(addr[1:-1], None)
        if dst:
            regs.pop(dst, None)
        return

    if op == "mov" and "," in rest:
        s, d = [x.strip() for x in rest.split(",", 1)]
        if s in regs:
            regs[d] = regs[s]
        else:
            regs.pop(d, None)
    elif op in ("ldi:8", "ldi:20", "ldi:32") and "," in rest:
        imm_s, d = [x.strip() for x in rest.split(",", 1)]
        try:
            regs[d] = ("imm", int(imm_s.lstrip("#"), 0))
        except ValueError:
            regs.pop(d, None)
    elif op in ("addn", "add", "add2", "addn2") and "," in rest:
        s, d = [x.strip() for x in rest.split(",", 1)]
        if op in ("add2", "addn2"):
            try:
                v = int(s.lstrip("#"), 0)
                if v >= 0:
                    v -= 16
                cur = regs.get(d)
                if cur and cur[0].startswith("p"):
                    regs[d] = (cur[0], cur[1] + v)
                elif cur and cur[0] == "imm":
                    regs[d] = ("imm", (cur[1] + v) & 0xffffffff)
                else:
                    regs.pop(d, None)
            except ValueError:
                regs.pop(d, None)
            return
        cur_d = regs.get(d)
        if not s.startswith("r"):
            try:
                v = int(s.lstrip("#"), 0)
                if cur_d and cur_d[0].startswith("p"):
                    regs[d] = (cur_d[0], cur_d[1] + v)
                elif cur_d and cur_d[0] == "imm":
                    regs[d] = ("imm", (cur_d[1] + v) & 0xffffffff)
                else:
                    regs.pop(d, None)
            except ValueError:
                regs.pop(d, None)
        else:
            cur_s = regs.get(s)
            if cur_d and cur_s:
                if cur_d[0].startswith("p") and cur_s[0] == "imm":
                    regs[d] = (cur_d[0], cur_d[1] + cur_s[1])
                elif cur_s[0].startswith("p") and cur_d[0] == "imm":
                    regs[d] = (cur_s[0], cur_s[1] + cur_d[1])
                elif cur_d[0] == "imm" and cur_s[0] == "imm":
                    regs[d] = ("imm", (cur_d[1] + cur_s[1]) & 0xffffffff)
                else:
                    regs.pop(d, None)
            else:
                regs.pop(d, None)
    elif op in ("sub", "subn") and "," in rest:
        s, d = [x.strip() for x in rest.split(",", 1)]
        cur_d = regs.get(d)
        cur_s = regs.get(s)
        if cur_d and cur_s and cur_d[0].startswith("p") and cur_s[0] == "imm":
            regs[d] = (cur_d[0], cur_d[1] - cur_s[1])
        elif cur_d and cur_s and cur_d[0] == "imm" and cur_s[0] == "imm":
            regs[d] = ("imm", (cur_d[1] - cur_s[1]) & 0xffffffff)
        else:
            regs.pop(d, None)
    elif op in ("lsl", "lsl2", "lsr", "lsr2", "asr", "asr2", "and", "or", "eor",
                "extsb", "extub", "extsh", "extuh", "bandl", "bandh", "borl", "borh"):
        if "," in rest:
            regs.pop(rest.rsplit(",", 1)[1].strip(), None)
    elif op in ("ldm0", "ldm1"):
        for r in re.findall(r"r\d+", rest):
            regs.pop(r, None)


def build_blocks(insns, start_va, end_va):
    pc_to_i = {}
    for idx, ins in enumerate(insns):
        if ins[0] >= end_va:
            break
        pc_to_i[ins[0]] = idx
    n = len(pc_to_i)
    if start_va not in pc_to_i:
        return {}, pc_to_i, 0

    leaders = {pc_to_i[start_va]}
    for i in range(n):
        pc, op, rest = insns[i]
        if op in ("ret", "ret:d", "reti", "reti:d", "jmp", "jmp:d", "bra", "bra:d", "call", "call:d"):
            nxt = i + (2 if op.endswith(":d") else 1)
            if nxt < n:
                leaders.add(nxt)
            if op in ("bra", "bra:d"):
                tgt = branch_target(rest)
                if tgt in pc_to_i:
                    leaders.add(pc_to_i[tgt])
        elif op.startswith("b") and op not in NON_BRANCH_B:
            nxt = i + (2 if op.endswith(":d") else 1)
            if nxt < n:
                leaders.add(nxt)
            tgt = branch_target(rest)
            if tgt in pc_to_i:
                leaders.add(pc_to_i[tgt])

    sorted_leaders = sorted(leaders)
    blocks = {}
    for bi, start_i in enumerate(sorted_leaders):
        stop_i = sorted_leaders[bi + 1] if bi + 1 < len(sorted_leaders) else n
        blocks[start_i] = stop_i
    return blocks, pc_to_i, n


def analyze_func(insns, start_va, end_va, heap_alloc_vas):
    blocks, pc_to_i, n = build_blocks(insns, start_va, end_va)
    if not blocks:
        return set(), set(), False, set()

    entry = pc_to_i[start_va]
    in_state = {entry: ({"r4": ("p4", 0), "r5": ("p5", 0), "r6": ("p6", 0), "r7": ("p7", 0)}, {})}
    work = [entry]
    in_work = {entry}
    has_indirect_jmp = False

    def merge_into(b, regs, spills):
        if b not in blocks:
            return
        if b not in in_state:
            in_state[b] = (dict(regs), dict(spills))
            if b not in in_work:
                work.append(b)
                in_work.add(b)
            return
        cur_r, cur_s = in_state[b]
        changed = False
        for k in list(cur_r.keys()):
            if k not in regs or regs[k] != cur_r[k]:
                del cur_r[k]
                changed = True
        for k in list(cur_s.keys()):
            if k not in spills or spills[k] != cur_s[k]:
                del cur_s[k]
                changed = True
        if changed and b not in in_work:
            work.append(b)
            in_work.add(b)

    def step_block(b, regs, spills, collect=False, call_args=None, mem_accesses=None):
        nonlocal has_indirect_jmp
        stop_i = blocks[b]
        i = b
        while i < stop_i:
            pc, op, rest = insns[i]
            if op in ("ret", "ret:d", "reti", "reti:d"):
                if op.endswith(":d") and i + 1 < n:
                    _, dop, drest = insns[i + 1]
                    apply_insn(regs, spills, dop, drest, mem_accesses if collect else None)
                return []
            if op in ("call", "call:d"):
                tgt_va = None
                if rest.startswith("@r"):
                    tv = regs.get(rest[1:].strip())
                    if tv and tv[0] == "imm":
                        tgt_va = tv[1]
                else:
                    tgt_va = branch_target(rest)
                nxt = i + 1
                if op == "call:d" and i + 1 < n:
                    _, dop, drest = insns[i + 1]
                    apply_insn(regs, spills, dop, drest, mem_accesses if collect else None)
                    nxt = i + 2
                if collect:
                    for r in ("r4", "r5", "r6", "r7"):
                        v = regs.get(r)
                        if v and v[0].startswith("p") and 0 < abs(v[1]) < 0x1000000:
                            call_args.add((r, v[0], v[1]))
                is_alloc = (tgt_va in heap_alloc_vas)
                for r in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                    regs.pop(r, None)
                if is_alloc:
                    regs["r4"] = ("p4", 0)
                return [nxt] if nxt < n else []
            if op in ("jmp", "jmp:d"):
                if op == "jmp:d" and i + 1 < n:
                    _, dop, drest = insns[i + 1]
                    apply_insn(regs, spills, dop, drest, mem_accesses if collect else None)
                has_indirect_jmp = True
                return []
            if op in ("bra", "bra:d"):
                if op == "bra:d" and i + 1 < n:
                    _, dop, drest = insns[i + 1]
                    apply_insn(regs, spills, dop, drest, mem_accesses if collect else None)
                tgt = branch_target(rest)
                return [pc_to_i[tgt]] if tgt in pc_to_i else []
            if op.startswith("b") and op not in NON_BRANCH_B:
                nxt = i + 1
                if op.endswith(":d") and i + 1 < n:
                    _, dop, drest = insns[i + 1]
                    apply_insn(regs, spills, dop, drest, mem_accesses if collect else None)
                    nxt = i + 2
                succs = []
                tgt = branch_target(rest)
                if tgt in pc_to_i:
                    succs.append(pc_to_i[tgt])
                if nxt < n:
                    succs.append(nxt)
                return succs
            apply_insn(regs, spills, op, rest, mem_accesses if collect else None)
            i += 1
        return [stop_i] if stop_i < n else []

    # Phase 1: converge to fixpoint
    steps = 0
    while work and steps < 20000:
        steps += 1
        b = work.pop()
        in_work.discard(b)
        regs = dict(in_state[b][0])
        spills = dict(in_state[b][1])
        for succ in step_block(b, regs, spills, collect=False):
            merge_into(succ, regs, spills)

    # Phase 2: single collection pass over converged states
    call_args = set()
    mem_accesses = set()
    for b, (st_r, st_s) in in_state.items():
        step_block(b, dict(st_r), dict(st_s), collect=True,
                   call_args=call_args, mem_accesses=mem_accesses)

    imms = set()
    for i in range(n):
        _, op, rest = insns[i]
        if op in ("ldi:8", "ldi:20", "ldi:32", "addn", "add", "add2", "addn2") and "," in rest:
            tok = rest.split(",", 1)[0].strip().lstrip("#")
            if not tok.startswith("r"):
                try:
                    imms.add(int(tok, 0))
                except ValueError:
                    pass

    return call_args, mem_accesses, has_indirect_jmp, imms


def covered_by_bytes(byte_set, off, width):
    return all((off + b) in byte_set for b in range(width))


def check_elf(elf_path, stock_path, src_root, nm_path=None, objdump_path=None):
    nm = nm_path or tool_path("fr30-elf-nm")
    objdump = objdump_path or tool_path("fr30-elf-objdump")

    cat = load_catalogue(src_root)
    all_stock_vas = sorted(set(cat.values()))
    next_va_map = {
        va: min(all_stock_vas[i + 1] if i + 1 < len(all_stock_vas) else va + 0x4000, va + 0x4000)
        for i, va in enumerate(all_stock_vas)
    }

    sym_out = subprocess.check_output([nm, "-nS", elf_path], text=True)
    cand_ranges = {}
    cand_heap_alloc = set()
    for line in sym_out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in ("T", "t"):
            n = p[3].lstrip("_")
            a = int(p[0], 16)
            if n == "heap_alloc":
                cand_heap_alloc.add(a)
            if n in cat:
                cand_ranges[n] = (a, a + int(p[1], 16))
    stock_heap_alloc = {cat["heap_alloc"]} if "heap_alloc" in cat else {0x10459e10}

    cand_insns = parse_insns(subprocess.check_output([objdump, "-d", elf_path], text=True))
    cand_insns.sort(key=lambda x: x[0])
    cand_pcs = [x[0] for x in cand_insns]

    stock_insns = parse_insns(subprocess.check_output([
        objdump, "-D", "-b", "binary", "-m", "fr30", "-EB",
        "--adjust-vma=0x10000000", "--start-address=0x10000000", "--stop-address=0x10580000",
        stock_path,
    ], text=True))
    stock_pcs = [x[0] for x in stock_insns]

    violations = []

    for name in sorted(cand_ranges):
        va = cat[name]
        cs, ce = cand_ranges[name]
        c_calls, c_mem, _, _ = analyze_func(
            cand_insns[bisect.bisect_left(cand_pcs, cs):bisect.bisect_left(cand_pcs, ce)],
            cs, ce, cand_heap_alloc,
        )
        se = next_va_map[va]
        si0 = bisect.bisect_left(stock_pcs, va)
        if si0 >= len(stock_pcs) or stock_pcs[si0] != va:
            continue
        s_calls, s_mem, s_indjmp, s_imms = analyze_func(
            stock_insns[si0:bisect.bisect_left(stock_pcs, se)],
            va, se, stock_heap_alloc,
        )

        if not s_indjmp:
            s_rp = defaultdict(set)
            c_rp = defaultdict(set)
            for r, p, o in s_calls:
                s_rp[(r, p)].add(o)
            for r, p, o in c_calls:
                c_rp[(r, p)].add(o)
            for rp in sorted(set(s_rp) & set(c_rp)):
                ms = s_rp[rp] - c_rp[rp]
                ex = {o for o in (c_rp[rp] - s_rp[rp]) if o not in s_imms}
                if not ms or not ex:
                    continue
                scaled = []
                for m in sorted(ms):
                    if m < 2:
                        continue
                    for e in sorted(ex):
                        if e > m and e % m == 0 and 2 <= e // m <= 2048:
                            scaled.append((m, e, f"*{e // m}"))
                        elif m > e and e >= 2 and m % e == 0 and 2 <= m // e <= 16:
                            scaled.append((m, e, f"/{m // e}"))
                if scaled:
                    violations.append((name, va, "CALL_SCALED", rp, scaled))
                else:
                    close = [(m, e) for m in sorted(ms) for e in sorted(ex) if 0 < abs(e - m) <= 8]
                    if close:
                        violations.append((name, va, "CALL_SHIFTED", rp, close))

        if not s_indjmp:
            s_m_by_p = defaultdict(set)
            c_m_by_p = defaultdict(set)
            c_bytes_by_p = defaultdict(set)
            for p, o, w in s_mem:
                if 0 < o < 0x1000000:
                    s_m_by_p[p].add((o, w))
            for p, o, w in c_mem:
                if 0 < o < 0x1000000:
                    c_m_by_p[p].add(o)
                    for b in range(w):
                        c_bytes_by_p[p].add(o + b)
            for p in sorted(set(s_m_by_p) & set(c_m_by_p)):
                ms = {o for (o, w) in s_m_by_p[p] if not covered_by_bytes(c_bytes_by_p[p], o, w)}
                s_offs = {o for (o, _) in s_m_by_p[p]}
                ex = {o for o in (c_m_by_p[p] - s_offs) if o not in s_imms}
                if not ms or not ex:
                    continue
                scaled = []
                for m in sorted(ms):
                    if m < 4:
                        continue
                    for e in sorted(ex):
                        if e > m and e % m == 0 and 2 <= e // m <= 2048:
                            scaled.append((m, e, f"*{e // m}"))
                if scaled:
                    violations.append((name, va, "MEM_SCALED", p, scaled))

    return len(cand_ranges), violations


def main():
    ap = argparse.ArgumentParser(description="Binary-vs-stock base+imm struct/pointer offset gate check (Task #33)")
    ap.add_argument("--elf", required=False, help="Candidate ELF (inplace.elf)")
    ap.add_argument("--stock", default=DEFAULT_STOCK, help="Stock FWDC162B.BIN")
    ap.add_argument("--src-root", default=os.path.join(REPO_ROOT, "cpu/src"), help="cpu/src directory")
    ap.add_argument("--nm", default=None, help="Path to fr30-elf-nm")
    ap.add_argument("--objdump", default=None, help="Path to fr30-elf-objdump")
    ap.add_argument("--self-test", action="store_true", help="Verify known-bad ELF catches all 15 real bugs")
    ap.add_argument("--known-bad-elf", help="Pre-fix ELF for --self-test")
    args = ap.parse_args()

    if args.self_test:
        if not args.known_bad_elf:
            ap.error("--self-test requires --known-bad-elf")
        n, viols = check_elf(args.known_bad_elf, args.stock, args.src_root, args.nm, args.objdump)
        found = {v[0] for v in viols}
        expected = {
            "cls_105a5cb4_delete", "cpucom_irq15_task_delete", "fw_updater_delete",
            "cls_105a8d00_delete", "cls_105a9068_delete", "cls_105aa498_delete",
            "cls_105aa8bc_delete", "cls_105aaa50_delete", "cls_105aae0c_delete",
            "cls_105ab5a8_delete", "cls_10599b14_delete", "cls_10557a18_new",
            "build_and_send_param_record", "dispatch_event_with_payload_103649e6",
            "cls_105d67fc_new",
        }
        missing = sorted(expected - found)
        extra = sorted(found - expected)
        if missing or extra:
            print(f"FAIL self-test: missing={missing} extra={extra}")
            for v in viols:
                print(" ", v)
            sys.exit(1)
        print(f"PASS self-test: caught all {len(expected)}/{len(expected)} known-bad offset bugs with 0 false positives (checked {n} functions)")
        sys.exit(0)

    if not args.elf:
        ap.error("--elf is required")
    n, viols = check_elf(args.elf, args.stock, args.src_root, args.nm, args.objdump)
    if viols:
        print(f"FAIL: check_ptr_offsets.py: {len(viols)} struct/pointer offset violation(s) across {n} functions:")
        for name, va, kind, loc, details in viols:
            print(f"  {name} @ {va:#x} [{kind}] {loc}: {details}")
        sys.exit(1)
    print(f"PASS: check_ptr_offsets.py: 0 struct/pointer offset violations (checked {n} functions vs stock)")


if __name__ == "__main__":
    main()
