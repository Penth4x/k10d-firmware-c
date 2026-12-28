#!/usr/bin/env python3
"""Compile any standalone FR30 C image-processing kernel into a self-relocating KR30 .BIN
(or raw 0-reloc PIC .BIN when --raw) for hot-loading into K10D SDRAM over USB
(cam.ram_kernel_load / cam.ram_kernel_load_hex) with ZERO NOR reflashes!

Supports arbitrarily large kernels (up to 64 KB), multiple helper functions, and .rodata LUTs
via automatic R_FR30_48 (imm32 @ off+2) and R_FR30_32 (imm32 @ off) base relocation.

Usage:
    python3 custom/build_ram_kernel.py custom/kernels/sdram_probe.c -o /tmp/sdram_probe.bin
"""
import argparse, os, re, struct, subprocess, sys, tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
TOOLCHAIN = Path(os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")) / "bin"
CC = str(TOOLCHAIN / "fr30-elf-gcc")
OBJCOPY = str(TOOLCHAIN / "fr30-elf-objcopy")
READELF = str(TOOLCHAIN / "fr30-elf-readelf")

LDS = """SECTIONS {
    . = 0x00000000;
    .text : {
        *(.text.entry)
        *(.text .text.*)
        *(.rodata .rodata.*)
    }
    /DISCARD/ : {
        *(.comment) *(.note*) *(.eh_frame*) *(.debug*)
    }
}
"""

REL_RE = re.compile(r"^\s*([0-9a-fA-F]+)\s+[0-9a-fA-F]+\s+(R_FR30_\S+)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src", help="Path to standalone FR30 kernel .c file")
    ap.add_argument("-o", "--out", required=True, help="Output .bin path")
    ap.add_argument("--opt", default="-O2", help="Optimization flag (default -O2)")
    ap.add_argument("--raw", action="store_true", help="Emit raw PIC binary (only if 0 relocs)")
    args = ap.parse_args()

    src = Path(args.src).resolve()
    out = Path(args.out).resolve()
    out.parent.mkdir(parents=True, exist_ok=True)

    with tempfile.TemporaryDirectory(prefix="fr30_kern_") as td:
        tdp = Path(td)
        lds = tdp / "kern.ld"
        obj = tdp / "kern.o"
        elf = tdp / "kern.elf"
        raw_bin = tdp / "kern.raw"
        lds.write_text(LDS)

        cflags = [
            CC, args.opt, "-ffreestanding", "-nostdlib", "-fno-builtin",
            "-fno-exceptions", "-Wall", "-Wextra",
            f"-I{REPO / 'custom'}",
            "-c", "-o", str(obj), str(src),
        ]
        subprocess.run(cflags, check=True)

        # Reject writable .data/.bss (hotfix kernels keep state on stack or api->stage_buf/out_regs!)
        secs = subprocess.run([READELF, "-S", str(obj)], capture_output=True, text=True, check=True).stdout
        for ln in secs.splitlines():
            for bad in (" .data ", " .bss "):
                if bad in ln and " 000000 " not in ln:
                    print(f"ERROR: Kernel has non-empty {bad.strip()} section:\n  {ln}", file=sys.stderr)
                    sys.exit(1)

        # Link at base 0x00000000 with --emit-relocs so ld resolves all local symbols & addends
        subprocess.run(
            [CC, "-nostdlib", "-Wl,--emit-relocs", "-T", str(lds), "-o", str(elf), str(obj)],
            check=True,
        )
        subprocess.run([OBJCOPY, "-O", "binary", str(elf), str(raw_bin)], check=True)

        # Extract final linked relocations to patch at load time
        rel_txt = subprocess.run([READELF, "-r", str(elf)], capture_output=True, text=True, check=True).stdout
        relocs = []
        for ln in rel_txt.splitlines():
            m = REL_RE.match(ln)
            if not m:
                continue
            off = int(m.group(1), 16)
            rtype = m.group(2)
            if "PCREL" in rtype or rtype == "R_FR30_NONE":
                continue
            elif rtype == "R_FR30_48":
                relocs.append(off + 2)  # ldi:32 #imm32, rN -> 2B opcode + 4B BE imm32
            elif rtype == "R_FR30_32":
                relocs.append(off)      # raw 4B BE pointer (e.g. switch table / .rodata ptr)
            else:
                print(f"ERROR: Unsupported FR30 relocation type {rtype} at 0x{off:x}", file=sys.stderr)
                sys.exit(1)

        code = raw_bin.read_bytes()
        if len(code) & 1:
            code += b"\x00"

    if args.raw and not relocs:
        blob = code
        kind = "raw PIC"
    else:
        hdr = struct.pack(">4sIII", b"KR30", len(code), len(relocs), 0)
        rtbl = b"".join(struct.pack(">I", o) for o in relocs)
        blob = hdr + code + rtbl
        kind = f"KR30 ({len(relocs)} relocs)"

    if len(blob) > 65536:
        print(f"ERROR: Output size {len(blob)} B exceeds 65536 B SDRAM kernel slot", file=sys.stderr)
        sys.exit(1)
    out.write_bytes(blob)
    print(f"OK: {src.name} -> {out} ({len(blob)} B total, {len(code)} B code, {kind})")


if __name__ == "__main__":
    main()
