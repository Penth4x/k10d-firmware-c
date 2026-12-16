#!/usr/bin/env python3
"""check_merged_tail_gate.py -- HARD gate guard (task #13):
zero merged-tail constant losses or dropped merged-tail arguments across cpu/src.

In stock FR30 code, fcc merges identical call tails across multiple branches,
loading each branch's distinct constant into r4..r7 (or into a saved reg r8..r11
copied into r4..r7 at the call) in a branch delay slot or immediately before the
branch. Ghidra frequently merges those branches and keeps only one constant, or
drops the argument completely.

For every C function with a ROM stock VA:
  1. Disassemble stock on-demand via CFG reachability from its entry VA within
     its stock_functions.tsv extent (preventing bleed across sibling switch-case
     files or adjacent functions, and handling mid-instruction jump targets).
  2. Find every reachable merge target T where >= 2 reachable incoming paths load
     distinct constants into the same register R (r4..r11), and T reaches a call
     to a callee whose stock code actually keeps that argument register live at
     entry (not overwritten before read/call/ret).
  3. Inspect the C calls to that callee in the same file:
       - DROPPED_ARG: any C call passes <= ai arguments (the merged-tail arg was dropped).
       - MISSING_CONST: all C calls pass literals in position ai, and at least one
         stock merged-tail constant never appears among them.

Exit 0 if clean, 1 on any merged-tail constant loss or dropped merged-tail arg.
"""
import argparse
import collections
import glob
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
import frdis
import audit_regunset_subst as A
from check_bogus_param_x import stock_reads_entry_reg

REGS_TRACK = ("r4", "r5", "r6", "r7", "r8", "r9", "r10", "r11")
LDI = re.compile(r"^ldi(?::\d+)? #(0x[0-9a-f]+|-?\d+),(r\d+)$")
EXT = re.compile(r"^(extsb|extub|extsh|extuh) (r\d+)$")
COND = ("beq", "bne", "bc", "bnc", "bn", "bp", "bv", "bnv", "blt", "bge", "ble", "bgt", "bls", "bhi")


def ext_val(op, k):
    if op == "extsb":
        k &= 0xff
        return (k - 0x100) & 0xffffffff if k & 0x80 else k
    if op == "extub":
        return k & 0xff
    if op == "extsh":
        k &= 0xffff
        return (k - 0x10000) & 0xffffffff if k & 0x8000 else k
    return k & 0xffff


def writes_reg(t, reg):
    m = EXT.match(t)
    if m and m.group(2) == reg:
        return True
    return A.writes(t, reg)


def load_stock_bounds(root):
    bounds = {}
    tsv = os.path.join(root, "scripts", "data", "stock_functions.tsv")
    for l in open(tsv):
        if l.startswith("#"):
            continue
        f = l.rstrip("\n").split("\t")
        if len(f) >= 3 and f[1] != "-":
            bounds[int(f[0], 16)] = (int(f[1], 16), int(f[2], 16))
    return bounds


def dis_clean(pc):
    t, L = frdis.dis1(pc)
    return re.sub(r" <[^>]*>", "", t).split("  ")[0].strip(), L


def reachable_insns(va, lo, hi):
    """On-demand BFS disassembly from va within [lo, hi]."""
    ins = {}
    reach = set()
    preds = collections.defaultdict(list)  # target_pc -> list of (edge_pc, kind, delay_pc_or_None)
    # Track last ldi:32 #K, r12 per basic block for direct 'jmp @r12'
    work = [(va, None)]
    seen_state = set()

    def get_ins(pc):
        if pc < lo or pc > hi:
            return None
        if pc not in ins:
            try:
                ins[pc] = dis_clean(pc)
            except Exception:
                return None
        return ins[pc]

    while work:
        p, r12_in = work.pop()
        st = (p, r12_in)
        if st in seen_state:
            continue
        seen_state.add(st)
        rec = get_ins(p)
        if rec is None:
            continue
        reach.add(p)
        t, L = rec
        op = t.split()[0]
        base = op.split(":")[0]
        delayed = ":d" in op
        dpc = (p + L) if delayed and get_ins(p + L) is not None else None
        if dpc is not None:
            reach.add(dpc)
        nxt = p + L + (ins[dpc][1] if dpc is not None else 0)

        r12_cur = r12_in
        ml = LDI.match(t)
        if ml and ml.group(2) == "r12":
            r12_cur = int(ml.group(1), 0)
        elif writes_reg(t, "r12"):
            r12_cur = None

        if base in ("ret", "reti"):
            continue
        if base == "bra":
            m = re.search(r"0x([0-9a-f]+)", t)
            if m:
                tgt = int(m.group(1), 16)
                if lo <= tgt <= hi:
                    preds[tgt].append((p, "bra", dpc))
                    work.append((tgt, None))
            continue
        if base == "jmp":
            if r12_in is not None and lo <= r12_in <= hi:
                preds[r12_in].append((p, "jmp", dpc))
                work.append((r12_in, None))
            continue
        if base in COND:
            m = re.search(r"0x([0-9a-f]+)", t)
            if m:
                tgt = int(m.group(1), 16)
                if lo <= tgt <= hi:
                    preds[tgt].append((p, "cond", dpc))
                    work.append((tgt, None))
            if lo <= nxt <= hi:
                preds[nxt].append((p, "fall", None))
                work.append((nxt, None))
            continue
        if base == "call":
            r12_cur = None
        if lo <= nxt <= hi:
            preds[nxt].append((p, "fall", None))
            work.append((nxt, r12_cur))

    # Deduplicate preds lists
    for tgt in list(preds):
        preds[tgt] = sorted(set(preds[tgt]))
    return ins, reach, preds


