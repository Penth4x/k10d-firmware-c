#!/usr/bin/env python3
"""check_reg_unset.py — HARD gate check for live __frv_reg_unset(4..7) sentinel bugs.

Flags any call in cpu/src/ passing __frv_reg_unset(R) (which expands to 0!)
into a callee whose stock FR30 machine code reads rR before clobbering it
(recursively through direct passthrough calls), excluding:
  - comment text and __frv_stub.c
  - unreferenced Ghidra interior tail chunks (r0_in / r1_in / in_ZF / caller_r*
    or unreferenced 8-byte tail FUN_1051f9be)
  - varargs sprintf (0x10545140) whose prologue unconditionally executes
    `stm0 (r4,r5,r6,r7)` regardless of format string arity.

Exit status: 0 if clean, 1 if any violations found.
"""
import os
import pathlib
import re
import subprocess
import sys

STOCK_BIN = os.environ.get("K10D_STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")
OBJDUMP = os.path.join(
    os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"),
    "bin",
    "fr30-elf-objdump",
)
SPRINTF_VA = 0x10545140
INTERIOR_TAIL_ALLOWLIST = {
    "000_rtos_kernel/FUN_10011994.c",
    "224_ae_settings_manager/FUN_104bd048.c",
    "254_factory_screen/FUN_104e9da0.c",
    "278_sr_calibration_ui/FUN_1051f9be.c",
}
CALL_RE = re.compile(r"\b([A-Za-z_][A-Za-z0-9_]*)\s*\(([^;{}]*__frv_reg_unset\([^;{}]*)\)")
UNSET_RE = re.compile(r"__frv_reg_unset\((\d+)\)")
ADDR_RE = re.compile(r"@ 0x([0-9a-fA-F]+)")
LDI32_R12_RE = re.compile(r"0x([0-9a-fA-F]+),r12$")


def strip_comments(src: str) -> str:
    # Preserve newlines so line numbers stay accurate
    def repl(m):
        return "\n" * m.group(0).count("\n")

    s = re.sub(r"/\*.*?\*/", repl, src, flags=re.S)
    s = re.sub(r"//[^\n]*", "", s)
    return s


