#!/usr/bin/env python3
"""strip_spills.py -- remove fcc's gratuitous register SPILLS from a generated .asm.

fcc911s is a conservative register allocator: it frequently parks a value on the stack frame and
reloads it a few instructions later, WITHIN THE SAME BASIC BLOCK -- i.e. with no call or branch in
between that could have clobbered the register. The original Pentax compiler kept such values in
registers. These round-trips are pure bloat: dead memory traffic that also buries the real logic
when reading the disassembly.

This is NOT an attempt to match the original compiler's output (impossible -- it is gone). It is a
behaviour-preserving peephole that deletes provably-useless instructions so the firmware is leaner
and the genuine differences are legible. The ONLY correctness oracle is the differential boot-check
(scripts/codiff.sh) -- run it before and after and require no regression.

Each cpu/out/obj/<fn>.asm is exactly ONE function, so the whole file is the whole function.

Transform (conservative, within a single basic block -- barrier = label/CALL/B*/JMP/RET/INT/ENTER/
LEAVE/STM/LDM):
  ST  Rn, @(FP|SP, D)        # spill
    ...no barrier, Rn not written, slot @(B,D) not otherwise touched, no reg-indexed @(B,*)...
  LD  @(FP|SP, D), Rm        # reload
->  the reload becomes  MOV Rn, Rm   (deleted outright if Rm == Rn), and
    the spill STORE is deleted too IF that slot is loaded nowhere else in the function AND the
    function has no register-indexed frame access (which could alias the slot).

Frame SIZE is left untouched (ENTER #N unchanged): a vacated slot simply goes unused, so no other
SP-relative offset shifts. Register widths are matched (word ST<->LD only); byte/half spills and
any ambiguous case are left exactly as fcc emitted them.

  strip_spills.py <file.asm> [...]        # rewrite in place; prints per-file counts
  strip_spills.py --report <file.asm>     # show what WOULD change, do not write
"""
import re, sys

FRAME_STORE = re.compile(r'^(\s*)ST\s+(R\d+)\s*,\s*@\((FP|SP)\s*,\s*(-?\d+)\)\s*$')
FRAME_LOAD  = re.compile(r'^(\s*)LD\s+@\((FP|SP)\s*,\s*(-?\d+)\)\s*,\s*(R\d+)\s*$')
# any frame reference with a REGISTER index (could alias a numbered slot): @(FP,Rk) / @(SP,Rk)
FRAME_REGIDX= re.compile(r'@\((FP|SP)\s*,\s*R\d+\)')
# a frame reference to a specific constant slot
def slot_ref(base, disp): return re.compile(r'@\(%s\s*,\s*%s\)' % (base, disp))
BARRIER = re.compile(r'^\s*(CALL|RET|JMP|INT|ENTER|LEAVE|STM\d?|LDM\d?|B[A-Z0-9]+)\b|^\s*[A-Za-z_.$][\w.$]*:')
DELAYED = re.compile(r':[dD]\b')                         # a transfer with a delay slot (CALL20:D, B..:D)
INSN    = re.compile(r'^\s*\S')                          # a non-blank line

def delay_slots(lines):
    """indices that are a DELAY SLOT (execute before the preceding :D transfer): a deletion there
    would pull the next instruction into the slot and change control flow. Rewrites-in-place are OK."""
    ds, prev = set(), None
    for i, l in enumerate(lines):
        if not INSN.match(l): continue
        if prev is not None and DELAYED.search(lines[prev]): ds.add(i)
        prev = i
    return ds
# instruction whose FINAL operand is a bare register => that register is written (over-approximates:
# CMP/MUL get flagged too, which only makes us MORE conservative -- never less safe).
WRITES_LAST = re.compile(r',\s*(R\d+)\s*$')
JUST_REG    = re.compile(r'^\s*\w[\w:]*\s+(R\d+)\s*$')   # single-operand dest, e.g. EXTSH Rn

def dest_reg(line):
    if FRAME_STORE.match(line): return None            # ST writes memory, not a reg
    m = WRITES_LAST.search(line)
    if m: return m.group(1)
    m = JUST_REG.match(line)
    if m: return m.group(1)
    return None

