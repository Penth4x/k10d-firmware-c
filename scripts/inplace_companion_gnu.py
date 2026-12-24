#!/usr/bin/env python3
"""inplace_companion_gnu.py -- build, link, and overlay the GNU companion CPU IN PLACE
inside its own 256 KB internal flash (0x000C0000..0x000FFFFF, file 0x800000..0x83FFFF),
with ZERO XROM and ZERO overflow.

Layout inside 0x0C0000..0x0FFFFF (documented in docs/flash_layout.md §3):
  0x0C0000..0x0C007F : partition header + marker #1 (0x0C0070) + sum word (0x0C007C)
  0x0C0080..0x0F77FF : CODE0a (227,200 B) -- main stock-ordered companion code
  0x0F7800..0x0F7FF7 : GCC 997_ram_flasher slot (2,040 B; default FLASHER_LOAD=0x0F7800,
                       FLASHER_RUN=0x03EB80, FLASHER_MAX=0x0788 -> ends at 0x03F308)
  0x0F7FF8..0x0F7FFF : integrity marker #2 (8 B: 01a501a5 a55a5aa5)  [PRESERVED]
  0x0F8000..0x0F8273 : CODE0b (628 B)
  0x0F8274..0x0F8979 : stock RAM flasher code (0x706 = 1,798 B; preserved only with
                       --stock-flasher, erased to 0xFF when using GCC 997_ram_flasher)
  0x0F897A..0x0F89D3 : flasher sector/data table (83 B @ 0x0F897C..0x0F89CE, copied to
                       0x03F308 by copy_83_bytes_from_rodata)        [PRESERVED]
  0x0F89D4..0x0F8FFF : CODE1 (1,580 B)
  0x0F9000..0x0FC95B : stock read-only data tables (14,684 B)        [PRESERVED]
  0x0FC95C..0x0FF9FF : CODE2 (12,452 B) -- spill code + .rodata
  0x0FFA00..0x0FFBFF : trailing data + integrity marker #3 (0x0FFBF0)[PRESERVED]
  0x0FFC00..0x0FFFFF : INTVECT (1,024 B, reset vector at 0x0FFFFC)

Usage:
  python3 scripts/inplace_companion_gnu.py [--base-bin STOCK_OR_MAIN.BIN]
      [--out-dir /dev/shm/comp_inplace] [--out-bin OUT.BIN]
      [--toolchain /home/memorai/fr30-toolchain] [--stock-flasher]
"""
import argparse
import concurrent.futures
import os
import re
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PART = 0x800000
FLASH_LO = 0x0C0000
FLASH_HI = 0x100000
FLASHER_GCC_LOAD = 0x0F7800
FLASHER_GCC_RUN  = 0x03EB80
FLASHER_GCC_MAX  = 0x0788  # 0x03EB80 + 0x0788 = 0x03F308 (flasher data block)
FLASHER_STOCK_VA = 0x0F8274
FLASHER_STOCK_SZ = 0x0706  # 0x0F8274..0x0F8979 (1,798 B); 0x0F897C..0x0F89CE is 83 B data table
VECTORS_VA       = 0x000FFC00

CRT0_S = """# companion CPU reset entry (GAS translation of companion/gen/crt0.asm)
\t.section .text
\t.globl _companion_reset
\t.globl _companion_read_ps
\t.globl _companion_write_ps
\t.extern _companion_main

_companion_reset:
\tldi:32\t#0x0003FFFC, r15
\tldi:8\t#0, r0
\tldi:20\t#0x4000, r1
\tldi:32\t#0x0003C000, r13
\tcmp\t#0, r1
\tbeq\tL_zeroed
L_zero:
\tadd2\t#-4, r1
\tbne:d\tL_zero
\tst\tr0, @(r13, r1)
L_zeroed:
\tldi:8\t#0, r4
\tldi:32\t#_companion_main, r12
\tcall:d\t@r12
\tldi:8\t#0, r5
\tldi:32\t#0xFFFFFFFE, r12
\tcall\t@r12
L_spin:
\tbra\tL_spin

_companion_read_ps:
\tret:d
\tmov\tps, r4
_companion_write_ps:
\tret:d
\tmov\tr4, ps
"""


