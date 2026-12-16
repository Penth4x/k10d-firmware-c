#!/usr/bin/env python3
"""check_epilogue_stack.py -- hard gate guard: zero stack-frame accesses after epilogue deallocation.

Disassembles firmware_gnu.elf with fr30-elf-objdump and checks every function epilogue
(addsp <pos> / add rX,r15 / leave followed by ret / ret:d + delay slot) for any load or
store through a stack-derived register (or @r15 / @(r15,K) / @(r13,r15), or @r14 after
leave) executed AFTER stack deallocation.
Stack pops (ld @r15+, rN / ldm0 / ldm1) are legal; any other load/store from a freed frame
(such as ret:d delay-slot ld @r1, r4) is an epilogue-scheduling bug and fails the gate.
"""
import os, re, subprocess, sys

TOOLCHAIN = os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")
OBJDUMP = os.path.join(TOOLCHAIN, "bin", "fr30-elf-objdump")

def scan_elf(elf_path):
    r = subprocess.run([OBJDUMP, "-d", elf_path], capture_output=True, text=True, check=True)
    cur_fn = None
    insns = []
    bad = []

    def check_fn(fn, seq):
        sp_regs = set()
        for idx, (pc, txt) in enumerate(seq):
            op = txt.split()[0] if txt else ""
            # Track sp-derived regs
            m = re.match(r"(?:mov|addn|add) r15,(r\d+)$", txt)
            if m:
                sp_regs.add(m.group(1))
            elif op == "mov":
                mm = re.match(r"mov (r\d+),(r\d+)$", txt)
                if mm:
                    if mm.group(1) in sp_regs:
                        sp_regs.add(mm.group(2))
                    else:
                        sp_regs.discard(mm.group(2))
            elif op in ("ldi:8", "ldi:20", "ldi:32", "ld", "ldub", "lduh", "extsb", "extub", "extsh", "extuh"):
                if "," in txt:
                    dst = txt.rsplit(",", 1)[-1]
                    if dst != "r15":
                        sp_regs.discard(dst)
            if op in ("call", "call:d"):
                for c in ("r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "r12", "r13"):
                    sp_regs.discard(c)

            # Is this an epilogue stack deallocation?
            is_dealloc = (
                op == "leave"
                or bool(re.match(r"addsp #?(\d+)$", txt))
                or bool(re.match(r"add r\d+,r15$", txt))
            )
            if not is_dealloc:
                continue
            ep_end = None
            for j in range(idx + 1, min(len(seq), idx + 12)):
                jop = seq[j][1].split()[0]
                if jop in ("ret", "reti"):
                    ep_end = j
                    break
                if jop == "ret:d":
                    ep_end = min(len(seq) - 1, j + 1)
                    break
                if jop.startswith(("call", "bra", "jmp", "b")):
                    break
            if ep_end is None:
                continue
            for j in range(idx + 1, ep_end + 1):
                jpc, jt = seq[j]
                jop = jt.split()[0]
                if jop in ("ld", "ldub", "lduh", "st", "stb", "sth"):
                    if "@r15+" in jt or "@-r15" in jt:
                        continue
                    m_reg = re.search(r"@\((?:r\d+,)?(r\d+)\)|@(r\d+)", jt)
                    base = (m_reg.group(1) or m_reg.group(2)) if m_reg else None
                    if base in sp_regs or base == "r15" or (op == "leave" and base == "r14"):
                        ctx = " ; ".join(x[1] for x in seq[max(0, idx - 2):ep_end + 1])
                        bad.append((fn, jpc, jt, ctx))

    fn_re = re.compile(r"^[0-9a-f]+ <([^>]+)>:$")
    n_fns = 0
    for line in r.stdout.splitlines():
        mf = fn_re.match(line)
        if mf:
            if mf.group(1).startswith("."):
                continue
            if cur_fn is not None:
                check_fn(cur_fn, insns)
            cur_fn = mf.group(1)
            insns = []
            n_fns += 1
            continue
        if cur_fn is None or "\t" not in line:
            continue
        parts = line.split("\t")
        if len(parts) < 3:
            continue
        pc = parts[0].strip().rstrip(":")
        asm = re.sub(r"\s+<[^>]+>$", "", parts[2].strip())
        if not asm:
            continue
        toks = asm.split(None, 1)
        norm = (toks[0].lower() + " " + re.sub(r"\s+", "", toks[1])) if len(toks) == 2 else toks[0].lower()
        insns.append((pc, norm))
    if cur_fn is not None:
        check_fn(cur_fn, insns)
    return n_fns, bad

def main():
    if len(sys.argv) < 2:
        print("Usage: check_epilogue_stack.py <firmware_gnu.elf>", file=sys.stderr)
        return 2
    n_fns, bad = scan_elf(sys.argv[1])
    print(f"check_epilogue_stack: {len(bad)} post-dealloc stack access(es) across {n_fns} functions in {sys.argv[1]}")
    for fn, pc, insn, ctx in bad[:40]:
        print(f"  FAIL {fn} @ 0x{pc}: {insn}  [{ctx}]")
    return 1 if bad else 0

if __name__ == "__main__":
    sys.exit(main())
