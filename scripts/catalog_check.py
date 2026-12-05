#!/usr/bin/env python3
"""catalog_check.py — sanity-check the function catalog against the firmware bytes.

A catalog entry is a REAL function entry only if control can arrive there as a function: it is
called (call label / ldi:32 #entry + call/jmp @r / a code pointer in data) and the code before it
has terminated. The catalog (Ghidra auto-analysis) also splits at things that are not entries:

  FALLTHRU    the previous entry's code runs straight into this one (no ret/jmp/bra/noreturn call
              before it) -> interior of the previous function
  BRANCHED    a relative branch (bra/bcc) from a DIFFERENT catalog entry targets this entry or
              lands inside it -> one function split in two (relative branches never leave a function
              in this firmware's code; a bra tail-call would show up here too and is listed)
  RETSITE     the entry is exactly the return address of a call in the previous entry and nothing
              references it -> a call-return site split off as a "function"
  ORPHAN      bytes between two catalogued bodies that decode as code (no undefined opcode, not
              0000/nop padding): code no function owns — typically shared error/return tails left
              behind when a fragment was deleted without recomputing its parent's body
  MIDINSN     entry lies INSIDE an instruction of the code running into it (decoding from the
              previous entry steps over it): not code at all — e.g. 0x10011002 = low half of an
              ldi:32 immediate, catalogued as "store_param_and_dispatch"; every data word that
              happened to equal it (a 1001 1002 1003... halfword table) was then relocated as a
              function pointer
  OVERLAP     entry starts inside an earlier entry's catalogued body
  TREE-MISSING  a ROOT @k10d entry in the build tree that the catalog does not have
  TREE-DATA     a tree entry (root or interior) whose address is data, not code (e.g. a header
                stamped with a DAT_ address: every ldi:32 of that data address then gets
                symbolized to the function's packed address — d-1204 iterate_virtual_object_array)
  UNREF       no call, no ldi:32, no data pointer reaches it (informational: vtable-only or dead)

Usage: catalog_check.py [--db catalog.sqlite] [--list KIND] [--range lo:hi]
Exit 1 if any FALLTHRU/BRANCHED/RETSITE entry exists (gate-able).
"""
import argparse, bisect, os, sqlite3, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import frdis, k10d_headers   # frdis: the ONE FR decoder; ".word" = undefined
from collections import Counter, defaultdict

DB = "/home/memorai/k10d-re/harness2/catalog.sqlite"
BASE = 0x10000000
CODE_HI = 0x10622400

from frdis import FW, r16, r32

