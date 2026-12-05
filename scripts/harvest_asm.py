#!/usr/bin/env python3
"""harvest_asm.py <function_name> [more names...]

Make a function fcc CANNOT faithfully recompile into byte-faithful assembler.

Some decompiled functions read incoming caller registers (r0_in / caller_rN / unaff_rN) or
set the stack pointer or never return — fcc models those reads as uninitialised locals and
invents a frame, producing code that diverges from the original (see BESTIARY B-8). For such a
function the only faithful implementation is the original bytes themselves. This tool emits them
as a SOFTUNE FASM911S source under cpu/gen/, with every `ldi:32 #addr` that targets a KNOWN
recompiled function rewritten to `LDI:32 #_symbol` so calls/jumps still reach the recompiled tree
(the data-only-harvest invariant: no original CODE address is ever executed), and all other bytes
emitted as `.DATA.B`. It then renames the decompiled .c to .c.handasm so it stops compiling a
duplicate symbol. cpu/build.sh assembles every cpu/gen/*.asm, so the function is picked up with no
further wiring.

Verify each result: a function with a relative branch to OUTSIDE its own body, or an ldi:32 that
loads a function address only as DATA, needs a human look (flagged in the output).
"""
import os, re, sys, struct, subprocess, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC  = os.path.join(ROOT, "cpu", "src")
GEN  = os.path.join(ROOT, "cpu", "gen")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frdis                                  # the ONE FR decoder (image, r16/r32, flow)
from frdis import FW, BASE, r16, r32

# VA -> function name, from every @k10d declaration in the tree (C + gen asm, root AND interior
# entries — one reader, scripts/k10d_headers.py). extent() needs them only to name interior labels.
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import k10d_headers
VA2NAME = {}
NAME2SRC = {}
for _n, _va, _p in k10d_headers.all_entries():
    VA2NAME.setdefault(_va, _n)
    NAME2SRC.setdefault(_n, _p)
FUNC_VAS = sorted(VA2NAME)

NORETURN = {va for va, n in VA2NAME.items() if n in ("kernel_panic",)}

def extent(va):
    # Flow-follow: scan linearly tracking the furthest forward branch target (maxtgt). The body
    # ends at the first TERMINATOR (ret/reti/ret:d / unconditional bra/jmp) past which nothing in
    # the body branches (maxtgt <= here).
    # A catalogued entry (FUNC_VAS) is a boundary ONLY when the code before it has terminated. The
    # catalog over-splits (e.g. 0x1000ea00, the kernel-config validator, is catalogued as 17
    # fragments that fall through / branch into one another). Stopping at such an entry truncates
    # the harvest: in place the fragment falls through into its neighbour, packed it falls off the
    # end into whatever the linker put next (d-1204: boot panic 0x1000). So an entry reached by
    # fall-through, or targeted by a branch from the body, is INTERIOR and the scan continues.
    import bisect
    pc = va; maxtgt = va; r12 = None                 # last ldi:32 target into r12 (call @r12 site)
    hard = va + 0x4000                               # sanity bound; a real function is never this long
    while pc < hard:
        w = r16(pc); kind, tgt, delay, sz = frdis.flow(pc)
        if kind in ('bra', 'bcc') and tgt > maxtgt: maxtgt = tgt
        na = pc + sz
        term = kind in ('ret', 'jmp', 'bra')
        # call @r12 / call:d @r12 to a NORETURN function (kernel_panic) ends the flow like a ret
        if kind == 'callr' and (w & 0xF) == 12 and r12 in NORETURN:
            term = True
        r12 = r32(pc+2) if ((w>>4)&0xFFF) == 0x9F8 and (w & 0xF) == 12 else (r12 if (w & 0xF) != 12 else None)
        end = na + (2 if delay else 0)               # a :D transfer includes its delay slot
        if term and maxtgt < end:                    # a branch TO end means end is reachable: continue
            return end
        pc = na
    raise SystemExit(f"!! extent({va:#x}): no terminator within {hard-va:#x} bytes")

def interior(va, end):
    """catalogued entries strictly inside [va,end) that sit on an INSTRUCTION BOUNDARY of this body.
    An entry inside an instruction (0x10011002 = low half of an ldi:32 immediate) is not code; it
    must not become a label (nor, via the header, a fnptr relocation target)."""
    b = set(); pc = va
    while pc < end: b.add(pc); pc += frdis.flow(pc)[3]
    return [(f, VA2NAME[f]) for f in FUNC_VAS if va < f < end and f in b]

def is_ldi32(w): return ((w>>4)&0xFFF) == 0x9F8     # ldi:32 #imm32, rI