def build_disasm_checker(stock_bytes: bytes):
    cache = {}
    tmp_bin = f"/dev/shm/check_reg_unset_{os.getpid()}.bin"

    def disasm(addr: int):
        off = addr - 0x10000000
        with open(tmp_bin, "wb") as fp:
            fp.write(stock_bytes[off : off + 0x70])
        out = subprocess.check_output(
            [OBJDUMP, "-D", "-b", "binary", "-m", "fr30", "-EB", f"--adjust-vma=0x{addr:x}", tmp_bin],
            text=True,
        )
        return out.splitlines()[6:36]

    def reads_reg(addr: int, reg_num: int, depth: int = 0):
        key = (addr, reg_num)
        if key in cache:
            return cache[key]
        if addr == SPRINTF_VA:
            cache[key] = ("VARARGS_SPRINTF", "")
            return cache[key]
        if depth > 4 or not (0x10000000 <= addr < 0x10840000):
            return ("UNKNOWN", "")
        cache[key] = ("CYCLE", "")
        out = disasm(addr)
        r = f"r{reg_num}"
        r_pat = re.compile(rf"\b{r}\b")
        last_r12 = None
        i = 0
        while i < len(out):
            parts = out[i].split("\t")
            i += 1
            if len(parts) < 3:
                continue
            ins = parts[2].strip()
            toks = ins.split(None, 1)
            op = toks[0]
            args = toks[1].strip() if len(toks) > 1 else ""
            if op == "ldi:32":
                m12 = LDI32_R12_RE.match(args)
                if m12:
                    last_r12 = int(m12.group(1), 16)
            if r_pat.search(args):
                if op in ("st", "sth", "stb"):
                    cache[key] = ("READ", f"0x{addr:x}: {ins}")
                    return cache[key]
                if op in ("ldi:8", "ldi:20", "ldi:32") and args.endswith(f",{r}"):
                    cache[key] = ("CLOBBER", ins)
                    return cache[key]
                if op in ("ld", "lduh", "ldub", "mov"):
                    a = args.split(",")
                    if r_pat.search(",".join(a[:-1])):
                        cache[key] = ("READ", f"0x{addr:x}: {ins}")
                        return cache[key]
                    if a[-1] == r:
                        cache[key] = ("CLOBBER", ins)
                        return cache[key]
                else:
                    cache[key] = ("READ", f"0x{addr:x}: {ins}")
                    return cache[key]
            if op in ("call", "call:d", "jmp", "jmp:d"):
                if op.endswith(":d") and i < len(out):
                    dparts = out[i].split("\t")
                    if len(dparts) >= 3:
                        dins = dparts[2].strip()
                        dtoks = dins.split(None, 1)
                        dop = dtoks[0]
                        dargs = dtoks[1].strip() if len(dtoks) > 1 else ""
                        if r_pat.search(dargs):
                            if dop in ("ldi:8", "ldi:20", "ldi:32") and dargs.endswith(f",{r}"):
                                cache[key] = ("CLOBBER", dins)
                                return cache[key]
                            if dop in ("ld", "lduh", "ldub", "mov"):
                                da = dargs.split(",")
                                if da[-1] == r and not r_pat.search(",".join(da[:-1])):
                                    cache[key] = ("CLOBBER", dins)
                                    return cache[key]
                            cache[key] = ("READ", f"0x{addr:x}: {dins}")
                            return cache[key]
                tgt = None
                if args == "@r12" and last_r12:
                    tgt = last_r12
                elif args.startswith("0x"):
                    tgt = int(args[2:], 16)
                if tgt:
                    st, why = reads_reg(tgt, reg_num, depth + 1)
                    if st == "READ":
                        cache[key] = ("READ", f"via 0x{tgt:x} -> {why}")
                        return cache[key]
                cache[key] = ("CLOBBER_BY_CALL", ins)
                return cache[key]
            if op == "ret":
                cache[key] = ("UNUSED_RET", "")
                return cache[key]
        cache[key] = ("NOT_SEEN", "")
        return cache[key]

    def cleanup():
        if os.path.exists(tmp_bin):
            os.remove(tmp_bin)

    return reads_reg, cleanup


def main():
    repo = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else pathlib.Path(__file__).resolve().parent.parent
    src_root = repo / "cpu" / "src"
    stock_bytes = open(STOCK_BIN, "rb").read()

    fn_addr = {}
    c_files = sorted(src_root.rglob("*.c"))
    for f in c_files:
        with f.open(errors="replace") as fp:
            first = fp.readline()
        m = ADDR_RE.search(first)
        if m:
            fn_addr[f.stem] = int(m.group(1), 16)

    reads_reg, cleanup = build_disasm_checker(stock_bytes)
    hits = []
    try:
        for f in c_files:
            if f.name == "__frv_stub.c":
                continue
            rel = str(f.relative_to(src_root))
            if rel in INTERIOR_TAIL_ALLOWLIST:
                continue
            raw = f.read_text(errors="replace")
            if "__frv_reg_unset" not in raw:
                continue
            code = strip_comments(raw)
            for m in CALL_RE.finditer(code):
                callee = m.group(1)
                if callee in ("if", "while", "for", "switch", "return"):
                    continue
                caddr = fn_addr.get(callee)
                if not caddr:
                    continue
                for rm in UNSET_RE.finditer(m.group(2)):
                    reg = int(rm.group(1))
                    st, why = reads_reg(caddr, reg)
                    if st == "READ":
                        line = code.count("\n", 0, m.start()) + 1
                        hits.append((rel, line, callee, reg, why))
    finally:
        cleanup()

    nfiles = len({h[0] for h in hits})
    print(f"check_reg_unset: {len(hits)} live __frv_reg_unset call(s) in {nfiles} file(s) across {len(c_files)} files")
    for rel, line, callee, reg, why in hits:
        print(f"  {rel}:{line}: {callee} r{reg} ({why})")
    sys.exit(1 if hits else 0)


if __name__ == "__main__":
    main()