def gen_syms_ld(syms_asm_path, out_ld_path):
    lines = ["/* Generated from companion/gen/syms.asm */\n"]
    seen = set()
    with open(syms_asm_path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.match(r"^(\S+)\s+\.EQU\s+(0x[0-9a-fA-F]+)", line.strip())
            if m and m.group(1) not in seen:
                seen.add(m.group(1))
                lines.append(f"PROVIDE({m.group(1)} = {m.group(2)});\n")
    with open(out_ld_path, "w") as f:
        f.writelines(lines)


def find_vectors_c(comp_src):
    import k10d_headers
    matches = []
    for root, _, files in os.walk(comp_src):
        for fn in sorted(files):
            if not fn.endswith(".c"):
                continue
            p = os.path.join(root, fn)
            ents = k10d_headers.entries(p)
            if len(ents) == 1 and ents[0][1] == VECTORS_VA:
                matches.append(p)
    if len(matches) != 1:
        raise RuntimeError(
            f"Expected exactly 1 @k10d 0x{VECTORS_VA:08x} vectors file under {comp_src}, "
            f"found {len(matches)}: {matches}"
        )
    return matches[0]


def gen_vectors_s(vectors_c_path, out_s_path):
    slots = ["0xffffffff"] * 256
    externs = set()
    with open(vectors_c_path, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.match(r"^#pragma\s+intvect\s+(\S+)\s+(\d+)", line.strip())
            if not m:
                continue
            target, vec_no = m.group(1), int(m.group(2))
            slot = 255 - vec_no
            if target.startswith("0x") or target.startswith("0X") or target.isdigit():
                slots[slot] = target
            else:
                sym = "_" + target
                slots[slot] = sym
                externs.add(sym)
    with open(out_s_path, "w") as f:
        for sym in sorted(externs):
            f.write(f"\t.extern {sym}\n")
        f.write('\t.section .intvect, "a"\n\t.org 0\n')
        for val in slots:
            f.write(f"\t.word {val}\n")


def text_size(objdump, obj_path):
    h = subprocess.check_output([objdump, "-h", obj_path], text=True)
    tot = 0
    for m in re.finditer(r"^\s*\d+\s+\.text\S*\s+([0-9a-f]+)", h, re.M):
        sz = int(m.group(1), 16)
        tot += (sz + 3) & ~3
    return tot


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base-bin", default="/home/memorai/k10d-re/FWDC162B.BIN",
                    help="Base FWDC162B.BIN image (stock or GNU main) to overlay companion onto")
    ap.add_argument("--stock-bin", default="/home/memorai/k10d-re/FWDC162B.BIN",
                    help="Stock FWDC162B.BIN used as reference for preserved companion islands")
    ap.add_argument("--out-dir", default="/dev/shm/comp_inplace_gnu",
                    help="Working/output directory for objects, ELFs, and linker scripts")
    ap.add_argument("--out-bin", default=None,
                    help="Output firmware .BIN path (default: <out-dir>/candidate_inplace_FWDC162B.BIN)")
    ap.add_argument("--toolchain", default=os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain"),
                    help="FR30 toolchain prefix")
    ap.add_argument("--stock-flasher", action="store_true",
                    help="Keep stock companion RAM flasher at 0x0F8274 instead of compiling 997_ram_flasher")
    ap.add_argument("--jobs", type=int, default=64)
    args = ap.parse_args()

    out_dir = os.path.abspath(args.out_dir)
    obj_dir = os.path.join(out_dir, "obj")
    fl_dir = os.path.join(out_dir, "flasher_obj")
    inc_dir = os.path.join(out_dir, "inc")
    os.makedirs(obj_dir, exist_ok=True)
    os.makedirs(fl_dir, exist_ok=True)
    os.makedirs(inc_dir, exist_ok=True)
    out_bin = args.out_bin or os.path.join(out_dir, "candidate_inplace_FWDC162B.BIN")

    tbin = os.path.join(args.toolchain, "bin")
    CC = os.path.join(tbin, "fr30-elf-gcc")
    AS = os.path.join(tbin, "fr30-elf-as")
    LD = os.path.join(tbin, "fr30-elf-ld")
    OD = os.path.join(tbin, "fr30-elf-objdump")
    OC = os.path.join(tbin, "fr30-elf-objcopy")

    syms_ld = os.path.join(out_dir, "syms.ld")
    crt0_s = os.path.join(out_dir, "crt0.s")
    vec_s = os.path.join(out_dir, "vectors.s")
    gen_syms_ld(os.path.join(ROOT, "companion/gen/syms.asm"), syms_ld)
    gen_vectors_s(find_vectors_c(os.path.join(ROOT, "companion/src")), vec_s)
    with open(crt0_s, "w") as f:
        f.write(CRT0_S)

    intrinsics_h = os.path.join(ROOT, "gnu-compat/include-gnu/gnu_compat_intrinsics.h")
    cflags = [
        "-Os", "-msmall-model", "-Wa,-mrelax", "-std=gnu89", "-ffreestanding",
        "-funsigned-char", "-fleading-underscore", "-fno-strict-aliasing",
        "-fno-delete-null-pointer-checks", "-fwrapv", "-fno-ivopts",
        "-fno-aggressive-loop-optimizations",
        "--param=min-pagesize=0",
        "-D__interrupt=__attribute__((interrupt))",
        "-Werror=implicit-function-declaration",
        "-Werror=incompatible-pointer-types",
        "-Werror=int-conversion",
        "-Werror=int-to-pointer-cast",
        "-Werror=pointer-to-int-cast",
        "-Werror=switch-outside-range",
        "-Werror=overflow",
        "-Werror=shift-count-overflow",
        "-Werror=compare-distinct-pointer-types",
        "-Wcast-function-type",
        "-Werror=cast-function-type",
        "-Wunused-variable",
        "-Werror=unused-variable",
        "-Wtype-limits",
        "-Werror=type-limits",
        "-Wsign-compare",
        "-Werror=sign-compare",
        "-Werror=stringop-overflow",
        "-Warray-bounds",
        "-Werror=array-bounds",
        "-Wcast-align",
        "-Werror=cast-align",
        "-Wcast-qual",
        "-Werror=cast-qual",
        "-Wdiscarded-qualifiers",
        "-Werror=discarded-qualifiers",
        "-Wignored-qualifiers",
        "-Werror=ignored-qualifiers",
        "-Wreturn-type",
        "-Werror=return-type",
        "-Wuninitialized",
        "-Werror=uninitialized",
        "-Wmaybe-uninitialized",
        "-Werror=maybe-uninitialized",
        "-Wduplicated-cond",
        "-Werror=duplicated-cond",
        "-Wduplicated-branches",
        "-Werror=duplicated-branches",
        "-Wlogical-op",
        "-Werror=logical-op",
        "-Wmisleading-indentation",
        "-Werror=misleading-indentation",
        "-Wnonnull",
        "-Werror=nonnull",
        "-Waddress",
        "-Werror=address",
        "-Wtautological-compare",
        "-Werror=tautological-compare",
        "-Wbool-compare",
        "-Werror=bool-compare",
        "-Wsequence-point",
        "-Werror=sequence-point",
        "-Wunused-value",
        "-Werror=unused-value",
        "-Wunused-but-set-variable",
        "-Werror=unused-but-set-variable",
        "-Wimplicit-int",
        "-Werror=implicit-int",
        "-Wdiv-by-zero",
        "-Werror=div-by-zero",
        "-Wshift-negative-value",
        "-Werror=shift-negative-value",
        "-Wshift-overflow=2",
        "-Werror=shift-overflow",
        "-Wsizeof-pointer-memaccess",
        "-Werror=sizeof-pointer-memaccess",
        "-Wsizeof-array-argument",
        "-Werror=sizeof-array-argument",
        "-Wsizeof-pointer-div",
        "-Werror=sizeof-pointer-div",
        "-Wmemset-transposed-args",
        "-Werror=memset-transposed-args",
        "-Wmemset-elt-size",
        "-Werror=memset-elt-size",
        "-Wrestrict",
        "-Werror=restrict",
        "-Wdangling-pointer",
        "-Werror=dangling-pointer",
        "-Wnull-dereference",
        "-Werror=null-dereference",
        "-Wclobbered",
        "-Werror=clobbered",
        "-Wenum-compare",
        "-Werror=enum-compare",
        "-Wenum-conversion",
        "-Werror=enum-conversion",
        "-Woverride-init",
        "-Werror=override-init",
        "-Wswitch-unreachable",
        "-Werror=switch-unreachable",
        "-Wuse-after-free",
        "-Werror=use-after-free",
        "-Winfinite-recursion",
        "-Werror=infinite-recursion",
        "-Wempty-body",
        "-Werror=empty-body",
        "-Wstring-compare",
        "-Werror=string-compare",
        "-Wxor-used-as-pow",
        "-Werror=xor-used-as-pow",
        "-Wint-in-bool-context",
        "-Werror=int-in-bool-context",
        "-Wmultistatement-macros",
        "-Werror=multistatement-macros",
        "-Wpacked-not-aligned",
        "-Werror=packed-not-aligned",
        "-Winit-self",
        "-Werror=init-self",
        "-include", intrinsics_h,
        "-I", inc_dir,
        "-I", os.path.join(ROOT, "companion/include"),
        "-I", os.path.join(ROOT, "gnu-compat/include"),
        "-I", os.path.join(ROOT, "cpu/include"),
    ]
    env = dict(os.environ, TMPDIR="/dev/shm")

    # Gather non-flasher C sources sorted by @k10d stock address (preserves locality for call12!).
    import k10d_headers
    c_files = []
    fl_files = []
    comp_src = os.path.join(ROOT, "companion/src")
    for root, _, files in os.walk(comp_src):
        rel_parts = os.path.relpath(root, comp_src).split(os.sep)
        is_flasher_dir = "997_ram_flasher" in rel_parts or "ram_flasher" in rel_parts
        for fn in files:
            if not fn.endswith(".c"):
                continue
            p = os.path.join(root, fn)
            ents = k10d_headers.entries(p)
            va = min(v for _, v in ents) if ents else 0xFFFFFF
            if is_flasher_dir:
                fl_files.append((va, p))
            else:
                c_files.append((va, p))
    c_files.sort()
    fl_files.sort()

    def compile_one(job):
        src, dst = job
        r = subprocess.run([CC] + cflags + ["-c", src, "-o", dst],
                           capture_output=True, text=True, env=env)
        if r.returncode != 0:
            raise RuntimeError(f"COMPILE FAIL {src}:\n{r.stderr[:400]}")
        return dst

    # Build & link companion RAM flasher first so we know whether it fits in
    # stock's exact 0x0F8274/0x03EC00 (0x706 B) slot or needs 0x0F7800/0x03EB80.
    fl_bytes = None
    uses_stock_slot = True
    if args.stock_flasher:
        fl_run, fl_max, fl_load = 0x0003EC00, FLASHER_STOCK_SZ, FLASHER_STOCK_VA
    else:
        fl_entry_sym = None
        fl_entry_obj = None
        fl_jobs = []
        for _, p in fl_files:
            o = os.path.join(fl_dir, os.path.basename(p)[:-2] + ".o")
            fl_jobs.append((p, o))
            for fn_info in k10d_headers.iter_c_functions(p, strict=True):
                if fn_info.orig_va == FLASHER_STOCK_VA:
                    assert fl_entry_sym is None, f"Duplicate 0x{FLASHER_STOCK_VA:08x} flasher entry"
                    fl_entry_sym = fn_info.c_name
                    fl_entry_obj = o
        assert fl_entry_sym is not None and fl_entry_obj is not None, (
            f"Flasher entry @k10d VA 0x{FLASHER_STOCK_VA:08x} not found in companion/src/ram_flasher"
        )
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
            fl_objs = list(ex.map(compile_one, fl_jobs))
        other_objs = [o for o in fl_objs if o != fl_entry_obj]
        fl_ordered = [fl_entry_obj] + other_objs

        def link_flasher(run_va, max_sz):
            fl_ld = os.path.join(out_dir, "companion_flasher.ld")
            with open(fl_ld, "w") as f:
                f.write(f'INCLUDE "{syms_ld}"\n')
                f.write(
                    f"MEMORY {{ RAM (rwx) : ORIGIN = 0x{run_va:08X}, LENGTH = 0x{max_sz:X} }}\n"
                    f"ENTRY(_{fl_entry_sym})\n"
                    "SECTIONS {\n"
                    "  .text : {\n"
                    "    KEEP(*(.text.entry))\n"
                    f'    "{fl_entry_obj}"(.text .text.*)\n'
                    "    *(.text .text.*)\n"
                    "    *(.rodata .rodata.*)\n"
                    "  } > RAM\n"
                    "}\n"
                )
            fl_elf = os.path.join(out_dir, "companion_flasher.elf")
            r = subprocess.run([LD, "--relax", "-T", fl_ld] + fl_ordered + ["-o", fl_elf],
                               capture_output=True, text=True)
            if r.returncode != 0:
                return None, r.stderr
            # Verify entry symbol is linked at exact run_va (offset 0 of FLASHER_RUN).
            syms_out = subprocess.check_output([OD, "-t", fl_elf], text=True)
            m_ent = re.search(rf"^([0-9a-f]{{8}})\s+.*\b_{re.escape(fl_entry_sym)}$", syms_out, re.M)
            assert m_ent and int(m_ent.group(1), 16) == run_va, (
                f"Flasher entry _{fl_entry_sym} at {m_ent.group(1) if m_ent else 'MISSING'}, expected 0x{run_va:08x}!"
            )
            fl_bin = os.path.join(out_dir, "companion_flasher.bin")
            subprocess.run([OC, "-O", "binary", "-j", ".text", fl_elf, fl_bin], check=True)
            return open(fl_bin, "rb").read(), ""

        # Try stock's exact 0x03EC00 / 0x0F8274 (0x706 = 1,798 B) slot first.
        fl_bytes, err = link_flasher(0x0003EC00, FLASHER_STOCK_SZ)
        if fl_bytes is not None and len(fl_bytes) <= FLASHER_STOCK_SZ:
            fl_run, fl_max, fl_load = 0x0003EC00, FLASHER_STOCK_SZ, FLASHER_STOCK_VA
            uses_stock_slot = True
        else:
            fl_run, fl_max, fl_load = FLASHER_GCC_RUN, FLASHER_GCC_MAX, FLASHER_GCC_LOAD
            fl_bytes, err = link_flasher(fl_run, fl_max)
            if fl_bytes is None:
                sys.exit(f"COMPANION FLASHER LINK FAILED:\n{err}")
            uses_stock_slot = False
        assert len(fl_bytes) <= fl_max, (
            f"companion flasher {len(fl_bytes)} B exceeds 0x{fl_max:X} B limit!"
        )
        assert fl_run + len(fl_bytes) <= 0x0003F308, "companion flasher overlaps 0x03F308 data block!"
        if not uses_stock_slot:
            assert fl_load + fl_max <= 0x000F7FF8, "companion flasher overlaps 0x0F7FF8 marker!"

    # Override companion/include/ram_flasher.h for in-place flash load (no XROM).
    with open(os.path.join(inc_dir, "ram_flasher.h"), "w") as f:
        f.write(
            "#ifndef RAM_FLASHER_H\n#define RAM_FLASHER_H\n"
            f"#define FLASHER_RUN   0x{fl_run:08X}\n"
            f"#define FLASHER_MAX   0x{fl_max:08X}\n"
            f"#define FLASHER_LOAD  0x{fl_load:08X}\n"
            "#endif\n"
        )

    main_jobs = [
        (p, os.path.join(obj_dir, f"{i:04d}_{os.path.basename(p)[:-2]}.o"))
        for i, (_, p) in enumerate(c_files)
    ]
    shim_o = os.path.join(out_dir, "libgcc_shim.o")
    main_jobs.append((os.path.join(ROOT, "gnu-compat/libgcc_shim.c"), shim_o))

    with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as ex:
        compiled = list(ex.map(compile_one, main_jobs))
    c_objs = compiled[:-1]

    crt0_o = os.path.join(out_dir, "crt0.o")
    vec_o = os.path.join(out_dir, "vectors.o")
    subprocess.run([AS, "-mrelax", crt0_s, "-o", crt0_o], check=True)
    subprocess.run([AS, vec_s, "-o", vec_o], check=True)

    # Split stock-ordered objects between CODE0a (229,240 B when flasher fits in stock
    # 0x0F8274 slot or --stock-flasher, else 227,200 B leaving 0x0F7800..0x0F7FF7) and CODE2.
    code0a_len = 0x037F78 if uses_stock_slot else 0x037780
    code0a_limit = code0a_len - 400
    mid_objs = c_objs + [shim_o]
    c0_objs = [crt0_o]
    c2_objs = []
    acc = text_size(OD, crt0_o)
    for o in mid_objs:
        sz = text_size(OD, o)
        if acc + sz <= code0a_limit and not c2_objs:
            c0_objs.append(o)
            acc += sz
        else:
            c2_objs.append(o)

    lk_path = os.path.join(out_dir, "companion_inplace.ld")
    with open(lk_path, "w") as f:
        f.write(f'INCLUDE "{syms_ld}"\n')
        f.write(
            "MEMORY {\n"
            f"  CODE0a (rx) : ORIGIN = 0x000C0080, LENGTH = 0x{code0a_len:06X}\n"
            "  CODE0b (rx) : ORIGIN = 0x000F8000, LENGTH = 0x000274\n"
            "  CODE1  (rx) : ORIGIN = 0x000F89D4, LENGTH = 0x00062C\n"
            "  CODE2  (rx) : ORIGIN = 0x000FC95C, LENGTH = 0x0030A4\n"
            "  VECT   (rx) : ORIGIN = 0x000FFC00, LENGTH = 0x000400\n"
            "}\n"
            "SECTIONS {\n"
            "  .text_code0a : {\n"
        )
        for o in c0_objs:
            f.write(f'    "{o}"(.text .text.*)\n')
        f.write("  } > CODE0a\n  .text_code2 : {\n")
        for o in c2_objs:
            f.write(f'    "{o}"(.text .text.*)\n')
        f.write(
            "  } > CODE2\n"
            "  .rodata : { *(.rodata .rodata.*) } > CODE2\n"
            "  .intvect : { KEEP(*(.intvect)) } > VECT\n"
            "}\n"
        )

    elf_path = os.path.join(out_dir, "companion_inplace.elf")
    all_objs = [crt0_o] + mid_objs + [vec_o]
    objs_lst = os.path.join(out_dir, "objs.lst")
    with open(objs_lst, "w") as f:
        f.write("\n".join(all_objs) + "\n")

    r = subprocess.run([LD, "--relax", "-T", lk_path, "@" + objs_lst, "-o", elf_path],
                       capture_output=True, text=True)
    if r.returncode != 0:
        sys.exit(f"COMPANION LINK FAILED:\n{r.stderr}")

    hdr = subprocess.check_output([OD, "-h", elf_path], text=True)
    print(f"=== Companion in-place link ({len(c_objs)} C files, --relax) ===")
    total_used = 0
    for line in hdr.splitlines():
        m = re.match(r"^\s*\d+\s+(\.\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)", line)
        if m and m.group(1) in (".text_code0a", ".text_code2", ".rodata", ".intvect"):
            name, sz, vma = m.group(1), int(m.group(2), 16), int(m.group(3), 16)
            print(f"  {name:14s}: 0x{vma:06x}..0x{vma+sz-1:06x}  ({sz:6d} B)")
            assert FLASH_LO <= vma and vma + sz <= FLASH_HI, f"OUT OF FLASH: {name}"
            if name != ".intvect":
                total_used += sz
    print(f"  Total code+rodata: {total_used} / 243,900 B (free headroom: {243900 - total_used} B)")

    if fl_bytes is not None:
        print(f"  997_ram_flasher: {len(fl_bytes)} / {fl_max} B "
              f"(0x{len(fl_bytes):x}, run @ 0x{fl_run:05x}..0x{fl_run+len(fl_bytes)-1:05x}, "
              f"load @ 0x{fl_load:05x}{' [stock slot]' if uses_stock_slot else ''})")

    # Overlay onto base image while preserving all fixed companion islands & 3 integrity markers.
    img = bytearray(open(args.base_bin, "rb").read())
    stock_orig = open(args.stock_bin, "rb").read()
    assert len(img) >= 0x840000

    # Start companion partition from stock so preserved islands/markers are exact.
    img[PART : PART + (FLASH_HI - FLASH_LO)] = stock_orig[PART : PART + (FLASH_HI - FLASH_LO)]

    free_spans = [
        (0x0C0080, 0x0F7FF8),
        (0x0F8000, 0x0F8274),
        (0x0F89D4, 0x0F9000),
        (0x0FC95C, 0x0FFA00),
    ]
    for lo, hi in free_spans:
        img[PART + lo - FLASH_LO : PART + hi - FLASH_LO] = b"\xff" * (hi - lo)

    for sec in (".text_code0a", ".text_code2", ".rodata", ".intvect"):
        m = re.search(r"^\s*\d+\s+" + re.escape(sec) + r"\s+([0-9a-f]+)\s+([0-9a-f]+)", hdr, re.M)
        if not m:
            continue
        sz, vma = int(m.group(1), 16), int(m.group(2), 16)
        if sz == 0:
            continue
        tmp = os.path.join(out_dir, f"{sec}.bin")
        subprocess.run([OC, "-O", "binary", "-j", sec, elf_path, tmp], check=True)
        data = open(tmp, "rb").read()
        assert len(data) == sz
        foff = PART + vma - FLASH_LO
        img[foff : foff + sz] = data

    if fl_bytes is not None:
        # Erase stock flasher code (0x0F8274..0x0F8979) while preserving 0x0F897A..0x0F89D3!
        stk_foff = PART + FLASHER_STOCK_VA - FLASH_LO
        img[stk_foff : stk_foff + FLASHER_STOCK_SZ] = b"\xff" * FLASHER_STOCK_SZ
        foff = PART + fl_load - FLASH_LO
        img[foff : foff + fl_max] = b"\xff" * fl_max
        img[foff : foff + len(fl_bytes)] = fl_bytes

    # Recompute companion 32-bit partition sum word at 0x80007C.
    img[0x80007C:0x800080] = b"\x00\x00\x00\x00"
    s = sum(struct.unpack_from(">I", img, o)[0] for o in range(0x800000, 0x840000, 4)) & 0xFFFFFFFF
    corr = (-s) & 0xFFFFFFFF
    struct.pack_into(">I", img, 0x80007C, corr)
    v_comp = sum(struct.unpack_from(">I", img, o)[0] for o in range(0x800000, 0x840000, 4)) & 0xFFFFFFFF
    v_main = sum(struct.unpack_from(">I", img, o)[0] for o in range(0, 0x800000, 4)) & 0xFFFFFFFF
    assert v_comp == 0, f"companion checksum bad: 0x{v_comp:08x}"
    assert v_main == 0, f"main checksum bad: 0x{v_main:08x}"

    preserved = [
        ("header+marker1", 0x800000, 0x80007C),
        ("marker2@0xF7FF8", 0x837FF8, 0x838000),
        ("flasher_data@0xF897A", 0x83897A, 0x8389D4),
        ("stock_data", 0x839000, 0x83C95C),
        ("tail+marker3", 0x83FA00, 0x83FC00),
    ]
    if args.stock_flasher:
        preserved.append(("stock_flasher", 0x838274, 0x83897A))
    for name, lo, hi in preserved:
        assert img[lo:hi] == stock_orig[lo:hi], f"MISMATCH in preserved region {name}"

    with open(out_bin, "wb") as f:
        f.write(img)
    print(f"  Preserved islands & all 3 integrity markers (0xC0070, 0xF7FF8, 0xFFBF0): BYTE-IDENTICAL")
    print(f"  Checksums: main=0x{v_main:08x} comp=0x{v_comp:08x} (corr=0x{corr:08x})")
    print(f"  Reset vectors: main=0x{struct.unpack_from('>I', img, 0xFFFFC)[0]:08x} "
          f"comp=0x{struct.unpack_from('>I', img, 0x83FFFC)[0]:08x}")
    print(f"  Wrote {out_bin} ({len(img)} bytes)")


if __name__ == "__main__":
    main()
