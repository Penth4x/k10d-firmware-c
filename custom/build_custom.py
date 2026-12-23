#!/usr/bin/env python3
"""Build Pentax K10D custom stripped firmware (LVGL 9.2 + PUC Lua 5.4).

Strips legacy bloat out of the build:
  - Stock C++ GUI (002..096, 252..260, 149_screen_manager, 198_event_dispatch, 199_settings_menu_manager)
  - PictBridge / DPS XML (245..251, 287)
  - Factory calibration jigs (269, 271, 278, 281, 286, 289)
  - USB PTP data pipe (cpu/src/usb/usb_ptp_data_pipe.c)

Compiles kept core camera/RTOS/HAL sources + PUC Lua 5.4.7 + LVGL 9.2.2 + custom UI,
filters stripped symbols in vtables/fnptrs to a 2-byte ret stub, links with --gc-sections,
and packs a bootable K10D firmware image (custom-out/k10d_custom_lvgl_lua.BIN).
"""
import concurrent.futures
import os
import pathlib
import re
import subprocess
import sys
import time

REPO = pathlib.Path(__file__).resolve().parent.parent
OUT = REPO / "custom-out"
TOOLCHAIN = pathlib.Path(os.environ.get("FR30_TOOLCHAIN", "/home/memorai/fr30-toolchain")) / "bin"
CC = str(TOOLCHAIN / "fr30-elf-gcc")
AS = str(TOOLCHAIN / "fr30-elf-as")
LD = str(TOOLCHAIN / "fr30-elf-ld")
NM = str(TOOLCHAIN / "fr30-elf-nm")
OBJCOPY = str(TOOLCHAIN / "fr30-elf-objcopy")
OBJDUMP = str(TOOLCHAIN / "fr30-elf-objdump")
SIZE = str(TOOLCHAIN / "fr30-elf-size")
STOCK_BIN = os.environ.get("STOCK_BIN", "/home/memorai/k10d-re/FWDC162B.BIN")

STRIP_DIR_PREFIXES = tuple(
    [f"{n:03d}_" for n in range(2, 97)]           # Stock 2006 C++ GUI (002..096: 3,229 files!)
    + [f"{n:03d}_" for n in range(245, 251)]      # PictBridge / DPS XML (245..250)
    + ["287_"]                                    # PictBridge XML (287)
    + ["149_", "198_", "199_"]                    # Stock GUI ScreenManager & Component tree
)

STRIP_FILES = {
    "cpu/src/usb/usb_ptp_data_pipe.c",
    "cpu/src/service_menu/factory_test_host.c",
}

CORE_CFLAGS = [
    "-ffunction-sections", "-fdata-sections", "-Os", "-Wa,-mrelax",
    "-std=gnu89", "-ffreestanding", "-funsigned-char", "-fleading-underscore",
    "-fno-strict-aliasing", "-fno-delete-null-pointer-checks", "-fwrapv", "-fno-ivopts",
    "-D__interrupt=__attribute__((interrupt))", "-fno-aggressive-loop-optimizations",
    "-DK10D_CUSTOM_LVGL_LUA=1",
    "-I", "gnu-compat/include", "-I", "cpu/include",
]

CUSTOM_CFLAGS = [
    "-ffunction-sections", "-fdata-sections", "-Os", "-Wa,-mrelax",
    "-std=gnu99", "-ffreestanding", "-funsigned-char", "-fleading-underscore",
    "-fno-strict-aliasing", "-Wno-attributes",
    "-DLV_CONF_INCLUDE_SIMPLE",
    "-I", "custom/include", "-I", "custom", "-I", "custom-out", "-I", "third_party/lvgl", "-I", "third_party/lua",
]
FAST_DISPLAY_CFLAGS = [f if f != "-Os" else "-O2" for f in CUSTOM_CFLAGS]


def is_stripped(rel_path: str) -> bool:
    if rel_path in STRIP_FILES:
        return True
    parts = pathlib.Path(rel_path).parts
    if len(parts) >= 3 and parts[0] == "cpu" and parts[1] == "src":
        subdir = parts[2]
        if subdir.startswith(STRIP_DIR_PREFIXES):
            return True
    return False


