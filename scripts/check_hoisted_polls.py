#!/usr/bin/env python3
"""
check_hoisted_polls.py — HARD gate check for GCC-hoisted polling loops.

Detects:
  1. Every FR30 self-branch (`bra .`, `blt .`, `beq .`, etc. where target == pc,
     excluding 0xffff erased-flash padding) in the candidate ELF.
  2. Every multi-instruction call-free, load-free CFG loop (Tarjan SCC) whose
     body has either NO exit edge or an exit condition testing only
     loop-invariant registers (never written inside the loop).

Each finding is checked structurally against the stock firmware image
(FWDC162B.BIN) — NO hardcoded function allowlist:
  - LEGIT if stock's same function has >= as many self-branches (1:1 match).
  - LEGIT if stock's same function tail-jumps (`jmp`) to a stock function that
    self-branches AND the C source explicitly calls `__halt()`.
  - LEGIT if stock's same function itself contains a loadless call-free cycle
    whose tested register is NOT loaded from memory in that function (e.g. a
    register-only parameter loop like dispatch_event_flag_0x20000000, as
    distinct from a hoisted memory load).
  - LEGIT if the C source explicitly terminates in Ghidra's `halt_baddata()`
    or `halt_unimplemented()` (at most 1 self-branch per halt call).

Everything else is a HARD FAIL (exit 1).

Usage:
  FR30_TOOLCHAIN=/home/memorai/fr30-toolchain \
    python3 scripts/check_hoisted_polls.py <firmware_gnu.elf> [--stock FWDC162B.BIN]
"""

import argparse
import glob
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import k10d_headers

UNCOND_BR = {"bra", "bra:d"}
COND_BR = {
    "beq", "beq:d", "bne", "bne:d", "bc", "bc:d", "bnc", "bnc:d",
    "bn", "bn:d", "bp", "bp:d", "bv", "bv:d", "bnv", "bnv:d",
    "blt", "blt:d", "bge", "bge:d", "ble", "ble:d", "bgt", "bgt:d",
    "bls", "bls:d", "bhi", "bhi:d",
}
ALL_BR = UNCOND_BR | COND_BR
TERM_NO_FALL = {"ret", "ret:d", "reti", "jmp", "jmp:d"}
LOADS = {
    "ld", "lduh", "ldub", "ldsh", "ldsb", "ldm0", "ldm1",
    "dmov", "dmovh", "dmovb",
    "btsth", "btstl", "bandh", "bandl", "borh", "borl", "beorh", "beorl",
    "xchb",
}
CALLS = {"call", "call:d", "int", "reti"}
FLAG_SETTERS = {
    "cmp", "cmp2", "add", "add2", "sub", "and", "or", "eor",
    "lsl", "lsr", "asr", "lsl2", "lsr2", "asr2",
}

FN_RE = re.compile(r"^([0-9a-f]+) <([^>]+)>:$")
INSN_RE = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f ]+?)\s{2,}([a-z][a-z0-9.:]*)\s*(.*)$")
K10D_HDR_RE = re.compile(r"/\*\s*@k10d\s+(\S+)\s+@\s+0x([0-9a-fA-F]+)")
STOCK_ROM_RE = re.compile(r"\(stock:\s*flash\s+0x([0-9a-fA-F]+)")
TGT_RE = re.compile(r"^(?:0x)?([0-9a-f]+)")
REG_RE = re.compile(r"\br\d+\b")

ROM_BASE = 0x10000000
ROM_END = 0x10800000


def find_objdump():
    tc = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
    p = os.path.join(tc, "bin", "fr30-elf-objdump")
    if os.path.isfile(p):
        return p
    return "fr30-elf-objdump"


def parse_objdump_elf(elf_path, objdump):
    out = subprocess.check_output([objdump, "-d", elf_path], text=True)
    funcs = {}
    cur = None
    for line in out.splitlines():
        m = FN_RE.match(line)
        if m:
            name = m.group(2)
            if name.startswith(".L"):
                continue
            cur = name
            funcs.setdefault(cur, [])
            continue
        if cur is None:
            continue
        m = INSN_RE.match(line)
        if m:
            funcs[cur].append((
                int(m.group(1), 16),
                m.group(2).strip(),
                m.group(3),
                m.group(4).strip(),
            ))
    return funcs


