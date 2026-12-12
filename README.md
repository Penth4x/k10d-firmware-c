# K10D firmware, in C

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

1. **SOFTUNE FR toolchain** — Fujitsu's FR starter pack, from
   [Penth4x/fujitsu-dev](https://github.com/Penth4x/fujitsu-dev) (`FRSTAPACK*.exe`). Install it under
   `wine`; the result is a directory containing `BIN/fcc911s.exe`, `FASM911S.EXE`, `FLNK911S.EXE`,
   `F2MS.EXE`. The scripts run these under `wine` for you. Point `SOFTUNE` at it.
2. **The original firmware** `FWDC162B.BIN` (v1.31). The build harvests every **non-code** byte
   (rodata / data / jump tables) from it and overlays only the recompiled **code**; the original
   binary is *not* distributed in this repo. Point `FW131` at your own copy.
3. **`qemu-system-frn`** — the QEMU FRN machine target, to boot and diff, from
   [Penth4x/qemu](https://github.com/Penth4x/qemu) branch `frn-publish`. Build it as below.
4. *(optional, for the GNU build)* **`fr30-elf` GCC + binutils** — GCC from
   [Penth4x/gcc](https://github.com/Penth4x/gcc) branch `fr30-earlyclobber-fix` (upstream plus fixes to the
   FR30 backend), binutils
   from upstream. See [GNU build](#gnu-build-optional).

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
SOFTUNE=/path/to/softune FW131=/path/to/FWDC162B.BIN bash cpu/build.sh
# -> cpu/out/firmware.abs           (linked image)
#    cpu/out/candidate_FWDC162B.BIN (flashable image: recompiled code overlaid on the original)
```

- Each `cpu/src/**/*.c` is compiled independently (`-O1`, the flag that best reproduces the
  original codegen) and assembled to `cpu/out/obj/`. The compile is **incremental** — only files
  newer than their `.obj` recompile, so an edit-rebuild cycle touches just the changed functions.
- `cpu/gen/{crt0,vtables,syms,syscall_traps}.asm` are committed symbolic non-code artifacts:
  the reset/boot stub, the C++ vtables, the data-symbol address map, and the REALOS syscall
  trampolines. No build database is required.
- Heavy parallel `wine` is flaky under load (a compile exits 0 but drops its `.obj`); `build.sh`
  retries missing objects at low parallelism and **aborts before linking** if the object set is
  incomplete, rather than emitting a confusing flood of unresolved-symbol errors.

---

## GNU build (optional)

The same sources also build with GCC, without Softune: `Makefile.gnu` compiles every C file with
`fr30-elf-gcc` (C89, `-std=gnu89`), converts `cpu/gen/*.asm` from FASM to GNU as syntax
(`scripts/fasm2gas.py`), links with `fr30-elf-ld` and `k10d-gnu.lk`, and overlays the result onto the
original like the fcc build.

The toolchain: GCC from [Penth4x/gcc](https://github.com/Penth4x/gcc) branch `fr30-earlyclobber-fix`, which carries fixes to the
upstream FR30 backend (`*addsi_for_reload` constraints; without them GCC miscompiles code this
firmware needs — `toolchain/gcc-repros/` holds the reproducers), and upstream binutils.

```sh
# binutils (upstream)
git clone https://sourceware.org/git/binutils-gdb.git binutils-src
mkdir binutils-build && cd binutils-build
../binutils-src/configure --target=fr30-elf --prefix=$HOME/fr30-toolchain --disable-nls --disable-werror
make -j$(nproc) && make install && cd ..

# gcc (Penth4x fork)
git clone -b fr30-earlyclobber-fix https://github.com/Penth4x/gcc.git gcc-src
mkdir gcc-build && cd gcc-build
../gcc-src/configure --target=fr30-elf --prefix=$HOME/fr30-toolchain --enable-languages=c \
    --disable-multilib --disable-nls --disable-libssp --disable-libquadmath --disable-libgomp \
    --disable-libstdc++ --without-headers
make -j$(nproc) all-gcc && make install-gcc && cd ..
```

Then, from this repo:

```sh
export FR30_TOOLCHAIN=$HOME/fr30-toolchain        # default: /home/memorai/fr30-toolchain
make -f Makefile.gnu -j8 all                      # -> gnu-out/firmware_gnu.elf
make -f Makefile.gnu check-self-add               # fails if the FR30 backend bug pattern is present
FW131=/path/to/FWDC162B.BIN bash scripts/gnu_pipeline.sh   # build -> overlay -> trace in qemu-frn
```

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
  diff itself is derived from this repo's candidate and `cpu/out/firmware.map`.

For a quick, oracle-free check, `scripts/boot_diff.sh` reports the first *executed-PC* divergence
instead (no symbol DB needed).

### The iterate loop

```
edit cpu/src/<module>/<fn>.c
  → bash cpu/build.sh                 # recompiles only what changed, relinks, overlays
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
| `cpu/build.sh` | compile → assemble → link → overlay into a candidate image |
| `scripts/codiff.sh` | function-entry behavioural diff vs the original |
| `scripts/boot_diff.sh` | quick executed-PC diff (no symbol DB) |
| `scripts/gen_syscall_traps.py` + `*.tsv` | regenerate the REALOS `int #0x40` trampolines + call-site rewrites |
| `scripts/overlay_fr.py` | overlay recompiled code onto the original to make the flashable image |
| `scripts/fw_verify.py` | offline check of an image against the 1.31 updater's rules (size, model, markers, sums, version); `--ref` diff flags protected regions |
| `scripts/dump_image_tables.py` | extract the capture tone curves / colour matrices from your `FWDC162B.BIN` |
| `docs/firmware-notes.md` | analysis notes: updater + boot block, MODSET / debug menu, switch record, release handshake, image pipeline, `0xC0000` AF assist |
| `companion/` | companion-CPU firmware source (build WIP) |

## Firmware is not included

Derived analysis only; the original firmware binary is not distributed here. You supply your own
`FWDC162B.BIN`.

## Companion repos

| repo | what |
|------|------|
| [Penth4x/qemu](https://github.com/Penth4x/qemu) (branch `frn-publish`) | QEMU with the `frn` CPU and the `k10d` machine — boots and traces the firmware |
| [Penth4x/gcc](https://github.com/Penth4x/gcc) (branch `fr30-earlyclobber-fix`) | GCC with FR30 backend fixes, for the GNU build |
| [Penth4x/fujitsu-dev](https://github.com/Penth4x/fujitsu-dev) | Fujitsu Softune installers (the FR starter pack provides `fcc911s` / `fasm911s` / `flnk911s` / `f2ms`) |
| [Penth4x/k10d-ghidra](https://github.com/Penth4x/k10d-ghidra) | the Ghidra project this C was decompiled from |
| [Penth4x/ghidra_fujitsu_fr](https://github.com/Penth4x/ghidra_fujitsu_fr) | Ghidra processor module for the Fujitsu FR |
