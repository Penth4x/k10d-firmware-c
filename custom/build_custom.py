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
import struct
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

CORE_BENCH = (os.environ.get("K10D_CORE_BENCH", "0") == "1")
CUSTOM_CFLAGS = [
    "-ffunction-sections", "-fdata-sections", "-Os", "-Wa,-mrelax",
    "-std=gnu99", "-ffreestanding", "-funsigned-char", "-fleading-underscore",
    "-fno-strict-aliasing", "-Wno-attributes",
    "-DLV_CONF_INCLUDE_SIMPLE",
    "-I", "custom/include", "-I", "custom", "-I", "custom-out", "-I", "third_party/lvgl", "-I", "third_party/lua",
] + (["-DK10D_CORE_BENCH=1"] if CORE_BENCH else [])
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
    elif (REPO / "third_party/lvgl") in src.parents:
        lv_conf = REPO / "custom/lv_conf.h"
        if lv_conf.exists() and lv_conf.stat().st_mtime > dep_mtime:
            dep_mtime = lv_conf.stat().st_mtime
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
    # Omit linit.c (we load base/table/string/math explicitly; avoids dead luaopen_io/os/package refs)
    custom_objs = []
    for src in sorted((REPO / "third_party/lua").glob("*.c")):
        if src.name == "linit.c":
            continue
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

    # Generate custom-out/builtin_lua.inc from modular custom/lua/*.lua sources,
    # precompiled into stripped 32-bit big-endian Lua 5.4.7 bytecode for ~90x faster
    # cold boot on the 96 MHz FR60 CPU (verified on live K10D silicon: 3962ms -> 44ms!).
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
    lua_src_txt = "".join(lua_parts)
    chk = OUT / "builtin_lua_check.lua"
    chk.write_text(lua_src_txt)

    # Build tiny host cross-compiler custom-out/luac_fr30 (LUA_32BITS=1, big-endian dump)
    luac_host = OUT / "luac_fr30"
    luac_src = REPO / "custom/luac_fr30.c"
    lua_core_c = [
        REPO / "third_party/lua" / fn for fn in (
            "lapi.c", "lauxlib.c", "lcode.c", "lctype.c", "ldebug.c", "ldo.c",
            "ldump.c", "lfunc.c", "lgc.c", "llex.c", "lmem.c", "lobject.c",
            "lopcodes.c", "lparser.c", "lstate.c", "lstring.c", "ltable.c",
            "ltm.c", "lundump.c", "lvm.c", "lzio.c",
        )
    ]
    luac_deps = [luac_src] + lua_core_c + [REPO / "third_party/lua/luaconf.h"]
    need_luac = (not luac_host.exists()) or any(
        d.stat().st_mtime > luac_host.stat().st_mtime for d in luac_deps
    )
    if need_luac:
        cmd = [
            "cc", "-O2", "-DLUA_32BITS=1", "-DK10D_CROSS_DUMP_BE=1",
            "-I", str(REPO / "third_party/lua"),
            str(luac_src),
        ] + [str(c) for c in lua_core_c] + ["-lm", "-o", str(luac_host)]
        r_host = subprocess.run(cmd, cwd=str(REPO), capture_output=True, text=True)
        if r_host.returncode != 0:
            raise SystemExit(f"HOST luac_fr30 BUILD FAILED:\n{r_host.stderr}")

    bc_out = OUT / "builtin_lua.luac"
    r_bc = subprocess.run([str(luac_host), str(chk), str(bc_out), "=rom_ui"], capture_output=True, text=True)
    if r_bc.returncode != 0:
        raise SystemExit(f"LUA 5.4 FR30 BYTECODE COMPILE GATE FAILED:\n{r_bc.stderr.strip()}")
    lua_blob = bc_out.read_bytes()
    assert lua_blob[:4] == b"\x1bLua", "Bad Lua bytecode signature!"
    # Sanity-check header: 4B Instruction, 4B lua_Integer, 4B lua_Number, BE LUAC_INT 0x00005678
    assert lua_blob[12:19] == b"\x04\x04\x04\x00\x00\x56\x78", (
        f"Unexpected FR30 BE bytecode header: {lua_blob[:24].hex()}"
    )
    print(f"Precompiled {len(lua_srcs)} Lua scripts: {len(lua_src_txt):,} B src -> {len(lua_blob):,} B stripped 32-bit BE bytecode")
    inc_lines = [
        f"/* Auto-generated stripped 32-bit BE Lua 5.4.7 bytecode from {len(lua_srcs)} files ({len(lua_src_txt)} B src -> {len(lua_blob)} B bc). */",
        f"#define K10D_STOCK_MENUS_LUA_LEN {len(lua_blob)}U",
        "static const unsigned char K10D_STOCK_MENUS_LUA[] = {",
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

    bench_flag_file = OUT / "core_bench.flag"
    want_flag = "1" if CORE_BENCH else "0"
    if not bench_flag_file.exists() or bench_flag_file.read_text().strip() != want_flag:
        bench_flag_file.write_text(want_flag + "\n")
        ui_o = OUT / "custom/k10d_lua_ui.o"
        if ui_o.exists():
            ui_o.unlink()

    custom_srcs = [
        REPO / "custom/k10d_libc_shim.c",
        REPO / "custom/k10d_lvgl_display.c",
        REPO / "custom/k10d_prime_media.c",
        REPO / "custom/k10d_photo_lab.c",
        REPO / "custom/k10d_fx_kernels.c",
        REPO / "custom/k10d_k10f.c",
        REPO / "custom/k10d_usb.c",
        REPO / "custom/k10d_shooting.c",
        REPO / "custom/k10d_milbeaut_probes.c",
        REPO / "custom/k10d_boot_unlock.c",
        REPO / "custom/k10d_ram_kernel.c",
        REPO / "custom/k10d_lua_ui.c",
    ]
    if CORE_BENCH:
        custom_srcs.append(REPO / "custom/k10d_core_bench.c")
    for src in custom_srcs:
        obj = OUT / "custom" / src.with_suffix(".o").name
        custom_objs.append(obj)
        flags = FAST_DISPLAY_CFLAGS if src.name in ("k10d_lvgl_display.c", "k10d_prime_media.c", "k10d_photo_lab.c", "k10d_fx_kernels.c", "k10d_k10f.c", "k10d_core_bench.c") else CUSTOM_CFLAGS
        jobs.append(([CC] + flags + ["-c", "-o", str(obj), str(src)], obj, src))

    setjmp_s = REPO / "custom/fr30_setjmp.S"
    setjmp_o = OUT / "custom/fr30_setjmp.o"
    custom_objs.append(setjmp_o)
    jobs.append(([CC] + CUSTOM_CFLAGS + ["-c", "-o", str(setjmp_o), str(setjmp_s)], setjmp_o, setjmp_s))
    if CORE_BENCH:
        bench_s = REPO / "custom/k10d_core_bench.S"
        bench_o = OUT / "custom/k10d_core_bench_asm.o"
        custom_objs.append(bench_o)
        jobs.append(([CC] + CUSTOM_CFLAGS + ["-c", "-o", str(bench_o), str(bench_s)], bench_o, bench_s))
        print("K10D_CORE_BENCH=1 ENABLED: including cached-ROM core benchmark suite (Sections A-G)")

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
        # Wave 4 W4-1: Redirect initialize_rtos_kernel's tail-jump through our early
        # ___custom_bss zeroing trampoline (keeps 0x10008000 byte-identical 152 B and
        # leaves cpu/gen/initialize_rtos_kernel.asm untouched on master!).
        if asm.name == "initialize_rtos_kernel.asm":
            patched_asm = OUT / "genobj" / "custom_initialize_rtos_kernel.asm"
            txt = asm.read_text()
            assert "#_initialize_rtos_kernel_state_1000ea00" in txt
            patched_txt = txt.replace(
                "#_initialize_rtos_kernel_state_1000ea00",
                "#_k10d_custom_early_bss_zero_and_enter",
            )
            if not patched_asm.exists() or patched_asm.read_text() != patched_txt:
                patched_asm.write_text(patched_txt)
                if o_out.exists():
                    o_out.unlink()
            src_asm = patched_asm
        else:
            src_asm = asm
        if not (o_out.exists() and o_out.stat().st_mtime >= src_asm.stat().st_mtime):
            subprocess.check_call(["python3", "scripts/fasm2gas.py", str(src_asm), str(s_out)], cwd=str(REPO))
            subprocess.check_call([AS, "-o", str(o_out), str(s_out)], cwd=str(REPO))

    # Build defined + undefined symbol sets from all compiled objects (fast batch nm)
    base_objs = core_objs + flasher_o_list + support_objs + custom_objs + gen_objs
    defined = set()
    undefined = set()
    # Add linker-script absolute symbols from syms_linker.inc + k10d-custom.lk
    defined.update({"___custom_bss_start", "___custom_bss_end", "_ROM_FLASHER"})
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

    # Strict audited allowlist of dead cross-references from kept cpu/src/ objects
    # into stripped GUI / PTP / factory-jig subsystems. NEVER blanket-stub unknown
    # symbols (which previously hid 18 missing libgcc float & 64-bit div/mod helpers!).
    ALLOWED_STRIPPED_CROSSREFS = {
        "_FUN_104df5cc", "_FUN_104dfad6", "_FUN_104e0324", "_FUN_104e032c",
        "_alloc_and_init_seven_word_struct", "_check_and_clear_two_flags",
        "_check_mode_transition_validity", "_clear_struct_field_at_offset_8",
        "_cls_10559fc0_delete", "_cls_10559fc0_new", "_cls_10564150_new",
        "_cls_105643d0_new", "_cls_105956e0_new", "_cls_105ba124_delete",
        "_cls_105ba124_new", "_cls_105bb69c_new", "_cls_105bb920_new",
        "_cls_105bbbb4_new", "_cls_105bc1c4_new", "_cls_105bc4d8_new",
        "_compute_and_set_setting_value", "_compute_and_store_setting_value_104d3e0a",
        "_compute_and_store_setting_value_104d40cc", "_compute_and_store_setting_value_104d413a",
        "_compute_and_store_setting_value_104d41a8", "_compute_and_store_setting_value_104d4216",
        "_compute_and_store_setting_value_104d4284", "_copy_word_from_global_104df702",
        "_dispatch_event_0x29_via_vtable", "_dispatch_virtual_call_on_param1_104d84ca",
        "_dispatch_virtual_slot_two_104df936", "_empty_stub_1039fe1a",
        "_empty_stub_1040a01e", "_empty_stub_1040a020", "_empty_stub_104df724",
        "_factory_test_host_check_pin", "_factory_test_host_new",
        "_factory_test_host_trigger_and_wait", "_free_if_heap_flag_set_104df672",
        "_get_or_create_singleton_object_10390eea", "_get_or_create_singleton_object_103b9478",
        "_get_or_create_singleton_object_104df02a", "_get_or_init_singleton_object_103c74d0",
        "_get_or_init_singleton_object_103c8200", "_get_or_init_sram_block_10409fec",
        "_get_or_init_sram_object_103c0f94", "_get_or_init_sram_object_103c63a0",
        "_get_or_init_static_buffer_103fe528", "_init_singleton_object_103cc008",
        "_initialize_linked_struct_fields", "_initialize_singleton_object_103d4044",
        "_invoke_virtual_slot_two_1039fd58", "_parse_escaped_string_width",
        "_poll_event_queue_for_mask", "_process_event_queue_entry_103fe55a",
        "_query_exposure_status_block", "_read_field_at_offset_four_104df156",
        "_release_object_members", "_reset_and_select_channel_10399eb0",
        "_reset_vtable_and_free_if_flagged_103c71c8", "_reset_vtable_and_free_if_owned_104df8f6",
        "_return_1_stub_104df720", "_set_mode_dependent_setting_104d42f2",
        "_set_mode_dependent_setting_104d451a", "_set_setting_by_index_and_flag",
        "_set_setting_from_lookup", "_text_set_language", "_update_state_and_notify",
        "_usb_ptp_data_pipe_new", "_usb_ptp_data_pipe_notify_ctrl",
        "_usb_ptp_data_pipe_on_rx_done", "_usb_ptp_data_pipe_on_tx_done",
        "_usb_ptp_data_pipe_prep_rx", "_usb_ptp_data_pipe_prep_tx",
        "_usb_ptp_data_pipe_set_cb", "_usb_ptp_data_pipe_set_ep",
        "_usb_ptp_data_pipe_stage_buf", "_usb_ptp_data_pipe_start_rx",
        "_usb_ptp_data_pipe_start_tx", "_validate_sequence_counter",
        "_write_exposure_settings_block", "_write_setting_from_index",
        "_write_setting_pair_by_id", "_write_setting_pair_from_object",
    }

    # Verify ZERO undefined symbols in custom/lua/lvgl/support objects!
    custom_undef = set()
    for o in custom_objs + support_objs:
        rc = subprocess.run([NM, "-u", str(o)], capture_output=True, text=True)
        for ln in rc.stdout.splitlines():
            parts = ln.split()
            if len(parts) >= 2 and parts[0] == "U" and parts[1] not in defined:
                custom_undef.add((parts[1], o.name))
    if custom_undef:
        print(f"ERROR: {len(custom_undef)} UNRESOLVED SYMBOL(S) IN CUSTOM/LUA/LVGL/SUPPORT OBJECTS:")
        for sym, oname in sorted(custom_undef):
            print(f"  {sym} (referenced by {oname})")
        return 1

    missing = sorted(s for s in (undefined - defined) if s.startswith("_"))
    unexpected = [s for s in missing if s not in ALLOWED_STRIPPED_CROSSREFS or s.startswith("___")]
    if unexpected:
        print(f"ERROR: {len(unexpected)} UNAPPROVED UNDEFINED SYMBOL(S) (refusing to auto-stub!):")
        for sym in unexpected:
            print(f"  {sym}")
        return 1
    print(f"Defined symbols: {len(defined)}, audited stripped cross-refs: {len(missing)} (0 unexpected, 0 custom/libgcc undefs)")
    stub_s = OUT / "custom/stripped_stubs.s"
    stub_o = OUT / "custom/stripped_stubs.o"
    stub_s.parent.mkdir(parents=True, exist_ok=True)
    lines = [
        "\t.section .text._k10d_stripped_stub,\"ax\",@progbits",
        "\t.p2align 1",
        "\t.extern _k10d_stripped_stub_record",
        "\t.globl _k10d_stripped_stub",
        "_k10d_stripped_stub:",
        "\tmov rp, r4",
        "\tldi:32 #_k10d_stripped_stub_record, r12",
        "\tjmp @r12",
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
    # Relocate custom .bss to verified-untouched SDRAM gap 0x80080000..0x800e0000
    # (150 KB above stock .bss end 0x8005b498, 64 KB below 0x800f0000, 100% outside all 7 REALOS pools;
    # previously 0x8fc00000 overlapped unallocated inside POOL[1] 0x80d00000..0x90000000!).
    lk_txt = lk_txt.replace(
        "KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000",
        "KERNEL_RAM (rwx) : ORIGIN = 0x80080000, LENGTH = 0x60000",
    )
    lk_txt += "\nPROVIDE(___custom_bss_start = 0x80080000);\nPROVIDE(___custom_bss_end = 0x80080000);\n"
    custom_lk.write_text(lk_txt)

    link_cmd = OUT / "link.cmd"
    r = subprocess.run(["python3", "scripts/gen_link_cmd.py", "0x10840000"], cwd=str(REPO), capture_output=True, text=True, check=True)
    link_cmd.write_text(
        r.stdout
         .replace("k10d-gnu.lk", "custom-out/k10d-custom.lk")
         .replace("SYSTRAP=10a40000", "SYSTRAP=10b00000")
    )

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
    # verified-untouched SDRAM gap 0x80080000..0x800e0000 (100% outside stock .bss, all 7 REALOS pools,
    # and stock RTOS KERNEL_RAM 0x6a000000)!
    ip_txt = inplace_lk.read_text().replace("gnu-out/syms_linker.inc", "custom-out/syms_linker.inc")
    ip_txt = ip_txt.replace(
        "KERNEL_RAM (rwx) : ORIGIN = 0x6a000000, LENGTH = 0x10000",
        "KERNEL_RAM (rwx) : ORIGIN = 0x80080000, LENGTH = 0x60000",
    )
    ip_txt = ip_txt.replace(
        ".bss (NOLOAD) : { ",
        ".bss (NOLOAD) : { . = ALIGN(4); ___custom_bss_start = .; ",
    )
    ip_txt = ip_txt.replace(
        "*(COMMON) } > KERNEL_RAM",
        "*(COMMON) . = ALIGN(4); ___custom_bss_end = .; } > KERNEL_RAM",
    )
    inplace_lk.write_text(ip_txt)

    ip_elf = OUT / "inplace.elf"
    r = subprocess.run([LD, "--relax", f"@{ip_cmd}", "-Map", str(OUT / "ip.map"), "-o", str(ip_elf)], cwd=str(REPO), capture_output=True, text=True)
    if r.returncode != 0:
        print("IN-PLACE LINK FAILED:")
        print("\n".join(l for l in r.stderr.splitlines() if "orphan section" not in l)[:2000])
        return 1

    # HARD GATE: Refuse to pack if ANY .data / .data.* section lands in NOR ROM (0x10xxxxxx)!
    # Because custom/lua/lvgl has no ROM->RAM .data copy loop, non-zero initialized mutable globals
    # placed in 0x10xxxxxx silently drop every runtime write on real NOR flash silicon!
    ip_map_txt = (OUT / "ip.map").read_text()
    rom_data_hits = re.findall(
        r"^\s*(\.data(?:\.[^\s]+)?)\s+(0x10[0-9a-f]+)\s+(0x[0-9a-f]+)\s+(.*)$",
        ip_map_txt, re.M
    )
    rom_data_nonzero = [(sec, addr, int(sz, 16), obj) for sec, addr, sz, obj in rom_data_hits if int(sz, 16) > 0]
    if rom_data_nonzero:
        print(f"ERROR: {len(rom_data_nonzero)} WRITABLE .data SECTION(S) PLACED IN READ-ONLY NOR ROM (0x10xxxxxx)!")
        for sec, addr, sz, obj in rom_data_nonzero:
            print(f"  {addr} ({sz}B) {sec} <- {obj}")
        print("Move mutable globals to .bss (zero-init + runtime init) or make read-only tables 'const'!")
        return 1
    print("NOR ROM .data gate PASS: 0 writable .data sections in 0x10xxxxxx")

    # HARD GATE 2 (Overnight K1 fix): Refuse to pack if ___custom_bss ever drifts outside
    # verified-untouched SDRAM gap 0x80080000..0x800e0000 (outside stock .bss 0x8005b498 and all 7 REALOS pools)!
    m_bs = re.search(r"^\s*(0x[0-9a-f]+)\s+___custom_bss_start\s*=", ip_map_txt, re.M)
    m_be = re.search(r"^\s*(0x[0-9a-f]+)\s+___custom_bss_end\s*=", ip_map_txt, re.M)
    if not (m_bs and m_be):
        print("ERROR: Could not locate ___custom_bss_start / ___custom_bss_end in ip.map!")
        return 1
    bss_start, bss_end = int(m_bs.group(1), 16), int(m_be.group(1), 16)
    if not (0x80080000 <= bss_start < bss_end <= 0x800e0000):
        print(f"ERROR: ___custom_bss ({bss_start:#x}..{bss_end:#x}) OUTSIDE safe SDRAM gap 0x80080000..0x800e0000!")
        return 1
    print(f"Custom .bss range gate PASS: {bss_start:#x}..{bss_end:#x} ({bss_end - bss_start} B, outside all 7 REALOS pools)")

    out_bin = OUT / "k10d_custom_lvgl_lua.BIN"
    env = dict(os.environ, FR30_TOOLCHAIN=str(TOOLCHAIN.parent))
    subprocess.check_call([
        "python3", "scripts/gnu_inplace_pack.py", str(ip_elf), STOCK_BIN, str(inplace_lk), str(out_bin)
    ], cwd=str(REPO), env=env)

    # Stamp PentH4X ROM header as Version 1.90 (0x015A 0000 at 0x1C..0x1F + ASCII "Version 1.90")
    # so PentH4X is clearly distinct from official Pentax 1.00..1.31 (reserving 2.00 for completely
    # Pentax-blob-free source-compiled firmware) AND flashes in one step over both Stock 1.31 and
    # community binary-patched 1.35 bodies (0x0123/0x0135 <= 0x015A in fwupdater_check_version).
    img = bytearray(out_bin.read_bytes())
    assert img[0x55:0x67] == b"Version 1.31      ", f"Unexpected header version string: {img[0x55:0x67]!r}"
    img[0x1C:0x20] = struct.pack(">I", 0x015A0000)
    img[0x55:0x67] = b"Version 1.90      "
    img[0xFC:0x100] = b"\x00\x00\x00\x00"
    ws = sum(struct.unpack(">%dI" % (0x800000 // 4), img[:0x800000])) & 0xFFFFFFFF
    comp = (-ws) & 0xFFFFFFFF
    img[0xFC:0x100] = struct.pack(">I", comp)
    assert (sum(struct.unpack(">%dI" % (0x800000 // 4), img[:0x800000])) & 0xFFFFFFFF) == 0
    out_bin.write_bytes(img)
    print(f"PentH4X ROM version header stamped: Ver. 1.90 (0x015A0000 @ 0x1C, 0xFC=0x{comp:08X}, wordsum32=0x00000000)")

    subprocess.check_call([
        "python3", "scripts/elf_to_etr_map.py", str(ip_elf), str(OUT / "k10d_custom_lvgl_lua.map")
    ], cwd=str(REPO))

    print(f"\n=== CUSTOM FIRMWARE BUILT IN {time.time() - t0:.1f}s -> {out_bin} ===")
    return 0


if __name__ == "__main__":
    sys.exit(main())