def collect_edge_consts(ins, order, idx_of, edge_pc, kind, dpc):
    out = {}
    start_idx = idx_of[edge_pc]
    if kind == "fall":
        t0 = ins[edge_pc][0]
        b0 = t0.split()[0].split(":")[0]
        j = start_idx if b0 not in COND + ("bra", "jmp", "call", "ret", "reti") else start_idx - 1
    else:
        j = start_idx - 1
    seq = []
    while j >= 0 and len(seq) < 8:
        pc_j = order[j]
        t_j = ins[pc_j][0]
        b_j = t_j.split()[0].split(":")[0]
        if b_j in COND + ("bra", "jmp", "call", "ret", "reti"):
            break
        if j > 0:
            prev_op = ins[order[j - 1]][0].split()[0]
            if ":d" in prev_op:
                break
        seq.append(t_j)
        j -= 1
    seq.reverse()
    if dpc is not None:
        seq.append(ins[dpc][0])
    for t in seq:
        m = LDI.match(t)
        if m and m.group(2) in REGS_TRACK:
            out[m.group(2)] = int(m.group(1), 0) & 0xffffffff
            continue
        me = EXT.match(t)
        if me and me.group(2) in out:
            out[me.group(2)] = ext_val(me.group(1), out[me.group(2)])
            continue
        for r in list(out):
            if writes_reg(t, r):
                del out[r]
    return out


def scan_function(va, lo, hi, bounds, live_cache):
    ins, reach, preds = reachable_insns(va, lo, hi)
    if not reach:
        return []
    order = sorted(ins)
    idx_of = {pc: i for i, pc in enumerate(order)}

    def callee_reads(callee, reg):
        key = (callee, reg)
        if key not in live_cache:
            if not callee or callee < 0x10000000 or callee >= 0x10800000:
                live_cache[key] = False
            elif callee not in bounds:
                live_cache[key] = True
            else:
                _, chi = bounds[callee]
                # Exclude 2-byte 'ret' stubs completely (even for r4)
                try:
                    t0, _ = frdis.dis1(callee)
                    if t0.strip() == "ret":
                        live_cache[key] = False
                        return False
                except Exception:
                    pass
                live_cache[key] = stock_reads_entry_reg(callee, chi, reg)
        return live_cache[key]

    per_call = collections.defaultdict(lambda: collections.defaultdict(set))
    for tgt, edges in preds.items():
        if tgt not in reach or len(edges) < 2:
            continue
        if not any(k in ("bra", "jmp", "cond") for _, k, _ in edges):
            continue
        edge_regs = [collect_edge_consts(ins, order, idx_of, ep, k, dpc) for ep, k, dpc in edges]
        by_reg = collections.defaultdict(set)
        for er in edge_regs:
            for r, k in er.items():
                by_reg[r].add(k)
        cand_regs = {r: ks for r, ks in by_reg.items() if len(ks) >= 2}
        if not cand_regs:
            continue

        r12 = None
        written = set()
        pc = tgt
        seen_pc = set()
        steps = 0
        while pc in ins and pc not in seen_pc and steps < 60:
            seen_pc.add(pc)
            steps += 1
            t, L = ins[pc]
            op = t.split()[0]
            base = op.split(":")[0]
            delayed = ":d" in op
            dpc = (pc + L) if (delayed and (pc + L) in ins) else None

            ml = LDI.match(t)
            if ml and ml.group(2) == "r12":
                r12 = int(ml.group(1), 0)

            if base == "call":
                m_imm = re.match(r"call(?::d)? (0x[0-9a-f]+)", t)
                callee = int(m_imm.group(1), 16) if m_imm else r12
                call_arg_map = {}
                d_written = set()
                if dpc is not None:
                    dt = ins[dpc][0]
                    mm = re.match(r"^mov (r\d+),(r[4-7])$", dt)
                    if mm and mm.group(1) in cand_regs and mm.group(1) not in written:
                        call_arg_map[mm.group(2)] = mm.group(1)
                    for r in REGS_TRACK:
                        if writes_reg(dt, r):
                            d_written.add(r)
                if callee:
                    for r in ("r4", "r5", "r6", "r7"):
                        if r in call_arg_map:
                            src_r = call_arg_map[r]
                            if callee_reads(callee, r):
                                per_call[(pc, callee)][r].update(cand_regs[src_r])
                        elif r in cand_regs and r not in written and r not in d_written:
                            if callee_reads(callee, r):
                                per_call[(pc, callee)][r].update(cand_regs[r])
                written.update(("r4", "r5", "r6", "r7"))
                r12 = None
                if not any(r in ("r8", "r9", "r10", "r11") and r not in written for r in cand_regs):
                    break
                pc = pc + L + (ins[dpc][1] if dpc is not None else 0)
                continue

            if base in ("ret", "reti", "jmp"):
                break
            if base == "bra":
                m = re.search(r"0x([0-9a-f]+)", t)
                if dpc is not None:
                    dt = ins[dpc][0]
                    for r in REGS_TRACK:
                        if writes_reg(dt, r):
                            written.add(r)
                if m:
                    pc = int(m.group(1), 16)
                    continue
                break
            if base in COND:
                if any(r in ("r8", "r9", "r10", "r11") and r not in written for r in cand_regs):
                    if dpc is not None:
                        dt = ins[dpc][0]
                        for r in REGS_TRACK:
                            if writes_reg(dt, r):
                                written.add(r)
                    pc = pc + L + (ins[dpc][1] if dpc is not None else 0)
                    continue
                break

            mm = re.match(r"^mov (r\d+),(r[4-7])$", t)
            if mm and mm.group(1) in cand_regs and mm.group(1) not in written:
                cand_regs = dict(cand_regs)
                cand_regs[mm.group(2)] = cand_regs[mm.group(1)]
                written.discard(mm.group(2))
            else:
                for r in REGS_TRACK:
                    if writes_reg(t, r):
                        written.add(r)
            pc += L

    return [(cpc, reg, sorted(ks), callee) for (cpc, callee), regs in sorted(per_call.items())
            for reg, ks in sorted(regs.items()) if len(ks) >= 2]