def run_job(args):
    cmd, dst, src = args
    dst.parent.mkdir(parents=True, exist_ok=True)
    dep_mtime = src.stat().st_mtime
    if src.parent == REPO / "custom":
        for hdr in (REPO / "custom").glob("*.h"):
            hm = hdr.stat().st_mtime
            if hm > dep_mtime:
                dep_mtime = hm
    if dst.exists() and dst.stat().st_mtime >= dep_mtime:
        return (True, "")
    r = subprocess.run(cmd, cwd=str(REPO), capture_output=True, text=True)
    if r.returncode != 0:
        return (False, f"FAIL {src}:\n{r.stderr[:400]}")
    return (True, "")


def main():
    t0 = time.time()
    OUT.mkdir(parents=True, exist_ok=True)

    # 1. Enumerate core C files (stripping legacy GUI / PictBridge / factory jigs / PTP)
    all_c = sorted(REPO.glob("cpu/src/*/**/*.c"))
    kept_c, stripped_c = [], []
    for p in all_c:
        rel = p.relative_to(REPO).as_posix()
        if is_stripped(rel):
            stripped_c.append(rel)
        else:
            kept_c.append(p)
    print(f"Core C files: {len(kept_c)} kept, {len(stripped_c)} STRIPPED (GUI/PictBridge/jigs/PTP)")

    # 2. Collect compile jobs: core C + runtime + Lua + LVGL + custom
    jobs = []
    core_objs = []
    flasher_objs = []
    for p in kept_c:
        rel = p.relative_to(REPO / "cpu/src")
        obj = OUT / "obj" / rel.with_suffix(".o")
        if rel.parts[0] == "000_ram_flasher":
            flasher_objs.append((p, obj))
        else:
            core_objs.append(obj)
            jobs.append(([CC] + CORE_CFLAGS + ["-c", "-o", str(obj), str(p)], obj, p))

    # Support C files (libgcc_shim, runtime, cnames, softfloat_bridge, runtime_aliases)
    support_objs = []
    for name, src, extra in [
        ("libgcc_shim.o", REPO / "gnu-compat/libgcc_shim.c", []),
        ("cnames.o", REPO / "gnu-compat/cnames.c", []),
        ("softfloat_bridge.o", REPO / "gnu-compat/softfloat_bridge.c", ["-I", "gnu-compat"]),
        ("runtime_aliases.o", REPO / "gnu-compat/runtime_aliases.c", ["-I", "gnu-compat"]),
    ]:
        obj = OUT / "support" / name
        support_objs.append(obj)
        jobs.append(([CC] + CORE_CFLAGS + extra + ["-c", "-o", str(obj), str(src)], obj, src))

    for src in sorted((REPO / "gnu-compat/runtime").glob("*.c")):
        obj = OUT / "runtime" / src.with_suffix(".o").name
        support_objs.append(obj)
        jobs.append((
            [CC] + CORE_CFLAGS + ["-U__K10D_FUNCS_H__", "-Dgnu_runtime_no_funcs",
                                  "-include", "gnu-compat/runtime_decls.h",
                                  "-c", "-o", str(obj), str(src)],
            obj, src
        ))

    # Lua 5.4.7 + LVGL 9.2.2 + custom drivers
    custom_objs = []
    for src in sorted((REPO / "third_party/lua").glob("*.c")):
        obj = OUT / "lua" / src.with_suffix(".o").name
        custom_objs.append(obj)
        jobs.append(([CC] + CUSTOM_CFLAGS + ["-c", "-o", str(obj), str(src)], obj, src))

    for src in sorted((REPO / "third_party/lvgl/src").rglob("*.c")):
        rel = src.relative_to(REPO / "third_party/lvgl/src")
        obj = OUT / "lvgl" / rel.with_suffix(".o")
        custom_objs.append(obj)
        # Compile hot LVGL rasterizer & core render loop with -O2 for FR30 speed!
        # (lv_draw_sw_blend.c hits a GCC FR30 reload constraint at -O2; its hot inner loops
        #  live in lv_draw_sw_blend_to_rgb565.c which compiles cleanly at -O2!)
        hot_lvgl = rel.parts[0] in ("draw", "core") and src.name != "lv_draw_sw_blend.c"
        flags = FAST_DISPLAY_CFLAGS if hot_lvgl else CUSTOM_CFLAGS
        jobs.append(([CC] + flags + ["-c", "-o", str(obj), str(src)], obj, src))

    # Generate custom-out/builtin_lua.inc from modular custom/lua/*.lua sources
    lua_dir = REPO / "custom/lua"
    lua_srcs = sorted(lua_dir.glob("*.lua"))
    assert lua_srcs, "No custom/lua/*.lua files found!"
    builtin_inc = OUT / "builtin_lua.inc"
    lua_parts = []
    for lp in lua_srcs:
        lua_parts.append(f"-- === {lp.name} ===\n")
        lua_parts.append(lp.read_text())
        if not lua_parts[-1].endswith("\n"):
            lua_parts.append("\n")
    lua_blob = "".join(lua_parts).encode("utf-8") + b"\x00"
    inc_lines = [
        f"/* Auto-generated from {len(lua_srcs)} files in custom/lua/*.lua ({len(lua_blob) - 1} B). Do not edit directly. */",
        "static const char K10D_STOCK_MENUS_LUA[] = {",
    ]
    for off in range(0, len(lua_blob), 16):
        row = ", ".join(str(b) for b in lua_blob[off:off + 16])
        inc_lines.append(f"  {row},")
    inc_lines.append("};")
    new_inc_txt = "\n".join(inc_lines) + "\n"
    if not builtin_inc.exists() or builtin_inc.read_text() != new_inc_txt:
        builtin_inc.write_text(new_inc_txt)
        # Touch k10d_lua_ui.o out of date when builtin_lua.inc changes
        ui_o = OUT / "custom/k10d_lua_ui.o"
        if ui_o.exists():
            ui_o.unlink()

    for src in [
        REPO / "custom/k10d_libc_shim.c",
        REPO / "custom/k10d_lvgl_display.c",
        REPO / "custom/k10d_prime_media.c",
        REPO / "custom/k10d_usb.c",
        REPO / "custom/k10d_lua_ui.c",
    ]:
        obj = OUT / "custom" / src.with_suffix(".o").name
        custom_objs.append(obj)
        flags = FAST_DISPLAY_CFLAGS if src.name in ("k10d_lvgl_display.c", "k10d_prime_media.c") else CUSTOM_CFLAGS
        jobs.append(([CC] + flags + ["-c", "-o", str(obj), str(src)], obj, src))

    setjmp_s = REPO / "custom/fr30_setjmp.S"
    setjmp_o = OUT / "custom/fr30_setjmp.o"
    custom_objs.append(setjmp_o)
    jobs.append(([CC] + CUSTOM_CFLAGS + ["-c", "-o", str(setjmp_o), str(setjmp_s)], setjmp_o, setjmp_s))

    print(f"Compiling {len(jobs)} objects (-j 6)...")
    fails = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
        for ok, err in ex.map(run_job, jobs):
            if not ok:
                fails.append(err)
    if fails:
        print(f"COMPILE FAILED ({len(fails)}):")
        for f in fails[:10]:
            print(f)
        return 1

    # RAM flasher objects (renamed to .flasher)
    flasher_o_list = []
    for src, obj in flasher_objs:
        obj.parent.mkdir(parents=True, exist_ok=True)
        flasher_o_list.append(obj)
        if not (obj.exists() and obj.stat().st_mtime >= src.stat().st_mtime):
            cmd = [CC] + [f for f in CORE_CFLAGS if f not in ("-ffunction-sections", "-fdata-sections")] + [
                "-fno-function-sections", "-fno-data-sections", "-c", "-o", str(obj), str(src)
            ]
            subprocess.check_call(cmd, cwd=str(REPO))
            for sec in [".rodata", ".text"]:
                subprocess.run([OBJCOPY, "--rename-section", f"{sec}=.flasher", str(obj)], capture_output=True)

    print(f"All C/Lua/LVGL/flasher objects compiled in {time.time() - t0:.1f}s!")

    # 3. Generate syms_linker.inc and assemble cpu/gen/*.asm (filtering stripped refs in vtables/fnptrs!)
    syms_inc = OUT / "syms_linker.inc"
    subprocess.check_call(["python3", "scripts/gen_syms_linker.py", str(syms_inc)], cwd=str(REPO))

    # Collect defined symbols from all compiled C/Lua/LVGL/support/flasher objects + non-table gen asm
    # First assemble all non-table gen .asm files
    table_asms = {"vtables.asm", "rodata_fnptrs.asm", "data_image_fnptrs.asm"}
    gen_objs = []
    non_table_asms = [p for p in sorted((REPO / "cpu/gen").glob("*.asm")) if p.name != "lib911_thunks.asm" and p.name not in table_asms]
    for asm in non_table_asms:
        s_out = OUT / "genobj" / asm.with_suffix(".s").name
        o_out = OUT / "genobj" / asm.with_suffix(".o").name
        o_out.parent.mkdir(parents=True, exist_ok=True)
        gen_objs.append(o_out)
        if not (o_out.exists() and o_out.stat().st_mtime >= asm.stat().st_mtime):
            subprocess.check_call(["python3", "scripts/fasm2gas.py", str(asm), str(s_out)], cwd=str(REPO))
            subprocess.check_call([AS, "-o", str(o_out), str(s_out)], cwd=str(REPO))

    # Build defined + undefined symbol sets from all compiled objects (fast batch nm)
    base_objs = core_objs + flasher_o_list + support_objs + custom_objs + gen_objs
    defined = set()
    undefined = set()
    # Add linker-script absolute symbols from syms_linker.inc
    for ln in syms_inc.read_text().splitlines():
        m = re.match(r"PROVIDE\((\w+)\s*=", ln.strip())
        if not m:
            m = re.match(r"(\w+)\s*=", ln.strip())
        if m:
            defined.add(m.group(1))
    # Batch nm in chunks of 500
    chunk = 500
    for i in range(0, len(base_objs), chunk):
        r = subprocess.run([NM, "--defined-only", "-g"] + [str(o) for o in base_objs[i:i+chunk]], capture_output=True, text=True)
        for ln in r.stdout.splitlines():
            parts = ln.split()
            if len(parts) >= 3:
                defined.add(parts[2])
        r2 = subprocess.run([NM, "-u"] + [str(o) for o in base_objs[i:i+chunk]], capture_output=True, text=True)
        for ln in r2.stdout.splitlines():
            parts = ln.split()
            if len(parts) >= 2 and parts[0] == "U":
                undefined.add(parts[1])

    # Emit stub object for any stripped symbols referenced by kept code or vtables
    missing = sorted(s for s in (undefined - defined) if s.startswith("_"))
    print(f"Defined symbols: {len(defined)}, stripped cross-refs to stub: {len(missing)}")
    stub_s = OUT / "custom/stripped_stubs.s"
    stub_o = OUT / "custom/stripped_stubs.o"
    stub_s.parent.mkdir(parents=True, exist_ok=True)
    lines = [
        "\t.section .text._k10d_stripped_stub,\"ax\",@progbits",
        "\t.p2align 1",
        "\t.globl _k10d_stripped_stub",
        "_k10d_stripped_stub:",
        "\tldi:8 #0, r4",
        "\tret",
    ]
    for sym in missing:
        lines.append(f"\t.weak {sym}")
        lines.append(f"\t.set {sym}, _k10d_stripped_stub")
    stub_s.write_text("\n".join(lines) + "\n")
    subprocess.check_call([AS, "-o", str(stub_o), str(stub_s)], cwd=str(REPO))

    # Filter vtables.asm / rodata_fnptrs.asm / data_image_fnptrs.asm -> replace stripped syms with _k10d_stripped_stub
    replaced_slots = 0
    for name in sorted(table_asms):
        asm = REPO / "cpu/gen" / name
        f_asm = OUT / "genobj" / f"filtered_{name}"
        s_out = OUT / "genobj" / asm.with_suffix(".s").name
        o_out = OUT / "genobj" / asm.with_suffix(".o").name
        out_lines = []
        for ln in asm.read_text().splitlines():
            m = re.match(r"^(\s*\.DATA\.L\s+)(_[A-Za-z0-9_]+)(.*)$", ln)
            if m and m.group(2) not in defined:
                out_lines.append(f"{m.group(1)}_k10d_stripped_stub{m.group(3)}")
                replaced_slots += 1
            else:
                out_lines.append(ln)
        f_asm.write_text("\n".join(out_lines) + "\n")
        subprocess.check_call(["python3", "scripts/fasm2gas.py", str(f_asm), str(s_out)], cwd=str(REPO))
        subprocess.check_call([AS, "-o", str(o_out), str(s_out)], cwd=str(REPO))
        gen_objs.append(o_out)
    print(f"Filtered {replaced_slots} stripped vtable/fnptr slots -> _k10d_stripped_stub")

    # 4. Generate custom link script (pointing INCLUDE at custom-out/syms_linker.inc)
    custom_lk = OUT / "k10d-custom.lk"
    lk_txt = (REPO / "k10d-gnu.lk").read_text().replace("gnu-out/syms_linker.inc", "custom-out/syms_linker.inc")
    lk_txt = lk_txt.replace(
        "KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000",
        "KERNEL_RAM (rwx) : ORIGIN = 0x8fc00000, LENGTH = 0x100000",
    )
    lk_txt += "\nPROVIDE(___custom_bss_start = 0x8fc00000);\nPROVIDE(___custom_bss_end = 0x8fc00000);\n"
    custom_lk.write_text(lk_txt)

    link_cmd = OUT / "link.cmd"
    r = subprocess.run(["python3", "scripts/gen_link_cmd.py", "0x10840000"], cwd=str(REPO), capture_output=True, text=True, check=True)
    link_cmd.write_text(r.stdout.replace("k10d-gnu.lk", "custom-out/k10d-custom.lk"))

    all_objs = sorted(set(str(o) for o in (base_objs + gen_objs + [stub_o])))
    obj_lst = OUT / "objects.lst"
    obj_lst.write_text("\n".join(all_objs) + "\n")

    # Relocated link (first pass, provides relaxed sizes for gen_inplace_gnu_lk.py)
    ldfull = OUT / "ldfull.cmd"
    ldfull.write_text(link_cmd.read_text() + f"@{obj_lst}\n")
    elf = OUT / "firmware_custom.elf"
    print(f"Linking {len(all_objs)} objects...")
    r = subprocess.run([LD, "--relax", f"@{ldfull}", "-o", str(elf)], cwd=str(REPO), capture_output=True, text=True)
    if r.returncode != 0:
        print("LINK FAILED:")
        print(r.stderr[:2000])
        return 1
    print(subprocess.check_output([SIZE, str(elf)], text=True))

    # 5. In-place pack into bootable K10D BIN (preserving stock 64KB boot block + valid checksums!)
    inplace_lk = OUT / "inplace.lk"
    ip_cmd = OUT / "ip.cmd"
    subprocess.check_call([
        "python3", "scripts/gen_inplace_gnu_lk.py",
        "--objdump", OBJDUMP, "--nm", NM, "--as", AS, "--objcopy", OBJCOPY,
        str(obj_lst), str(elf), str(link_cmd), str(inplace_lk), str(ip_cmd)
    ], cwd=str(REPO))
    # Ensure inplace.lk references custom-out/syms_linker.inc and puts custom .bss in
    # dedicated SDRAM (0x8fc00000, above Layer B) so we NEVER clobber stock RTOS KERNEL_RAM (0x6a000000)!
    ip_txt = inplace_lk.read_text().replace("gnu-out/syms_linker.inc", "custom-out/syms_linker.inc")
    ip_txt = ip_txt.replace(
        "KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000",
        "KERNEL_RAM (rwx) : ORIGIN = 0x8fc00000, LENGTH = 0x100000",
    )
    ip_txt = ip_txt.replace(
        ".bss (NOLOAD) : { ",
        ".bss (NOLOAD) : { ___custom_bss_start = .; ",
    )
    ip_txt = ip_txt.replace(
        "*(COMMON) } > KERNEL_RAM",
        "*(COMMON) ___custom_bss_end = .; } > KERNEL_RAM",
    )
    inplace_lk.write_text(ip_txt)

    ip_elf = OUT / "inplace.elf"
    r = subprocess.run([LD, "--relax", f"@{ip_cmd}", "-Map", str(OUT / "ip.map"), "-o", str(ip_elf)], cwd=str(REPO), capture_output=True, text=True)
    if r.returncode != 0:
        print("IN-PLACE LINK FAILED:")
        print("\n".join(l for l in r.stderr.splitlines() if "orphan section" not in l)[:2000])
        return 1

    out_bin = OUT / "k10d_custom_lvgl_lua.BIN"
    env = dict(os.environ, FR30_TOOLCHAIN=str(TOOLCHAIN.parent))
    subprocess.check_call([
        "python3", "scripts/gnu_inplace_pack.py", str(ip_elf), STOCK_BIN, str(inplace_lk), str(out_bin)
    ], cwd=str(REPO), env=env)
    subprocess.check_call([
        "python3", "scripts/elf_to_etr_map.py", str(ip_elf), str(OUT / "k10d_custom_lvgl_lua.map")
    ], cwd=str(REPO))

    print(f"\n=== CUSTOM FIRMWARE BUILT IN {time.time() - t0:.1f}s -> {out_bin} ===")
    return 0


if __name__ == "__main__":
    sys.exit(main())