# PC-relative transfers: call label12 (0xD0-0xD7, :D 0xD8-0xDF) and bra/bcc label9 (0xE0-0xEF,
# :D 0xF0-0xFF). Copied as literal bytes they only stay correct for targets INSIDE the harvested
# body (the body moves as one block). A target OUTSIDE the body (another function) must be emitted
# symbolically, or in the packed layout it lands at whatever sits at the same displacement — d338:
# the kernel init's `call init_kernel_timer_struct` landed in initialize_task_context.
BCC = ["BRA", "BNO", "BEQ", "BNE", "BC", "BNC", "BN", "BP", "BV", "BNV", "BLT", "BGE", "BLE", "BGT", "BLS", "BHI"]
def reltarget(pc, w):
    """(target, FASM mnemonic) for a PC-relative transfer at pc, else (None, None)."""
    kind, tgt, delay, _ = frdis.flow(pc)
    if kind == 'call': return tgt, "CALL:D" if delay else "CALL"
    if kind in ('bra', 'bcc'): return tgt, BCC[(w >> 8) & 0xF] + (":D" if delay else "")
    return None, None

def harvest(name, start=None, end=None, header=None, quiet=False):
    if name not in NAME2SRC:
        print(f"!! {name}: no @k10d source found"); return False
    va = start if start is not None else next(v for v,n in VA2NAME.items() if n==name)
    if end is None:
        end = extent(va)
    inner = interior(va, end)
    if header is None:
        header = [f"; @k10d {name} @ {va:#x}  (byte-faithful harvest; fcc-can-not-recompile, B-8)"]
    # every interior entry is declared too (k10d_headers reads them all) and gets an exported label
    header = header + [f"; @k10d {n} @ {f:#x}  (interior entry of {name})" for f, n in inner]
    out = header + [
           f"; {name} @ {va:#x} .. {end:#x} — byte-faithful harvest (fcc-can't-recompile; B-8).",
           f"; Generated by scripts/harvest_asm.py. ldi:32 loads of known functions are symbolic;",
           f"; every other byte is literal. Interior entries are exported labels.",
           "\t.SECTION\tCODE, CODE, ALIGN=2",
           f"\t.GLOBAL\t_{name}",
           f"_{name}:"]
    innerd = dict(inner)
    veneers = {}
    pc = va
    while pc < end:
        if pc in innerd:
            out += [f"\t.GLOBAL\t_{innerd[pc]}", f"_{innerd[pc]}:"]
        w = r16(pc)
        t, mn = reltarget(pc, w)
        if t is not None and not (va <= t < end):
            if t not in VA2NAME:
                print(f"!! {name}: {mn} at {pc:#x} leaves the body to {t:#x}, which has no symbol — not harvested")
                return False
            if not mn.startswith("CALL"):
                print(f"!! {name}: {mn} at {pc:#x} branches out of the body to {VA2NAME[t]} — needs a merge, not harvested")
                return False
            # call label12 reaches only +-4KB; the packed layout does not keep callee near caller
            # (E4329L at link). Route through a VENEER placed right after this body (always in
            # range): LDI:32 #target,R12 / JMP @R12. RP still holds the original return address, so
            # the target returns straight to the caller; the body keeps its exact size and every
            # internal displacement. R12 is the call scratch register (verified: no delay slot or
            # target in this tree reads it before writing).
            vn = f"_vnr_{name}_{VA2NAME[t]}"
            veneers.setdefault(vn, VA2NAME[t])
            out.append(f"\t{mn}\t{vn}")
            pc += 2; continue
        if is_ldi32(w) and pc+6 <= end:
            ri = w & 0xF
            imm = r32(pc+2)
            if imm in VA2NAME:                        # code address -> symbolic
                out.append(f"\tLDI:32\t#_{VA2NAME[imm]}, R{ri}")
                pc += 6; continue
            if BASE <= imm < 0x10622400 and 0x10008000 <= imm and not (va <= imm < end):
                # an unnamed address in the code region: a function the catalog lacks (or data in a
                # code gap). Left literal it still points at the ORIGINAL bytes = stock execution.
                UNNAMED.append((name, pc, imm))
            # literal ldi:32: emit ALL six bytes — stepping 2 at a time decodes the immediate as
            # instructions (0x1000e728: the low half 0xd3ca of #0x1000d3ca read as a CALL)
            for k in range(0, 6, 2):
                out.append("\t.DATA.B\t" + ",".join(f"0x{x:02x}" for x in FW[(pc+k-BASE):(pc+k-BASE)+2]))
            pc += 6; continue
        b = [FW[(pc-BASE)+k] for k in range(2)]
        out.append("\t.DATA.B\t" + ",".join(f"0x{x:02x}" for x in b))
        pc += 2
    for vn, tgt in veneers.items():
        out += [f"{vn}:\t\t\t\t; veneer (out-of-range call label12)", f"\tLDI:32\t#_{tgt}, R12", "\tJMP\t@R12"]
    out.append("\t.END")
    os.makedirs(GEN, exist_ok=True)
    ap = os.path.join(GEN, f"{name}.asm")
    # the interior fragments' own sources are now provided by this body: delete them (C or asm)
    subsumed = []
    for f, n in inner:
        sp = NAME2SRC.get(n)
        if sp and os.path.exists(sp) and os.path.abspath(sp) != os.path.abspath(ap):
            os.remove(sp); subsumed.append(n)
    new = "\n".join(out)+"\n"
    # write-if-changed: an unchanged harvest keeps its mtime, so the build doesn't reassemble it
    if not (os.path.exists(ap) and open(ap, encoding="utf-8").read() == new):
        open(ap, "w", encoding="utf-8").write(new)
    if not quiet or subsumed:
        print(f"ok {name}: {va:#x}..{end:#x} ({end-va} bytes), {len(inner)} interior, deleted {len(subsumed)} fragment sources")
    return True

