#!/usr/bin/env python3
"""covdiff.py -- LOGICAL-FUNCTION coverage diff of stock vs candidate.

The sound companion to wdiff/wtrace. wdiff's positional memory-write diff desyncs across the
packed boundary; this instead asks the packing-invariant question: which LOGICAL functions does the
stock firmware execute that the candidate never enters (as EITHER its original OR its packed copy)?
A coherent cluster of missing functions (e.g. the whole screen-manager / event-dispatch subsystem)
means the candidate took a divergent path and never reached that machinery -- it is not "running a
comparable amount of code", it is running DIFFERENT code.

Every executed PC is resolved to its enclosing logical function:
  - original functions: (va,name) from harness2/catalog.sqlite
  - packed/recompiled functions: ABS symbols (>= 0x10622400) from cpu/out/firmware.map; the symbol
    name IS the logical name, so a packed hit counts as reaching that same logical function.

Usage:
  FW131=/path/FWDC162B.BIN python3 scripts/covdiff.py            # run both, report missing
  python3 scripts/covdiff.py --traces STOCK.ft CAND.ft          # reuse existing FRN_FT traces
  python3 scripts/covdiff.py ... --named                        # hide FUN_/2-byte catalog stubs
  python3 scripts/covdiff.py ... --grep disp|draw|screen        # filter missing by regex
  python3 scripts/covdiff.py ... --frontier                     # fns the cand REACHES whose
                                                                 # stock-visited callees it misses
  WALL=25 (default)  CAND=cpu/out/candidate_FWDC162B.BIN (default)
"""
import os, re, sys, bisect, sqlite3, subprocess, tempfile, argparse, shutil

ROOT    = "/home/memorai/k10d-firmware-c"
CATALOG = "/home/memorai/k10d-re/harness2/catalog.sqlite"
QEMU    = os.environ.get("QEMU", "/home/memorai/qemu-frn/build/qemu-system-frn")
PACKED_BASE = 0x10622400

def load_table():
    """Combined sorted (addr,name) table: original fns + packed ABS symbols."""
    tbl = {}
    con = sqlite3.connect(CATALOG)
    for va, na, nn in con.execute("SELECT va, name_assigned, name_auto FROM functions WHERE va IS NOT NULL"):
        tbl[va] = na or nn
    con.close()
    for ln in open(os.path.join(ROOT, "cpu/out/firmware.map"), errors="ignore"):
        m = re.match(r'\s*([0-9A-F]{8})\(ABS\)\s+Addr\.\s+\S+\s+_(\w+)', ln)
        if m:
            a = int(m.group(1), 16)
            if a >= PACKED_BASE:
                tbl[a] = m.group(2)
    items = sorted(tbl.items())
    return [a for a, _ in items], [n for _, n in items]

ADDRS, NAMES = load_table()
def resolve(pc):
    i = bisect.bisect_right(ADDRS, pc) - 1
    if i < 0 or pc - ADDRS[i] > 0x4000:   # guard: don't attribute a far PC to a stale entry
        return None
    return NAMES[i]

def run_trace(bios, out, wall):
    fifo = out + ".fifo"
    if os.path.exists(fifo): os.remove(fifo)
    os.mkfifo(fifo)
    # drain the fifo -> distinct PCs only (streaming; the raw trace is huge)
    drain = subprocess.Popen(
        ["bash", "-c", f"grep -oE 'PC=0x[0-9a-f]+' < {fifo} | sort -u | sed 's/PC=0x//' > {out}"])
    subprocess.run(["timeout", str(wall), "env", f"FRN_FT={fifo}", QEMU, "-machine", "k10d",
                    "-bios", bios, "-display", "none", "-serial", "null", "-monitor", "none"],
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    drain.wait(); os.remove(fifo)

def nameset(pcfile):
    s = set()
    for line in open(pcfile):
        line = line.strip()
        if not line: continue
        n = resolve(int(line, 16))
        if n: s.add(n)
    return s

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--traces", nargs=2, metavar=("STOCK", "CAND"))
    ap.add_argument("--named", action="store_true", help="hide FUN_* catalog stubs")
    ap.add_argument("--grep", help="regex filter on missing names")
    ap.add_argument("--frontier", action="store_true",
                    help="functions the candidate reaches whose stock-visited callees it misses")
    args = ap.parse_args()

    tmp = None
    if args.traces:
        stock_pc, cand_pc = args.traces
    else:
        fw = os.environ.get("FW131")
        if not fw: sys.exit("set FW131 or pass --traces")
        cand = os.environ.get("CAND", os.path.join(ROOT, "cpu/out/candidate_FWDC162B.BIN"))
        wall = int(os.environ.get("WALL", "25"))
        tmp = tempfile.mkdtemp()
        stock_pc, cand_pc = os.path.join(tmp, "stock.pcs"), os.path.join(tmp, "cand.pcs")
        print(f"[covdiff] WALL={wall}s  co-running stock + candidate", file=sys.stderr)
        # sequential (two concurrent qemus contend); fine for a one-shot
        run_trace(fw, stock_pc, wall)
        run_trace(cand, cand_pc, wall)

    stock, cand = nameset(stock_pc), nameset(cand_pc)
    print(f"stock logical functions reached: {len(stock)}")
    print(f"cand  logical functions reached: {len(cand)}")
    missing = sorted(stock - cand)
    if args.named:
        missing = [m for m in missing if not m.startswith("FUN_")]
    if args.grep:
        rx = re.compile(args.grep, re.I)
        missing = [m for m in missing if rx.search(m)]
    print(f"\n=== logical functions STOCK reaches but CANDIDATE does NOT ({len(missing)}) ===")
    for n in missing:
        print("  " + n)

    if args.frontier:
        # callees reached by stock from caller sites; a caller the cand DOES reach whose stock
        # callee the cand does NOT = the divergence frontier (where the candidate's path dies).
        con = sqlite3.connect(CATALOG)
        edges = con.execute("SELECT caller_va, callee_va FROM calls").fetchall() if \
                con.execute("SELECT name FROM sqlite_master WHERE name='calls'").fetchone() else []
        con.close()
        va2name = dict(zip(ADDRS, NAMES))
        front = []
        for src, dst in edges:
            cn, dn = va2name.get(src), va2name.get(dst)
            if cn in cand and dn in stock and dn not in cand:
                front.append((cn, dn))
        print(f"\n=== FRONTIER: cand-reached caller -> stock-reached callee cand MISSES ({len(set(front))}) ===")
        for cn, dn in sorted(set(front))[:60]:
            print(f"  {cn}  ->  {dn}")

    if tmp: shutil.rmtree(tmp, ignore_errors=True)

if __name__ == "__main__":
    main()
