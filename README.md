# K10D firmware, in C (`custom/lvgl-lua-poc` — PentH4X Frontend)

> **Branch note:** This branch builds the **PentH4X custom DSLR frontend** (LVGL 9.2 + PUC Lua 5.4 +
> on-camera Film Lab + hardware capture/ISP pipeline) on top of the GNU `k10d-firmware-c` base.
> See [PentH4X custom frontend](#penth4x-custom-frontend-customlvgl-lua-poc) below to build, emulate,
> and flash it.

A C reconstruction of the Pentax K10D DSLR firmware (`FWDC162B`, v1.31), recovered by
decompiling the camera's flash image with Ghidra (Fujitsu FR / FR60Lite, big-endian) and
reconciling the result until it type-checks, recompiles, links, and **boots in emulation**.

Two processors, one file per recovered function:

- `cpu/` — the main CPU (@ `0x10000000`), grouped by recovered module under `cpu/src/<module>/`.
- `companion/` — the companion CPU's firmware (the "`0xC0000` CPU", its own MB91F-family CPU and flash;
  image at file `0x800000` of the update): camera control, AF, the CPUCOM link to the main CPU. (Build
  scripts WIP.) Early notes called it a "DSP"; it is not one.

The workflow is: **edit the C here → rebuild → diff the rebuilt image against the original in
emulation → fix the diverging function → repeat → commit.** The compiler and the differential
emulator keep every change honest.

---

## What you provide

The repo is self-contained *source*, but building a runnable image needs three external pieces:

1. **The `fr30-elf` GNU toolchain** — GCC from [Penth4x/gcc](https://github.com/Penth4x/gcc) branch
   `fr60` and binutils from [Penth4x/binutils-gdb](https://github.com/Penth4x/binutils-gdb) branch
   `fr60-relax` (upstream plus FR30 fixes in both; stock upstream will not build a working image).
   Build it as below.
2. **The original firmware** `FWDC162B.BIN` (v1.31). The build harvests every **non-code** byte
   (rodata / data / jump tables) and the boot block from it and puts back only the recompiled
   **code**; the original binary is *not* distributed in this repo. Point `STOCK_BIN` / `FW131` at
   your own copy.
3. **`qemu-system-frn`** — the QEMU FRN machine target, to boot and diff, from
   [Penth4x/qemu](https://github.com/Penth4x/qemu) branch `frn-publish`. Build it as below.

Fujitsu's Softune compiler (`fcc911s`, run under `wine`) was used early on and is **no longer a
supported way to build**; `cpu/build.sh`, `BUILD.md` and `cpu/out/` belong to that retired build.

---

## Build the toolchain

The toolchain is built from two Penth4x forks, both upstream plus FR30 work:

| repo / branch | changes from upstream |
|---|---|
| [Penth4x/binutils-gdb](https://github.com/Penth4x/binutils-gdb) `fr60-relax` | linker relaxation (`ldi:32`/`ldi:20` + `call @rN` → `call label`, enabled with `-mrelax` / `--relax`); gas PC-relative fix for forced relocations (a `call`/`bra` to a global symbol in the same section landed short of its target) |
| [Penth4x/gcc](https://github.com/Penth4x/gcc) `fr60` | FR30 backend fixes (`*addsi_for_reload` constraints; without them GCC miscompiles code this firmware needs — `toolchain/gcc-repros/` holds the reproducers) and FR60 tuning (multiply/shift costs, `mulh`/`muluh` for 16-bit multiplies, ...) |

Build binutils first and install both into one prefix; GCC's configure finds the assembler and
linker there. GCC needs the GMP, MPFR and MPC development libraries: install them from your
distribution (`libgmp-dev libmpfr-dev libmpc-dev`, or `gmp-devel mpfr-devel libmpc-devel`), or run
`./contrib/download_prerequisites` in the GCC source tree to build them in-tree.

```sh
PREFIX=$HOME/fr30-toolchain

# binutils (Penth4x fork)
git clone -b fr60-relax https://github.com/Penth4x/binutils-gdb.git binutils-src
mkdir binutils-build && cd binutils-build
../binutils-src/configure --target=fr30-elf --prefix=$PREFIX \
    --disable-gdb --disable-sim --disable-gprof --disable-gprofng --disable-nls --disable-werror
make -j$(nproc) && make install && cd ..

# gcc (Penth4x fork), C only, no target libc
export PATH=$PREFIX/bin:$PATH
git clone -b fr60 https://github.com/Penth4x/gcc.git gcc-src
mkdir gcc-build && cd gcc-build
../gcc-src/configure --target=fr30-elf --prefix=$PREFIX --enable-languages=c \
    --disable-multilib --disable-nls --disable-libssp --disable-libquadmath --disable-libgomp \
    --disable-libstdc++ --without-headers
make -j$(nproc) all-gcc && make install-gcc && cd ..     # no libgcc: Makefile.gnu links gnu-compat/libgcc_shim.c

$PREFIX/bin/fr30-elf-gcc --version    # GCC 17 (experimental)
$PREFIX/bin/fr30-elf-as --version     # GNU assembler 2.47.50
```

Both repos follow upstream development snapshots, so a clean clone needs no other patches. To
update later: `git pull` in each source tree, then re-run `make && make install` in its build
directory (binutils first).

---

## Build the QEMU FRN emulator

The emulator is a separate companion repo, [Penth4x/qemu](https://github.com/Penth4x/qemu)
(branch `frn-publish`): a QEMU fork adding the `frn` target (Fujitsu FR CPU) and the `k10d` machine
(this camera's SoC, display, SD, companion-CPU link).

```sh
git clone -b frn-publish https://github.com/Penth4x/qemu.git qemu-frn
cd qemu-frn
mkdir build && cd build
../configure --target-list=frn-softmmu --disable-werror --disable-docs
ninja                      # or: make -j$(nproc)
# -> build/qemu-system-frn
```

Boot the original firmware to sanity-check the emulator:

```sh
./build/qemu-system-frn -machine k10d -bios /path/to/FWDC162B.BIN -display none -serial stdio
```

The machine honours a set of `FRN_*` trace/control env vars used by the diff tooling below —
most importantly `FRN_FT=<fifo-or-file>`, which emits a function-trace stream.

---

## Build the firmware

```sh
export FR30_TOOLCHAIN=$HOME/fr30-toolchain        # the prefix from "Build the toolchain"
export STOCK_BIN=/path/to/FWDC162B.BIN
make -f Makefile.gnu -j$(nproc) inplace
# -> gnu-out/candidate_inplace.BIN   flashable image
#    gnu-out/candidate_inplace.map   function map for codiff
#    gnu-out/inplace.elf, ip.map     the linked image
```

- `Makefile.gnu` compiles every `cpu/src/**/*.c` with `fr30-elf-gcc` (C89, `-std=gnu89`, `-Os`:
  the code has to fit the original's 2 MiB code budget), converts `cpu/gen/*.asm` from FASM to GNU as
  syntax (`scripts/fasm2gas.py`), and links with `fr30-elf-ld --relax`. Builds are incremental, with
  header dependencies tracked.
- `inplace` puts every function back at its own address in the original flash layout, keeps the
  original boot block, and checks that the cross-module ABI sits at the original addresses
  (`scripts/check_abi_pins.py`) and that the flasher code is safe (`scripts/check_flasher_stores.py`)
  before packing the image. If any object failed to compile, no image is produced.
- `cpu/gen/{crt0,vtables,syms,syscall_traps}.asm` are committed symbolic non-code artifacts:
  the reset/boot stub, the C++ vtables, the data-symbol address map, and the REALOS syscall
  trampolines. No build database is required.
- `make -f Makefile.gnu all` builds only the relocated link (`gnu-out/firmware_gnu.elf`);
  `make -f Makefile.gnu check-self-add` fails if the old FR30 backend miscompile pattern appears.

Boot it:

```sh
./qemu-frn/build/qemu-system-frn -machine k10d -bios gnu-out/candidate_inplace.BIN -display none -serial stdio
```

---

## PentH4X custom frontend (`custom/lvgl-lua-poc`)

This branch strips the legacy 2006 C++ GUI (`002..096`, `149`, `198`, `199`), PictBridge/DPS XML
(`245..250`, `287`), factory calibration jigs, and USB PTP pipe (~3,803 files) while keeping the
reconstructed REALOS kernel, camera HAL, SD/FAT filesystem, companion CPUCOM link, and Milbeaut M-4
ISP drivers — freeing ~4.6 MB of NOR flash for a modern **LVGL 9.2.2 + PUC Lua 5.4.7** camera OS.

### What it adds over stock

- **Dual-layer 2.5" DSLR UI (LVGL 9 + Lua 5.4):** high-contrast shooting HUD, 7-card Fn Compass
  (`U+L` M42 Lens Picker, `U+R` Film Stock Picker, `D+L` Crop & Anamorphic Desqueeze), live
  histogram, playback review, and interactive move/resize crop overlay.
- **3-column Film Picker & 55 film stocks:** 51 calibrated MIT `t3mujinpack` film stocks compiled
  into pure `.rodata` (`custom/k10d_rom_t3mujinpack.inc`, 8-pass Dual-RESCON KAN + B&W filters)
  plus `.K10` (K10F v3 bytecode) custom recipes loaded from `C:\RECIPES\`.
- **Darktable-style on-camera Film Lab:** 10-module rack (`Film Recipe`, `Exposure & WB`,
  `Haze Removal`, `Sharpen & NR`, `Filmic Tone`, `Color Balance RGB` with Vibrance/Saturation/Brilliance
  & 1-click Basic Colorful, `Split Tone & B&W`, `Grain/Vig/Date`, `Crop & Desqueeze`, `Develop & Save`)
  with non-destructive ON/OFF module bypass, live zero-flash `BEFORE | AFTER` Split View
  (Front Dial glides wipe, Rear Dial zooms `1x -> 2x -> 3x -> 1:1`), and hardware `0x400A` 8x8 DCT
  Proto #2 high-ISO noise reduction.
- **15.5 MB mastering `q~98` 4:2:2 HW JPEG & 16 MB playback:** unlocks the full Milbeaut M-4
  `0x40030000` bitstream ceiling via zero-copy 16-byte DMA-aligned in-place EXIF 2.3 APP1 prepending.
- **Full-resolution horizontal anamorphic desqueeze (up to `7744x2592` / `20.1 MP`):** preserves
  100% of the 2592 px vertical sensor height using 2-half `C¹` Catmull-Rom luma + linear chroma
  upscaling (2-pixel center guard), hardware Milbeaut M-4 `DRI` (`0x40030005..06`) encoding per half,
  324-row MCU interleaving streamed to SD, and an embedded `640 px` EXIF IFD1 preview for instant
  64 KB fast-path on-camera playback.
- **M42 manual lens database & optical matte-screen compensation:** per-lens focal length, max
  aperture, EXIF 2.3 `LensModel` / `LensSpecification` / `MaxApertureValue`, and calibrated EV
  compensation for fast manual glass on the K10D focusing screen.
- **USB 2.0 CDC-ACM REPL & Mass Storage:** dedicated REALOS USB task exposing a live Lua 5.4
  console, lock-free `!info` / `!diag` telemetry, SD file upload/download, and dynamic switch to
  USB Mass Storage (`!mode msc`) via `custom/k10d_usb_ctl.py`.

### Build the frontend image

Uses the same `FR30_TOOLCHAIN` and `STOCK_BIN` as the stock GNU build above, plus Python 3 and a
host C compiler (used automatically to build `custom-out/luac_fr30`, a tiny 32-bit big-endian Lua
5.4 bytecode cross-compiler from `third_party/lua/` + `custom/luac_fr30.c`):

```sh
export FR30_TOOLCHAIN=$HOME/fr30-toolchain
export STOCK_BIN=/path/to/FWDC162B.BIN
python3 custom/build_custom.py
# -> custom-out/k10d_custom_lvgl_lua.BIN   8,650,752 B flashable FWDC162B.BIN image (Ver. 1.90)
#    custom-out/k10d_custom_lvgl_lua.map   symbol map
#    custom-out/firmware_custom.elf        linked ELF
```

`custom/build_custom.py` compiles the kept core C modules, `custom/*.c`, `third_party/lua/*.c`
(PUC Lua 5.4.7), and `third_party/lvgl/src/**/*.c` (LVGL 9.2.2), precompiles `custom/lua/*.lua`
into stripped 32-bit BE bytecode, links with `--gc-sections --relax`, and enforces safety gates
before emitting the image:

- `0` writable `.data` sections in NOR ROM (`0x10xxxxxx`)
- Custom `.bss` strictly outside all 7 REALOS pools (`0x80080000..`)
- Stock boot block (`0x100F0000..0x100FFFFF`) and companion MCU image (`0x800000..0x83FFFF`)
  preserved byte-for-byte; 32-bit big-endian ROM wordsum stamped to `0x00000000`.

Boot and interact with the frontend in `qemu-system-frn`:

```sh
FRN_USB_SOCK=/tmp/k10d_usb.sock FRN_SD=/path/to/sd.img FRN_COMPANION=1 FRN_CAP_MODEL=1 \
  ./qemu-frn/build/qemu-system-frn -M k10d -bios custom-out/k10d_custom_lvgl_lua.BIN

# In another terminal (live Lua REPL, file transfer, diagnostics):
python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock info
python3 custom/k10d_usb_ctl.py --sock /tmp/k10d_usb.sock repl
```

### Load and flash on a physical K10D

> **No external unlock tool or boot-block step is required before flashing.**
> Stock Pentax K10D v1.00–v1.31 does **not** verify cryptographic signatures. Its stock
> `MENU + Power` updater checks file size (`8,650,752 B`), model ID, 32-bit big-endian ROM
> wordsum (`0x00000000`), and `current_version <= incoming_version`. Because
> `custom/build_custom.py` stamps the image as **Ver. 1.90** (`0x015A0000`) with a valid wordsum,
> PentH4X flashes **directly onto a completely stock K10D** (v1.00–v1.31, or community 1.35
> builds) using the standard Pentax `MENU + Power` update procedure.
>
> Once PentH4X is running, its own `MENU + Power` updater removes the version downgrade guard
> (while keeping model ID, size, and 32-bit checksum checks intact), so you can freely re-flash
> any PentH4X build or downgrade back to Stock `1.31` `FWDC162B.BIN` anytime — even without
> touching the boot block.

#### First-time install (directly from Stock v1.00–v1.31)

1. **Stage `FWDC162B.BIN` on a FAT16/FAT32 SD/SDHC card** with a charged D-LI50 battery (or AC adapter):
   - Copy `custom-out/k10d_custom_lvgl_lua.BIN` to the SD card root as `FWDC162B.BIN` (and
     optionally `.K10` film recipes into `RECIPES/`).
   - Optionally verify the image offline first with
     `python3 scripts/fw_verify.py custom-out/k10d_custom_lvgl_lua.BIN`.
2. **Flash via `MENU + Power`:** Hold **`MENU`** while turning power **ON** →
   `PROGRAM UPDATE` → **`UP`** (`YES`) → **`OK`** → wait for `COMPLETE` (~15 s) → power **OFF**
   and remove or rename `FWDC162B.BIN` on the SD card (plain power ON ignores `FWDC162B.BIN`).
3. **Optional (recommended for firmware development) — install the Rev 10 Hardened Rescue Bootloader:**
   - Standard `MENU + Power` updates never touch the 64 KB boot block (`0x100F0000..0x100FFFFF`),
     factory per-body sensor calibration (`0x107E0000`), or the companion metering CPU.
   - However, on the stock boot block, the built-in raw-SD recovery loader only runs if internal
     service straps are shorted — so a broken custom C build that crashes before `MENU + Power`
     cannot be recovered from SD alone.
   - To add strap-free SD unbricking, open **`MENU` → `Set-up` → `Bootloader Unlock`** after
     booting PentH4X (requires charged battery + writable SD card). It verifies your live factory
     boot sector (`0x100F0000`) against the known Stock 1.00–1.31 SHA-256, backs it up to
     `C:\BOOTBLK.BIN`, live-flashes only that single 64 KB sector (~0.4 s, no reboot required),
     and verifies SHA-256 readback.
   - With Rev 10 active, inserting a ≤2 GB SDSC recovery card containing the raw 8 MiB main ROM
     image (`head -c 8388608 FWDC162B.BIN | dd of=/dev/<card> bs=512`, see `docs/recovery.md`)
     automatically restores main firmware directly from reset — no teardown or JTAG needed.
   - The same menu item offers **Re-Lock** at any time to restore the exact factory `1.31` boot
     sector. Keep a copy of `C:\BOOTBLK.BIN` and a known-good Stock `1.31` `FWDC162B.BIN`.

#### Subsequent updates (once PentH4X is running)

- Either copy the new `k10d_custom_lvgl_lua.BIN` (or Stock `1.31` `FWDC162B.BIN`) to the SD card
  root as `FWDC162B.BIN`, **or** push and verify it directly over USB CDC-ACM without pulling the
  SD card:
  ```sh
  python3 custom/k10d_usb_ctl.py --port /dev/ttyACM0 upload custom-out/k10d_custom_lvgl_lua.BIN 'C:\FWDC162B.BIN'
  python3 custom/k10d_usb_ctl.py --port /dev/ttyACM0 pull 'C:\FWDC162B.BIN' /tmp/verify.BIN
  sha256sum custom-out/k10d_custom_lvgl_lua.BIN /tmp/verify.BIN   # must match bit-for-bit
  ```
- Hold **`MENU` + Power ON** → `UP` (`YES`) → `OK` → wait for `COMPLETE` (~15 s).
- **Safe Mode:** Holding **`GREEN`** while powering ON skips any SD `C:\LUA\MENU.LUA` /
  `C:\PENTH4X\BOOT.LUA` scripts and boots straight into the built-in ROM UI.

### Third-party components

| path | upstream | license |
|------|----------|---------|
| `third_party/lua/` | PUC Lua 5.4.7 (`Lua.org, PUC-Rio`) | MIT (see notice in `third_party/lua/lua.h`) |
| `third_party/lvgl/` | LVGL 9.2.2 (`lvgl/lvgl`) | MIT |
| `custom/k10d_rom_t3mujinpack.inc` | Calibrated film tables derived from `t3mujinpack` | MIT |

---

## Diff against the original (`codiff`)

`scripts/codiff.sh` is the core verification loop. It **co-runs** the original (the oracle) and
your rebuilt candidate in `qemu-system-frn`, reduces each instruction trace to its
**function-entry sequence** (original VAs), realign-diffs the two, and prints every divergence
hunk — *"the original went A→B→C here, the candidate went A→C."* The first hunk is the first
place your firmware behaves differently.

```sh
QEMU=/path/to/qemu-system-frn FW131=/path/to/FWDC162B.BIN bash scripts/codiff.sh
```

A hunk looks like:

```
=== divergence @ stock[316] cand[316] ===
  prefix: 0x10459b70 mempool_get_block
  STOCK-only (5): 0x1000d268 rtos_dispatch_entry | ... | 0x10010138 kernel_alloc_pool_block
  CAND-only  (2): 0x10010138 kernel_alloc_pool_block | ...
```

i.e. after `mempool_get_block`, the original entered `rtos_dispatch_entry` (then the routine)
but the candidate called the routine directly — a behaviour bug to fix in the C.

Options:

- `WALL=<sec>` — wall-clock budget per emulator (default 150). **Traces are bounded by time,
  never by instruction count** (the interesting code is deep in the boot).
- `REGS=1` — also capture `r4`–`r7` at each entry and diff *arguments*: finds the first call made
  with the **wrong values** even when the call *sequence* still matches (the second divergence
  class, after control-flow).
- `RE=/path/to/k10d-re` — location of the sibling analysis checkout that supplies the symbol
  oracle (`fnseq.py` + the Ghidra symbol DB) used only to *name* the functions in the hunks; the
  diff itself is derived from this repo's candidate and its map (`gnu-out/candidate_inplace.{BIN,map}`;
  override with `CAND=` / `MAP=`).

For a quick, oracle-free check, `scripts/boot_diff.sh` reports the first *executed-PC* divergence
instead (no symbol DB needed).

### The iterate loop

```
edit cpu/src/<module>/<fn>.c
  → make -f Makefile.gnu inplace     # recompiles only what changed, relinks, packs
  → bash scripts/codiff.sh           # first divergence hunk
  → fix the function the hunk names
  → repeat until codiff is clean
  → commit
```

---

## Repo layout

| path | what |
|------|------|
| `cpu/src/<module>/*.c` | main-CPU functions, one per file, grouped by recovered module |
| `cpu/include/` | shared headers (`structs.h`, `funcs.h`, `globals.h`, `frv_intrinsics.h`, C89 shims) |
| `cpu/gen/*.asm` | committed symbolic non-code (crt0, vtables, data symbols, syscall trampolines) |
| `Makefile.gnu`, `k10d-gnu.lk` | GNU build: compile → assemble → link → pack the candidate image |
| `scripts/codiff.sh` | function-entry behavioural diff vs the original |
| `scripts/boot_diff.sh` | quick executed-PC diff (no symbol DB) |
| `scripts/gen_syscall_traps.py` + `*.tsv` | regenerate the REALOS `int #0x40` trampolines + call-site rewrites |
| `scripts/overlay_fr.py` | overlay recompiled code onto the original to make the flashable image |
| `scripts/fw_verify.py` | offline check of an image against the 1.31 updater's rules (size, model, markers, sums, version); `--ref` diff flags protected regions |
| `scripts/dump_image_tables.py` | extract the capture tone curves / colour matrices from your `FWDC162B.BIN` |
| `docs/firmware-notes.md` | analysis notes: updater + boot block, MODSET / debug menu, switch record, release handshake, image pipeline, `0xC0000` AF assist |
| `companion/` | companion-CPU firmware source (build WIP) |
| `custom/` | PentH4X frontend C runtime (LVGL/Lua bridge, HW capture/JPEG/DRI desqueeze, Film Lab ISP, USB CDC/MSC), `custom/lua/*.lua`, `build_custom.py`, and `k10d_usb_ctl.py` |
| `third_party/` | vendored PUC Lua 5.4.7 (`lua/`) and LVGL 9.2.2 (`lvgl/`) |

## Firmware is not included

Derived analysis only; the original firmware binary is not distributed here. You supply your own
`FWDC162B.BIN`.

## License

MIT — see [LICENSE](LICENSE). Vendored components under `third_party/` (PUC Lua 5.4.7, LVGL 9.2.2)
and calibrated `t3mujinpack` film tables retain their own respective licenses.

## Companion repos

| repo | what |
|------|------|
| [Penth4x/qemu](https://github.com/Penth4x/qemu) (branch `frn-publish`) | QEMU with the `frn` CPU and the `k10d` machine — boots and traces the firmware |
| [Penth4x/gcc](https://github.com/Penth4x/gcc) (branch `fr60`) | GCC with FR30 backend fixes and FR60 tuning, for the GNU build |
| [Penth4x/binutils-gdb](https://github.com/Penth4x/binutils-gdb) (branch `fr60-relax`) | binutils with FR30 linker relaxation and an assembler fix, for the GNU build |
| [Penth4x/fujitsu-dev](https://github.com/Penth4x/fujitsu-dev) | Fujitsu Softune installers (historical; Softune is no longer used to build) |
| [Penth4x/k10d-ghidra](https://github.com/Penth4x/k10d-ghidra) | the Ghidra project this C was decompiled from |
| [Penth4x/ghidra_fujitsu_fr](https://github.com/Penth4x/ghidra_fujitsu_fr) | Ghidra processor module for the Fujitsu FR |