def build_cfg_and_sccs(insns):
    n = len(insns)
    addr_to_i = {a: i for i, (a, _, _, _) in enumerate(insns)}
    adj = [[] for _ in range(n)]
    skip_delay = set()
    for i, (addr, raw, mnem, ops) in enumerate(insns):
        if raw == "ff ff" or i in skip_delay:
            continue
        is_d = mnem.endswith(":d")
        next_i = i + 2 if is_d else i + 1
        if is_d and i + 1 < n:
            skip_delay.add(i + 1)
        if mnem in UNCOND_BR:
            tm = TGT_RE.match(ops)
            if tm:
                tgt = int(tm.group(1), 16)
                if tgt in addr_to_i:
                    adj[i].append(addr_to_i[tgt])
        elif mnem in COND_BR:
            tm = TGT_RE.match(ops)
            if tm:
                tgt = int(tm.group(1), 16)
                if tgt in addr_to_i:
                    adj[i].append(addr_to_i[tgt])
            if next_i < n:
                adj[i].append(next_i)
        elif mnem in TERM_NO_FALL:
            pass
        else:
            if next_i < n:
                adj[i].append(next_i)

    # Iterative Tarjan SCC
    index = [-1] * n
    low = [0] * n
    on_stack = [False] * n
    stack = []
    idx_cnt = 0
    sccs = []
    for start in range(n):
        if index[start] != -1:
            continue
        call_stack = [(start, 0)]
        index[start] = low[start] = idx_cnt
        idx_cnt += 1
        stack.append(start)
        on_stack[start] = True
        while call_stack:
            v, ei = call_stack[-1]
            if ei < len(adj[v]):
                call_stack[-1] = (v, ei + 1)
                w = adj[v][ei]
                if index[w] == -1:
                    index[w] = low[w] = idx_cnt
                    idx_cnt += 1
                    stack.append(w)
                    on_stack[w] = True
                    call_stack.append((w, 0))
                elif on_stack[w]:
                    if index[w] < low[v]:
                        low[v] = index[w]
            else:
                call_stack.pop()
                if call_stack:
                    pv = call_stack[-1][0]
                    if low[v] < low[pv]:
                        low[pv] = low[v]
                if low[v] == index[v]:
                    comp = []
                    while True:
                        w = stack.pop()
                        on_stack[w] = False
                        comp.append(w)
                        if w == v:
                            break
                    if len(comp) > 1 or (v in adj[v]):
                        sccs.append(sorted(comp))
    return sccs, adj


def dest_reg(mnem, ops):
    if mnem.startswith(("st", "cmp", "b", "ret", "jmp", "nop", "call", "int", "enter", "leave", "btst")):
        return None
    parts = [p.strip() for p in ops.split(",")]
    if not parts:
        return None
    dst = parts[-1]
    if re.match(r"^r\d+$", dst):
        return dst
    return None


def scan_elf_suspects(funcs):
    """Return dict: fn_name (without leading '_') -> list of (kind, addr, desc)."""
    suspects = {}
    for sym, insns in funcs.items():
        fn = sym[1:] if sym.startswith("_") else sym
        sccs, adj = build_cfg_and_sccs(insns)
        for comp in sccs:
            comp_set = set(comp)
            full_idxs = set(comp)
            for i in comp:
                if insns[i][2].endswith(":d") and i + 1 < len(insns):
                    full_idxs.add(i + 1)
            body = [insns[i] for i in sorted(full_idxs)]
            mnems = [m for (_, _, m, _) in body]

            if len(comp) == 1:
                a, r, m, o = insns[comp[0]]
                if r != "ff ff" and m in ALL_BR:
                    suspects.setdefault(fn, []).append(("self_branch", a, f"{m} {o}"))
                continue

            # Multi-instruction cycle: flag if no load and no call, AND either
            # no exit edge or an exit condition testing only loop-invariant regs.
            if any(m in CALLS for m in mnems) or any(m in LOADS for m in mnems):
                continue

            exits = [i for i in comp if any(w not in comp_set for w in adj[i])]
            if not exits:
                last_i = max(comp)
                if insns[last_i][2] in COND_BR and last_i + (2 if insns[last_i][2].endswith(":d") else 1) >= len(insns):
                    continue
                suspects.setdefault(fn, []).append(
                    ("loadless_infinite", insns[comp[0]][0], f"{len(body)}-insn loadless loop")
                )
                continue

            written = set()
            for (_, _, m, o) in body:
                d = dest_reg(m, o)
                if d:
                    written.add(d)
            for ei in exits:
                for back in range(1, 4):
                    pi = ei - back
                    if pi >= 0 and pi in full_idxs:
                        pm, po = insns[pi][2], insns[pi][3]
                        if pm in FLAG_SETTERS:
                            regs = set(REG_RE.findall(po))
                            if regs and not (regs & written):
                                suspects.setdefault(fn, []).append(
                                    ("loadless_invariant_exit", insns[ei][0],
                                     f"{pm} {po} / {insns[ei][2]} {insns[ei][3]}")
                                )
                            break
    return suspects