def harvests():
    """[(va, end, name, path, header_lines)] for every byte-faithful harvest in cpu/gen."""
    rx = re.compile(r'^; (\w+) @ (0x[0-9a-f]+) \.\. (0x[0-9a-f]+) . byte-faithful harvest')
    res = []
    for p in sorted(glob.glob(os.path.join(GEN, "*.asm"))):
        lines = k10d_headers.header_text(p).splitlines()
        for k, l in enumerate(lines):
            m = rx.match(l)
            if m:
                hdr = [x for x in lines[:k] if "(interior entry of" not in x]
                res.append((int(m.group(2),16), int(m.group(3),16), m.group(1), p, hdr)); break
    return res

UNNAMED = []

def remerge(dry):
    """Re-cut every harvest to its TRUE extent: one disjoint body per real function, fragments the
    catalog split off become interior labels. Aborts a root that would swallow a non-harvest
    source (compiled C or a non-harvest gen asm) other than plain fragments."""
    hs = sorted(harvests())
    hv = {va for va, *_ in hs}
    roots = []
    for va, end, name, p, hdr in hs:
        e = extent(va)
        if roots and va < roots[-1][1]:
            roots[-1][1] = max(roots[-1][1], e); continue
        roots.append([va, e, name, p, hdr, end])
    # regenerate EVERY root: a harvest's ldi:32 symbolization depends on the whole tree's @k10d
    # table, so a header fixed elsewhere must re-symbolize the bytes here too
    print(f"{len(hs)} harvests -> {len(roots)} functions")
    nchg = 0
    for va, e, name, p, hdr, old in roots:
        foreign = [n for f, n in interior(va, e)
                   if NAME2SRC.get(n, "").endswith(".asm") and f not in hv
                   and os.path.abspath(NAME2SRC[n]) != os.path.abspath(p)]   # own interior labels are not foreign
        if foreign:
            print(f"  !! {name}: swallows non-harvest asm {foreign}; skipped"); continue
        before = open(p, encoding="utf-8").read() if os.path.exists(p) else ""
        if dry:
            if e != old: print(f"  {name:50s} {va:#x}  {old:#x} -> {e:#x}")
            continue
        harvest(name, va, e, header=hdr, quiet=True)
        if open(os.path.join(GEN, f"{name}.asm"), encoding="utf-8").read() != before:
            nchg += 1; print(f"  rewrote {name} ({va:#x}..{e:#x})")
    print(f"{nchg} file(s) changed")
    if UNNAMED:
        print(f"!! {len(UNNAMED)} ldi:32 load(s) of UNNAMED code-region addresses (stock exec if called):")
        for n, pc, imm in UNNAMED: print(f"     {n:45s} @{pc:#x}  #{imm:#x}")

if __name__ == "__main__":
    # harvest_asm.py <name>                 (extent from the function map)
    # harvest_asm.py <name> <start> <end>   (explicit whole-function extent, overriding a mis-split)
    if len(sys.argv) >= 2 and sys.argv[1] == "--remerge":
        remerge(dry="--dry" in sys.argv); sys.exit(0)
    if len(sys.argv) == 4:
        ok = harvest(sys.argv[1], int(sys.argv[2],16), int(sys.argv[3],16))
    elif len(sys.argv) >= 2:
        ok = all(harvest(n) for n in sys.argv[1:])
    else:
        print(__doc__); sys.exit(1)
    sys.exit(0 if ok else 1)