def analyze(lines):
    """return (reload_rewrites, store_removals) index sets / maps, conservatively."""
    n = len(lines)
    has_regidx = any(FRAME_REGIDX.search(l) for l in lines)
    reload_to_mov = {}     # load_idx -> (Rn, Rm)
    paired_slots  = {}     # (base,disp) -> list of store_idx that fed ONLY converted reloads
    store_for = {}         # store_idx -> (base,disp)
    for i, l in enumerate(lines):
        ms = FRAME_STORE.match(l)
        if not ms: continue
        _, rn, base, disp = ms.groups()
        slot = slot_ref(base, disp)
        for j in range(i + 1, n):
            lj = lines[j]
            if BARRIER.match(lj): break
            ml = FRAME_LOAD.match(lj)
            if ml and ml.group(2) == base and ml.group(3) == disp:
                rm = ml.group(4)
                reload_to_mov[j] = (rn, rm)
                paired_slots.setdefault((base, disp), []).append(i)
                store_for[i] = (base, disp)
                break
            # any other touch of this exact slot, or any reg-indexed frame access -> unsafe, stop
            if slot.search(lj) or FRAME_REGIDX.search(lj): break
            if dest_reg(lj) == rn: break            # Rn clobbered before reload
    # decide store removals: a store is removable iff NO register-indexed frame access anywhere AND
    # the slot it writes is LOADED nowhere else in the function (every load of it was converted).
    remove_stores = set()
    if not has_regidx:
        # which (base,disp) slots still have a surviving (unconverted) constant-offset load?
        surviving_load_slots = set()
        for j, l in enumerate(lines):
            ml = FRAME_LOAD.match(l)
            if ml and j not in reload_to_mov:
                surviving_load_slots.add((ml.group(2), ml.group(3)))
        for s_idx, slot in store_for.items():
            if slot not in surviving_load_slots:
                remove_stores.add(s_idx)
    return reload_to_mov, remove_stores

def transform(lines):
    reload_to_mov, remove_stores = analyze(lines)
    ds = delay_slots(lines)                          # never DELETE an instruction in a delay slot
    out = []
    n_mov = n_delload = n_delstore = 0
    for i, l in enumerate(lines):
        if i in remove_stores and i not in ds:
            n_delstore += 1; continue
        if i in reload_to_mov:
            rn, rm = reload_to_mov[i]
            indent = (FRAME_LOAD.match(l).group(1))
            if rn == rm and i not in ds:
                n_delload += 1; continue            # MOV Rn,Rn == nop (safe to drop, not in a slot)
            out.append(f"{indent}MOV\t{rn}, {rm}"); n_mov += 1; continue
        out.append(l)
    return out, (n_mov, n_delload, n_delstore)

# ================================================================================================
# ORIGINAL-GUIDED CROSS-CALL spills: fcc also spills callee-saved regs (R8-R11) AROUND calls. By the
# FR ABI those survive a call, so the spill is needless -- UNLESS the callee is a trap/hand-asm that
# clobbers them. The original firmware is the oracle: a callee that SAVES Rn in its prologue (stm1
# mask) or never writes Rn preserves it. This analysis is for the VIEW layer (asmdiff / the sweeper),
# NOT the boot firmware -- a wrong call here only mis-renders a diff, it can never break a boot.
# ------------------------------------------------------------------------------------------------
import os as _os, subprocess as _sub, sqlite3 as _sql
_FRDIS = _os.path.join(_os.path.dirname(_os.path.abspath(__file__)), "frdis.py")
_CATALOG = "/home/memorai/k10d-re/harness2/catalog.sqlite"
# stm1 mask bit -> register: bit7=R8, bit6=R9, bit5=R10, bit4=R11 (verified: fcc STM1 (R8..R11) == 0xf0)
_SAVED_BIT = {0x80: 'R8', 0x40: 'R9', 0x20: 'R10', 0x10: 'R11'}
CALLEE_SAVED = ('R8', 'R9', 'R10', 'R11')
_name2va = None; _preserve_cache = {}

def _index():
    global _name2va
    if _name2va is None:
        import glob as _g
        _name2va = {}
        hdr = re.compile(r'@k10d\s+(\w+)\s+@\s+(0x[0-9a-f]+)')
        for f in _g.glob(_os.path.join(_os.path.dirname(_FRDIS), "..", "cpu/src", "*", "*.c")):
            try: t = open(f, encoding="latin-1").read(3000)
            except OSError: continue
            m = hdr.search(t)
            if m: _name2va[m.group(1)] = int(m.group(2), 16)
    return _name2va

def _body_end(va):
    try:
        c = _sql.connect(f"file:{_CATALOG}?mode=ro", uri=True)
        r = c.execute("SELECT body_end FROM ranges WHERE va=?", (va,)).fetchone(); c.close()
        if r and r[0]: return int(r[0])
    except _sql.Error: pass
    return va + 0x600

def preserved_regs(callee_va):
    """set of callee-saved regs (of R8-R11) that the ORIGINAL function at callee_va preserves:
    saved by its prologue stm1, or never written anywhere in its body."""
    if callee_va in _preserve_cache: return _preserve_cache[callee_va]
    try:
        out = _sub.run([sys.executable, _FRDIS, hex(callee_va), hex(_body_end(callee_va))],
                       capture_output=True, text=True, timeout=30).stdout
    except Exception:
        _preserve_cache[callee_va] = set(); return set()        # unknown -> preserve nothing (keep spills)
    saved = set()
    m = re.search(r'\bstm1 \(0x([0-9a-f]+)\)', out)
    if m:
        mask = int(m.group(1), 16)
        for bit, reg in _SAVED_BIT.items():
            if mask & bit: saved.add(reg)
    written = set(re.findall(r',\s*(r(?:8|9|10|11))\b', out))  # frdis lowercase dest
    written = {w.upper() for w in written}
    pres = set()
    for r in CALLEE_SAVED:
        if r in saved or r.lower() not in {w.lower() for w in written}: pres.add(r)
    _preserve_cache[callee_va] = pres
    return pres