def load_source_catalog(src_root):
    """Map fn_name -> (rom_va, c_path, func_text) across ALL @k10d functions in all .c files,
    and build tight sorted ROM VA boundaries (including cpu/gen/*.asm entries)."""
    cat = {}
    for fn in k10d_headers.all_c_functions(src_root):
        entry = (fn.rom_va, fn.path, fn.text)
        cat[fn.c_name] = entry
        cat.setdefault(fn.orig_name, entry)
    bounds = k10d_headers.rom_va_bounds(src_root, include_asm=True)
    va_to_end = {va: hi for va, (_, hi) in bounds.items()}
    return cat, va_to_end


def disasm_stock_range(stock_bytes, objdump, start_va, end_va):
    if start_va is None or not (ROM_BASE <= start_va < ROM_END):
        return []
    off = start_va - ROM_BASE
    length = max(0, min(end_va - start_va, len(stock_bytes) - off))
    if length == 0:
        return []
    chunk = stock_bytes[off:off + length]
    with tempfile.NamedTemporaryFile(dir=os.environ.get("TMPDIR", "/dev/shm"), suffix=".bin", delete=True) as tf:
        tf.write(chunk)
        tf.flush()
        out = subprocess.check_output(
            [objdump, "-D", "-b", "binary", "-m", "fr30", "-EB",
             f"--adjust-vma={hex(start_va)}", tf.name],
            text=True,
        )
    insns = []
    for line in out.splitlines():
        m = INSN_RE.match(line)
        if m:
            insns.append((
                int(m.group(1), 16),
                m.group(2).strip(),
                m.group(3),
                m.group(4).strip(),
            ))
    return insns


def count_stock_self_branches(insns):
    cnt = 0
    for a, r, m, o in insns:
        if r == "ff ff" or m not in ALL_BR:
            continue
        tm = TGT_RE.match(o)
        if tm and int(tm.group(1), 16) == a:
            cnt += 1
    return cnt


def stock_tail_jumps_to_halt(stock_bytes, objdump, insns, va_to_end):
    """True if stock insns contain `ldi:32 target, rX; jmp @rX` where target self-branches."""
    last_ldi = {}
    for a, r, m, o in insns:
        if m in ("ldi:32", "ldi:20"):
            parts = [p.strip() for p in o.split(",")]
            if len(parts) == 2 and parts[0].startswith("0x"):
                try:
                    last_ldi[parts[1]] = int(parts[0], 16)
                except ValueError:
                    pass
        elif m in ("jmp", "jmp:d") and o.startswith("@"):
            reg = o[1:].strip()
            tgt = last_ldi.get(reg)
            if tgt and tgt in va_to_end:
                tinsns = disasm_stock_range(stock_bytes, objdump, tgt, va_to_end[tgt])
                if count_stock_self_branches(tinsns) > 0:
                    return True
    return False


def stock_has_register_only_spin(insns):
    """
    True if stock's own load-free, call-free CFG subgraph contains a cycle whose
    tested register is NEVER loaded from memory anywhere in the stock function.
    Distinguishes e.g. dispatch_event_flag_0x20000000 (parameter-only else-loop
    `mov r9,r12; and r10,r12; beq +0x3a; cmp #0,r9; bne -0x40`) from:
      - functions where stock re-reads memory inside the loop (deleting loads
        breaks the cycle), and
      - stock-hoisted memory loads like unit-210 (`lduh @r1,r0` loads r0
        before `cmp #0,r0; bne`).
    """
    # Collect registers that ever receive a memory load in this stock function
    loaded_regs = set()
    blocked = set()
    for i, (_, _, m, o) in enumerate(insns):
        if m in LOADS or m in CALLS:
            blocked.add(i)
        if m in ("ld", "lduh", "ldub", "ldsh", "ldsb"):
            d = dest_reg(m, o)
            if d:
                loaded_regs.add(d)

    # Build CFG with load/call instructions removed (cut edges into/out of them)
    _, full_adj = build_cfg_and_sccs(insns)
    n = len(insns)
    adj = [[] if i in blocked else [w for w in full_adj[i] if w not in blocked] for i in range(n)]

    # Iterative Tarjan on the loadless/call-free subgraph
    index = [-1] * n
    low = [0] * n
    on_stack = [False] * n
    stack = []
    idx_cnt = 0
    sccs = []
    for start in range(n):
        if start in blocked or index[start] != -1:
            continue
        call_stack = [(start, 0)]
        index[start] = low[start] = idx_cnt
        idx_cnt += 1
        stack.append(start)
        on_stack[start] = True
        while call_stack:
            v, ei = call_stack[-1]
            if ei < len(adj[v]):
                call_stack[-1] = (v, ei + 1)
                w = adj[v][ei]
                if index[w] == -1:
                    index[w] = low[w] = idx_cnt
                    idx_cnt += 1
                    stack.append(w)
                    on_stack[w] = True
                    call_stack.append((w, 0))
                elif on_stack[w]:
                    if index[w] < low[v]:
                        low[v] = index[w]
            else:
                call_stack.pop()
                if call_stack:
                    pv = call_stack[-1][0]
                    if low[v] < low[pv]:
                        low[pv] = low[v]
                if low[v] == index[v]:
                    comp = []
                    while True:
                        w = stack.pop()
                        on_stack[w] = False
                        comp.append(w)
                        if w == v:
                            break
                    if len(comp) > 1 or (v in adj[v]):
                        sccs.append(sorted(comp))

    for comp in sccs:
        if len(comp) == 1:
            continue
        tested = set()
        for i in comp:
            _, _, m, o = insns[i]
            if m in ("cmp", "cmp2"):
                tested.update(REG_RE.findall(o))
        if tested and not (tested & loaded_regs):
            return True
    return False