def flow(pc):
    """frdis.flow mapped to this checker's terms: (kind, target, delayed, length), kind in
    term | bcc | call | callr | other."""
    k, t, d, L = frdis.flow(pc)
    return ('term' if k in ('ret', 'jmp', 'bra') else k), t, d, L

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--db", default=DB)
    ap.add_argument("--list", default=None)
    ap.add_argument("--range", default=None)
    ap.add_argument("--tree", action="store_true", help="only entries the build tree implements")
    a = ap.parse_args()
    c = sqlite3.connect(a.db)
    names = {va: (s or n) for va, n, s in c.execute("SELECT va, name_auto, name_assigned FROM functions")}
    starts = sorted(va for va in names if BASE <= va < CODE_HI)
    # decode each entry only over its catalogued body: the gaps between entries hold data (kernel
    # config tables, literal pools) whose bytes decode as fake branches
    bend = {va: e for va, e in c.execute("SELECT va, body_end FROM ranges")}
    S = set(starts)
    noret = {va for va, n in names.items() if n in ("kernel_panic",)}

    # pass 1: linear decode of each entry up to the next entry; collect references + last insn
    called, ldi_ref, br_from = Counter(), Counter(), defaultdict(list)
    last = {}                   # entry -> (pc, w, kind, r12 target) of the final insn before next entry
    retsite = {}                # address after a call (+delay slot) -> calling entry
    for i, f in enumerate(starts):
        nxt = starts[i + 1] if i + 1 < len(starts) else CODE_HI
        if bend.get(f) is not None: nxt = min(nxt, bend[f] + 1)
        pc, r12, prev = f, None, None
        while pc < nxt:
            w = r16(pc); k, t, d, n = flow(pc)
            if k == "call" and t is not None: called[t] += 1
            if k in ("bcc", "term") and t is not None: br_from[t].append(f)
            if ((w >> 4) & 0xFFF) == 0x9F8:
                imm = r32(pc + 2)
                if imm in S: ldi_ref[imm] += 1
                if (w & 0xF) == 12: r12 = imm
            if k in ("call", "callr"):
                retsite[pc + 2 + (2 if d else 0)] = f
            prev = (pc, w, k, r12, d)
            pc += n
        last[f] = (prev, pc)                       # pc may overshoot nxt (misaligned decode)

    # data pointers: every aligned 32-bit word in the image equal to an entry (vtables, fnptrs, vectors)
    data_ref = Counter()
    for o in range(0, len(FW) - 3, 2):
        v = (FW[o] << 24) | (FW[o + 1] << 16) | (FW[o + 2] << 8) | FW[o + 3]
        if v in S: data_ref[v] += 1

    # entry ranges for "lands inside"
    def owner(x):
        k = bisect.bisect_right(starts, x) - 1
        return starts[k] if k >= 0 else None

    # DATA: an entry whose span (to the next entry, max 64 insns) hits an undefined opcode before
    # its first terminator, or starts with 0x0000 (padding / zero data) is not code.
    def is_data(f, nxt):
        pc = f
        if r16(f) == 0x0000: return True
        for _ in range(64):
            if pc >= nxt: return False
            m, L = frdis.dis1(pc)
            if m.startswith("?"): return True
            if flow(pc)[0] == "term": return False
            pc += L
        return False
    data = set()
    for i, f in enumerate(starts):
        if is_data(f, starts[i + 1] if i + 1 < len(starts) else CODE_HI): data.add(f)
    tree = {va for _n, va, _p in k10d_headers.all_entries()}
    issues = defaultdict(list)
    # MIDINSN: walk linearly from each entry; an entry the walk steps OVER (not onto) is mid-instruction
    for i, f in enumerate(starts[:-1]):
        # walk f's flow up to nxt; it may run PAST f's recorded body end (Ghidra sometimes ends a
        # body just before an ldi:32 whose immediate then gets catalogued as an "entry") — keep
        # going until a terminator ends the flow
        nxt = starts[i + 1]; pc = f; e = bend.get(f) or f
        while pc < nxt:
            k, _, d, L = flow(pc)
            if k in ("term",) and pc > e:     # past the recorded body, a terminator ends the flow
                pc += L + (2 if d else 0)
                if pc <= nxt: break
                continue
            pc += L
        if pc > nxt and pc - nxt < 6:         # the last instruction STRADDLES nxt
            issues["MIDINSN"].append((nxt, f, None))
    issues["DATA"] = [(f, None, called[f] + ldi_ref[f] + data_ref[f]) for f in sorted(data)]
    for i, f in enumerate(starts[1:], 1):
        p = starts[i - 1]
        if f in data: continue
        if p in data: p = None
        (prev, endpc) = last[p] if p is not None else (None, None)
        refs = called[f] + ldi_ref[f] + data_ref[f]
        # fall-through: previous entry's final instruction does not end the flow
        if prev is not None and endpc == f:
            ppc, w, k, r12, d = prev
            ended = k == "term" or w in (0x0000, 0x9FA0)
            if not ended and k == "callr" and r12 in noret: ended = True
            # a delay-slot insn after ret:d/jmp:d/bra:d: look one back
            if not ended and ppc - 2 >= p:
                k2, _, d2, _ = flow(ppc - 2)
                if d2 and k2 == "term": ended = True
            if not ended:
                issues["FALLTHRU"].append((f, p, refs))
        # branched into from another entry
        srcs = {s for s in br_from.get(f, []) if s != f and s not in data}
        if srcs:
            issues["BRANCHED"].append((f, min(srcs), refs))
        # return site with no other reference
        if f in retsite and refs == 0:
            issues["RETSITE"].append((f, retsite[f], refs))
        if refs == 0:
            issues["UNREF"].append((f, None, refs))
    # branches landing INSIDE another entry (not at its start) from a different entry
    for t, srcs in br_from.items():
        o = owner(t)
        if o is None or t == o or o in data: continue
        srcs = [s for s in srcs if s not in data]
        for s in set(srcs):
            if s != o:
                issues["BRANCH-INTO-BODY"].append((o, s, t)); break

    # ORPHAN gaps are measured from the furthest body end so far (bodies can overlap); an entry that
    # starts INSIDE an earlier entry's body is an OVERLAP (a fragment catalogued twice)
    hi_end, hi_own = None, None
    for f in starts:
        e = bend.get(f)
        if hi_end is not None and f <= hi_end:
            issues["OVERLAP"].append((f, hi_own, None))
        elif hi_end is not None and f > hi_end + 1:
            g = range(hi_end + 1, f, 2)
            if not all(r16(x) in (0x0000, 0x9FA0) for x in g) and \
               not any(frdis.dis1(x)[0].startswith(".word") for x in g):
                issues["ORPHAN"].append((hi_end + 1, hi_own, f - hi_end - 1))
        if e is not None and (hi_end is None or e > hi_end):
            hi_end, hi_own = e, f
    for n, va, path in k10d_headers.all_entries():
        root = k10d_headers.entries(path)[0][1] == va
        if root and va not in names:
            issues["TREE-MISSING"].append((va, None, n))
        if BASE <= va < CODE_HI and (r16(va) == 0x0000 or frdis.dis1(va)[0].startswith(".word")):
            issues["TREE-DATA"].append((va, None, n))
    if a.tree:
        issues = {k: [x for x in v if x[0] in tree or k in ("ORPHAN", "TREE-MISSING", "TREE-DATA")] for k, v in issues.items()}
    if a.range:
        lo, hi = (int(x, 16) for x in a.range.split(":"))
        issues = {k: [x for x in v if lo <= x[0] < hi] for k, v in issues.items()}
    print("catalog entries in code: %d" % len(starts))
    for k in ("DATA", "MIDINSN", "FALLTHRU", "BRANCHED", "BRANCH-INTO-BODY", "RETSITE", "OVERLAP", "ORPHAN", "TREE-MISSING", "TREE-DATA", "UNREF"):
        v = issues.get(k, [])
        print("  %-17s %6d" % (k, len(v)))
    if a.list:
        for f, o, x in sorted(issues.get(a.list, [])):
            print("%s %08x %-45s %s" % (a.list, f, names.get(f, "?")[:45],
                  ("from %08x %s" % (o, names.get(o, "?")[:40])) if o else "") + (" refs=%s" % x if a.list != "BRANCH-INTO-BODY" else " tgt=%08x" % x))
    bad = sum(len(issues.get(k, [])) for k in ("DATA", "MIDINSN", "FALLTHRU", "BRANCHED", "BRANCH-INTO-BODY", "RETSITE", "OVERLAP", "ORPHAN", "TREE-MISSING", "TREE-DATA"))
    sys.exit(1 if bad else 0)

if __name__ == "__main__":
    main()