CALL_LINE = re.compile(r'^\s*CALL\w*(?::[dD])?\s+_?(\w+)')

def analyze_crosscall(lines):
    """cross-call spills removable per the original-firmware oracle. Returns (reload_to_mov, stores).
    A spill ST Rn,@slot ... [calls] ... LD @slot,Rm is removable iff Rn is callee-saved AND every
    intervening CALL targets a function that PRESERVES Rn (per preserved_regs)."""
    n = len(lines); idx = _index()
    reload_to_mov = {}; remove_stores = set(); store_for = {}
    has_regidx = any(FRAME_REGIDX.search(l) for l in lines)
    for i, l in enumerate(lines):
        ms = FRAME_STORE.match(l)
        if not ms: continue
        _, rn, base, disp = ms.groups()
        if rn not in CALLEE_SAVED: continue
        slot = slot_ref(base, disp); ok = True
        for j in range(i + 1, n):
            lj = lines[j]
            cm = CALL_LINE.match(lj)
            if cm:
                tgt = idx.get(cm.group(1))
                if tgt is None or rn not in preserved_regs(tgt): ok = False; break   # callee may clobber Rn
                continue
            if re.match(r'^\s*(RET|JMP|INT)\b', lj) or re.match(r'^\s*[A-Za-z_.$][\w.$]*:', lj): ok = False; break
            ml = FRAME_LOAD.match(lj)
            if ml and ml.group(2) == base and ml.group(3) == disp:
                if ok: reload_to_mov[j] = (rn, ml.group(4)); store_for[i] = (base, disp)
                break
            if slot.search(lj) or FRAME_REGIDX.search(lj): break
            if dest_reg(lj) == rn: break
    if not has_regidx:
        surviving = {(FRAME_LOAD.match(l).group(2), FRAME_LOAD.match(l).group(3))
                     for j, l in enumerate(lines) if FRAME_LOAD.match(l) and j not in reload_to_mov}
        for s_idx, slot in store_for.items():
            if slot not in surviving: remove_stores.add(s_idx)
    return reload_to_mov, remove_stores

def clean(text, cross_call=False):
    """Return (cleaned_text, stats). within-BB always; cross_call adds the original-guided pass.
    For the VIEW layer only. stats = dict(mov, del_reload, del_store)."""
    lines = text.split("\n")
    r1, s1 = analyze(lines)
    r2, s2 = analyze_crosscall(lines) if cross_call else ({}, set())
    reloads = {**r1, **r2}; stores = s1 | s2
    ds = delay_slots(lines)
    out = []; nm = ndl = nds = 0
    for i, l in enumerate(lines):
        if i in stores and i not in ds: nds += 1; continue
        if i in reloads:
            rn, rm = reloads[i]; indent = FRAME_LOAD.match(l).group(1)
            if rn == rm and i not in ds: ndl += 1; continue
            out.append(f"{indent}MOV\t{rn}, {rm}"); nm += 1; continue
        out.append(l)
    return "\n".join(out), dict(mov=nm, del_reload=ndl, del_store=nds)

def main():
    args = sys.argv[1:]
    report = False
    if args and args[0] == "--report": report = True; args = args[1:]
    if not args: print(__doc__); return
    tot = [0, 0, 0]
    for path in args:
        try:
            lines = open(path, errors="ignore").read().split("\n")
        except OSError as e:
            print(f"  (skip {path}: {e})"); continue
        new, (nm, ndl, nds) = transform(lines)
        tot[0] += nm; tot[1] += ndl; tot[2] += nds
        if nm or ndl or nds:
            removed = nm + ndl + nds
            print(f"{path}: reload->MOV {nm}, reload deleted {ndl}, dead spill-store deleted {nds} "
                  f"(-{ndl+nds} instrs net, {nm} LD->MOV)")
            if report:
                rtm, rs = analyze(lines)
                for j,(rn,rm) in sorted(rtm.items()):
                    print(f"    L{j+1}: {lines[j].strip()}   ->   MOV {rn},{rm}" if rn!=rm
                          else f"    L{j+1}: {lines[j].strip()}   ->   (deleted, same reg)")
                for s in sorted(rs): print(f"    L{s+1}: {lines[s].strip()}   ->   (dead store, deleted)")
            else:
                open(path, "w").write("\n".join(new))
    print(f"TOTAL: {tot[0]} LD->MOV, {tot[1]} reloads deleted, {tot[2]} spill-stores deleted "
          f"({tot[1]+tot[2]} instructions removed)" + ("  [REPORT ONLY]" if report else "  [written]"))

if __name__ == "__main__":
    main()