def run_self_test():
    """Known-answer adversarial self-test for hoisted-poll detection and multi-function lookup."""
    # 1. BAD: direct self-branch (GCC hoisted polling loop into `bra .`)
    bad_sb = {"_hoisted_sb": [(0x10840000, "e0 00", "bra", "10840000")]}
    s1 = scan_elf_suspects(bad_sb)
    assert "hoisted_sb" in s1 and s1["hoisted_sb"][0][0] == "self_branch", f"Missed self_branch: {s1}"

    # 2. BAD: multi-insn loadless loop with invariant exit condition (r4 never written in loop)
    bad_inv = {"_hoisted_inv": [
        (0x10840010, "a4 00", "cmp", "#0, r4"),
        (0x10840012, "e3 fe", "bne", "10840010"),
        (0x10840014, "97 20", "ret", ""),
    ]}
    s2 = scan_elf_suspects(bad_inv)
    assert "hoisted_inv" in s2 and s2["hoisted_inv"][0][0] == "loadless_invariant_exit", f"Missed loadless_invariant_exit: {s2}"

    # 3. BAD: multi-insn loadless infinite loop (no exit edge)
    bad_inf = {"_hoisted_inf": [
        (0x10840020, "9f a0", "nop", ""),
        (0x10840022, "e0 fe", "bra", "10840020"),
    ]}
    s3 = scan_elf_suspects(bad_inf)
    assert "hoisted_inf" in s3 and s3["hoisted_inf"][0][0] == "loadless_infinite", f"Missed loadless_infinite: {s3}"

    # 4. GOOD: real volatile polling loop reloads memory inside the cycle
    good_poll = {"_real_poll": [
        (0x10840030, "06 40", "ldub", "@r4, r0"),
        (0x10840032, "a4 00", "cmp", "#0, r0"),
        (0x10840034, "e3 fd", "bne", "10840030"),
        (0x10840036, "97 20", "ret", ""),
    ]}
    s4 = scan_elf_suspects(good_poll)
    assert not s4, f"False-flagged real polling loop: {s4}"

    # 5. GOOD: counted loop mutates its tested register r5 inside the loop
    good_cnt = {"_counted_loop": [
        (0x10840040, "a6 f5", "add", "#-1, r5"),
        (0x10840042, "a4 05", "cmp", "#0, r5"),
        (0x10840044, "e3 fd", "bne", "10840040"),
        (0x10840046, "97 20", "ret", ""),
    ]}
    s5 = scan_elf_suspects(good_cnt)
    assert not s5, f"False-flagged counted loop: {s5}"

    # 6. Multi-function nested-dir catalog isolation (fn #1 __halt() MUST NOT leak into fn #2)
    with tempfile.TemporaryDirectory() as td:
        nested = os.path.join(td, "sub", "deep")
        os.makedirs(nested, exist_ok=True)
        p = os.path.join(nested, "multi.c")
        with open(p, "w") as f:
            f.write(
                "/* @k10d old_halt @ 0x10400000 @end */\n"
                "void fn_with_halt(void) { __halt(); }\n\n"
                "/* @k10d old_poll @ 0x10400020 @end */\n"
                "void fn_no_halt(volatile int *p) { while (*p) {} }\n"
            )
        cat, _ = load_source_catalog(td)
        assert "fn_with_halt" in cat and "fn_no_halt" in cat, f"Missing multi-func entries: {list(cat)}"
        assert "__halt();" in cat["fn_with_halt"][2]
        assert "__halt();" not in cat["fn_no_halt"][2], "Neighbor __halt() leaked into fn #2!"

    print("PASS: check_hoisted_polls --self-test: 6/6 known-answer tests passed")
    return 0