def parse_c_lit(arg):
    s = arg.strip()
    while True:
        m = re.match(r"^\(\s*[\w\s\*]+\s*\)\s*(.+)$", s)
        if not m:
            break
        inner = m.group(1).strip()
        if inner.startswith("(") and inner.endswith(")"):
            s = inner[1:-1].strip()
        else:
            s = inner
    if s == "true":
        return 1
    if s in ("false", "NULL"):
        return 0
    m = re.fullmatch(r"(-?)\s*(0x[0-9a-fA-F]+|\d+)[uUlL]*", s)
    if m:
        v = int(m.group(2), 16) if m.group(2).lower().startswith("0x") else int(m.group(2), 10)
        return (-v & 0xffffffff) if m.group(1) else v
    m = re.fullmatch(r"&?\s*(?:DAT|uRam|iRam|bRam|sRam|s)_([0-9a-fA-F]{8})(?:/\*.*?\*/)?", s)
    if m:
        return int(m.group(1), 16)
    return None


def main():
    ap = argparse.ArgumentParser(description="HARD gate guard for merged-tail constant losses (task #13).")
    ap.add_argument("--root", default=DEFAULT_ROOT)
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN")
    args = ap.parse_args()

    root = os.path.abspath(args.root)
    frdis.FW = open(args.stock, "rb").read()
    bounds = load_stock_bounds(root)
    live_cache = {}

    files = sorted(glob.glob(os.path.join(root, "cpu", "src", "*", "*.c")))
    hits = []
    scanned = 0
    for p in files:
        txt = open(p, encoding="utf-8", errors="replace").read()
        m = re.search(r"@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)", txt[:2000])
        if not m:
            continue
        va = int(m.group(2), 16)
        if va not in bounds or va < 0x10000000 or va >= 0x10800000:
            continue
        lo, hi = bounds[va]
        scanned += 1
        merges = scan_function(va, lo, hi, bounds, live_cache)
        if not merges:
            continue
        rel = os.path.relpath(p, root)
        for cpc, reg, ks, callee in merges:
            nm = frdis.nm(callee) if callee else ""
            if not nm:
                continue
            ai = int(reg[1:]) - 4
            calls = A.calls(txt, nm)
            if not calls:
                continue
            dropped = [c for c in calls if len(c[2]) <= ai]
            if dropped:
                hits.append(("DROPPED_ARG", rel, nm, reg, ks, [len(c[2]) for c in dropped]))
                continue
            lits = {parse_c_lit(c[2][ai]) for c in calls}
            if None not in lits and not set(ks) <= lits:
                hits.append(("MISSING_CONST", rel, nm, reg, ks, sorted(lits)))

    if hits:
        print(f"FAIL: check_merged_tail_gate: {len(hits)} merged-tail bug(s) across {scanned} functions")
        for kind, rel, nm, reg, ks, info in hits:
            if kind == "DROPPED_ARG":
                print(f"  [DROPPED_ARG] {rel}: {nm}() {reg} (arg {int(reg[1:])-3}) dropped (stock={[hex(x) for x in ks]}, C arities={info})")
            else:
                print(f"  [MISSING_CONST] {rel}: {nm}() {reg}: stock={[hex(x) for x in ks]} vs C={[hex(x) for x in info]}")
        return 1
    print(f"PASS: check_merged_tail_gate: 0 merged-tail constant losses across {scanned} functions")
    return 0


if __name__ == "__main__":
    sys.exit(main())
