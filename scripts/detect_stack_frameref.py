#!/usr/bin/env python3
"""detect_stack_frameref.py — the B-19 class: a decompiled `&stack0xNNN` frame reference that fcc
compiles to the LITERAL address 0xffffffNN (not the frame), because globals.h declares every
`stack0xNNN` as an extern placed at its named address.

THE BUG (see BESTIARY B-19, root = cpucom_txn_table_setup): Ghidra names an unrecovered stack slot
`stack0xNNN` where NNN is the signed frame offset; the decompile takes `&stack0xNNN` to mean a
frame-relative pointer. But `extern uint8_t stack0xNNN;` links at the constant 0xffffffNN, so the
pointer is garbage — a store through it corrupts memory, a struct passed by it is read as garbage.

This lists every `&stack0xNNN` use with its file and line, grouped by function, so each can be given
the real frame-relative local it stood for. It does NOT auto-fix: the correct replacement is
per-function (the offset NNN names the slot, but the owning local/array is function-specific).

Ranking: a use is HIGHER risk when the derived pointer is STORED THROUGH or PASSED to a call (the
value escapes); LOWER when it only indexes a same-function paired copy whose bogus base cancels.

Usage: detect_stack_frameref.py [--reached <trace.ft>]   (--reached filters to functions whose
origVA appears in an FRN_FT boot trace — those are the ones that actually derail.)
"""
import os, re, sys, glob

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC  = os.path.join(ROOT, "cpu", "src")
REF  = re.compile(r'&stack0x([0-9a-fA-F]{8})')
HDR  = re.compile(r'@k10d\s+(\w+)\s+@\s+0x([0-9a-fA-F]{8})')

reached = None
if "--reached" in sys.argv:
    p = sys.argv[sys.argv.index("--reached") + 1]
    reached = set()
    for l in open(p):
        m = re.search(r'PC=0x([0-9a-f]+)', l)
        if m: reached.add(int(m.group(1), 16))

hits = []   # (file, origVA, name, line_no, text, risk)
for dp, _, fns in os.walk(SRC):
    for fn in sorted(fns):
        if not fn.endswith(".c"): continue
        path = os.path.join(dp, fn)
        txt = open(path, encoding="latin-1").read()
        if "&stack0x" not in txt: continue
        hm = HDR.search(txt[:400])
        name = hm.group(1) if hm else fn[:-2]
        va   = int(hm.group(2), 16) if hm else 0
        for i, line in enumerate(txt.splitlines(), 1):
            if "&stack0x" not in line: continue
            # risk: the derived pointer escapes (stored-through or passed to a call) vs local index
            escapes = ("=" in line and line.split("=")[0].strip().endswith(")")) \
                      or "(" in line.split("&stack0x")[0][-30:]   # arg position (rough)
            stored = bool(re.search(r'\*\s*\([^)]*\)\s*\(\s*&stack0x', line))  # *(T*)(&stack0x+..) =
            risk = "HIGH" if stored else ("MED" if escapes else "low")
            hits.append((os.path.relpath(path, ROOT), va, name, i, line.strip(), risk))

# group by function
byfn = {}
for h in hits: byfn.setdefault((h[1], h[2], h[0]), []).append(h)
shown = 0
print("B-19 &stack0xNNN frame-ref sites (fix each with the real frame-relative local):\n")
for (va, name, f), hs in sorted(byfn.items(), key=lambda kv: -len(kv[1])):
    if reached is not None and va not in reached: continue
    tag = " [REACHED]" if (reached and va in reached) else ""
    print(f"  {name} @ 0x{va:08x}  ({f})  {len(hs)} site(s){tag}")
    for _, _, _, ln, txt, risk in hs[:3]:
        print(f"      L{ln} [{risk}] {txt[:96]}")
    shown += 1
print(f"\n{len(hits)} total &stack0xNNN sites in {len(byfn)} functions"
      + (f"; {shown} reached by the trace" if reached is not None else ""))