def main():
    script_dir = os.path.dirname(os.path.abspath(__file__))
    repo_root = os.path.dirname(script_dir)

    ap = argparse.ArgumentParser(description="Check FR30 ELF for GCC-hoisted polling loops.")
    ap.add_argument("elf", nargs="?", help="Path to candidate firmware_gnu.elf")
    ap.add_argument("--stock", default="/home/memorai/k10d-re/FWDC162B.BIN",
                    help="Path to stock FWDC162B.BIN")
    ap.add_argument("--src", default=os.path.join(repo_root, "cpu", "src"),
                    help="Path to cpu/src directory")
    ap.add_argument("--self-test", action="store_true",
                    help="Run known-answer unit tests and exit")
    args = ap.parse_args()

    if args.self_test:
        return run_self_test()

    if not args.elf:
        print("FAIL: ELF argument required (or pass --self-test)", file=sys.stderr)
        return 1

    objdump = find_objdump()
    if not os.path.isfile(args.elf):
        print(f"FAIL: ELF not found: {args.elf}", file=sys.stderr)
        return 1
    if not os.path.isfile(args.stock):
        print(f"FAIL: stock image not found: {args.stock}", file=sys.stderr)
        return 1

    with open(args.stock, "rb") as f:
        stock_bytes = f.read()

    cat, va_to_end = load_source_catalog(args.src)
    funcs = parse_objdump_elf(args.elf, objdump)
    suspects = scan_elf_suspects(funcs)

    total_findings = sum(len(v) for v in suspects.values())
    legit_stock_sb = 0
    legit_other = 0
    failures = []

    for fn in sorted(suspects):
        items = suspects[fn]
        rom_va, c_path, c_src = cat.get(fn, (None, None, ""))

        stock_insns = []
        stock_sb = 0
        if rom_va is not None and rom_va in va_to_end:
            stock_insns = disasm_stock_range(stock_bytes, objdump, rom_va, va_to_end[rom_va])
            stock_sb = count_stock_self_branches(stock_insns)

        # Case 1: 1:1 stock self-branch count match
        if len(items) <= stock_sb:
            legit_stock_sb += len(items)
            continue

        # Case 2: stock tail-jumps to a self-branching halt function AND C calls __halt()
        if len(items) == 1 and "__halt();" in c_src and stock_tail_jumps_to_halt(stock_bytes, objdump, stock_insns, va_to_end):
            legit_other += 1
            continue

        # Case 3: stock itself has a loadless register-only spin cycle (no memory load feeds it)
        if len(items) == 1 and stock_has_register_only_spin(stock_insns):
            legit_other += 1
            continue

        # Case 4: Ghidra unimplemented/baddata halt stub
        halt_stubs = c_src.count("halt_baddata()") + c_src.count("halt_unimplemented()")
        if halt_stubs > 0 and len(items) <= halt_stubs:
            legit_other += len(items)
            continue

        failures.append((fn, rom_va, stock_sb, c_path, items))

    fail_sites = sum(len(x[4]) for x in failures)
    print(f"check_hoisted_polls: {len(funcs)} functions scanned; "
          f"{total_findings} self-branch/loadless-spin site(s) "
          f"({legit_stock_sb} matched stock self-branches, "
          f"{legit_other} verified non-poll halts/spins, "
          f"{fail_sites} HOISTED POLL(S) across {len(failures)} function(s))")

    if failures:
        for fn, rom_va, stock_sb, c_path, items in failures:
            va_s = hex(rom_va) if rom_va is not None else "unknown"
            rel = os.path.relpath(c_path, repo_root) if c_path else "unknown"
            print(f"  FAIL {fn} (stock {va_s}, stock_sb={stock_sb}, gcc={len(items)}) [{rel}]:")
            for kind, addr, desc in items[:4]:
                print(f"       {kind} @ {hex(addr)}: {desc}")
            if len(items) > 4:
                print(f"       ... (+{len(items) - 4} more)")
        return 1

    print("  PASS: 0 hoisted polls")
    return 0


if __name__ == "__main__":
    sys.exit(main())
