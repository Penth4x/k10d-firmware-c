# GNU_EVAL — GCC (fr30-elf-gcc 17.0.0) vs fcc candidate, main firmware

Executor: Glimmer (glm53-4), on branch `gnu-eval`, worktree `/home/memorai/k10d-gnu`.
Protocol (Andrew via Ferro, 13:04/13:25): goal is behavioral parity — scenarios that pass
with fcc must pass with GCC. GCC-side work only; **no fcc builds in this worktree**.
Fixes land on `gnu-eval` with per-commit C-file lists; Ferro pulls batches and runs
incremental fcc rebuilds of touched files in his checkout. Never push, never touch master,
never pkill, no real-camera flashing.

## 1. Setup

```
cd /home/memorai/k10d-firmware-c && git worktree add /home/memorai/k10d-gnu -b gnu-eval HEAD
```
(worktree created from master HEAD = 6ea2c0b8; 18,200 files checked out)

## 2. Build 1 (make -f Makefile.gnu -j8 all) — FAILED

Summary:
```
C objects:   0 / 16154
Gen objects: 129 / 130
C failures:  16154
Gen failures:1
BUILD FAILED: 16155 object(s) did not compile; not linking
make: *** [Makefile.gnu:65: gnu-out/firmware_gnu.elf] Error 1
```
Representative verbatim error (identical class across all 16,154 C files):
```
cpu/include/funcs.h:13093:10: fatal error: stdlib.h: No such file or directory
 #include <stdlib.h>
```
Single gen failure:
```
ASM FAIL cpu/gen/lib911_thunks.asm
gnu-out/genobj//lib911_thunks.s:11: Error: unknown pseudo-op: `.program'
```

## 3. Root cause (both failures share one origin: commit 3583ef12, "Link Softune's lib911")

`3583ef12` removed the 35 decompiled runtime C bodies (~2,598 lines:
`parse_signed_decimal_token.c`, `unsigned_divide.c`, string/memory bodies, soft-float)
and routed the runtime to Softune's **lib911** — the library stock itself carries at
`0x105441f2..0x10545fxx` (`scripts/data/lib911_in_stock.tsv`). It updated the fcc lane
only:

- **stdlib.h**: funcs.h:13093 gained `#include <stdlib.h>` (macros `parse_signed_decimal_token`
  → `atoi`, `allocate_buffer_with_status` → `strtol`, `compare_byte_arrays` → `memcmp`, …).
  fcc's include set has stdlib.h; the GNU include set (`gnu-compat/include/`) never got one
  → every C file fatal-errors at include time.
- **lib911_thunks.asm**: Softune syntax (`.program`, `.IMPORT`, `.EXPORT`) — GNU as rejects
  the pseudo-ops → the only gen failure.

Reference state: `/home/memorai/k10d-firmware-gnu` (last working GNU repo, pre-3583ef12)
has neither the stdlib include nor the thunks — confirming the regression source.

## 4. Fixes (builds 2-3)

**No cpu/ C files touched.** All fixes are GNU-lane additions; the fcc build sees none of them.

| Fix | File | Effect |
|-----|------|--------|
| F1 | `gnu-compat/include/stdlib.h` (new) | declares `atoi`, `strtol` — satisfies funcs.h:13093 (16,154-file mass failure → 0 C failures) |
| F2 | `gnu-compat/runtime/` (new, 35 files) | the decompiled stock runtime bodies restored from `3583ef12^` (commit 3583ef12 deleted them from cpu/src when it linked Softune's lib911 into the fcc build): string/memory/conversion/soft-float/`sprintf`/`sscanf` — GNU-side code, same provenance fcc links |
| F3 | `gnu-compat/cnames.c` (new) | 12 C-name shims for the funcs.h lib911 macros (`atoi`→`parse_signed_decimal_token`, `memcmp`→`compare_byte_arrays`, `memcpy`→`memcpy_bytes`, `memset`→`fill_byte_array`, `strcat/strcmp/strcpy/strlen/strncat/strncmp/strstr/strtol` → restored bodies) |
| F4 | `Makefile.gnu` | builds F2/F3; excludes Softune-only `cpu/gen/lib911_thunks.asm` from GEN; drops `libc_shim.o` from the link (superseded by the restored bodies) |
| F5 | `gnu-compat/include/string.h` | added `strstr` declaration (funcs.h macro `find_common_string_prefix` → `strstr`) |

**No stock-address thunks** (Andrew/Ferro veto, 13:26): the GNU candidate must not execute
stock bytes. The runtime is GNU-side restored C — the same decompiled code fcc links, so
the only GNU-vs-fcc difference stays the compiler.

Build 2 summary (stdlib fix only): 16,154/16,154 C objects clean, 1 stale gen FAIL marker.
Build 3 (runtime restore + cnames): all 16,154 C + 129 gen + runtime compiled; link failed
on .text overflow.

**Build 4's "success" was a false pass — reverted.** Flag changes don't invalidate object
timestamps, so a `--gc-sections` link ran over stale build-3 objects and "Linked OK" with
.text=28KB: GC kept only the entry-static call graph. The camera's 16k functions are
dispatch-table (vtable) driven — data-reachable, invisible to GC — so the GC'd candidate
would boot as a GNU entry chain + 2MB of untouched stock code: scenarios would "pass"
because stock is stock. Two lessons recorded: (1) `--gc-sections` is forbidden for this
link (hybrid candidate, violates the veto); (2) Makefile flag changes require an explicit
`rm -rf gnu-out/obj` — make's timestamp model doesn't catch them.

**Build 5 (current)**: `-Os` replaces `-O2` (GNU-lane flag per the brief) — GNU .text
exceeded the 2MiB code budget (0x10840000..SYSTRAP@0x10a40000) by 6,223B; size-opt
closes it. Full forced rebuild in flight (objects purged).

## 5. Candidate binaries

| Candidate | Path | md5 |
|-----------|------|-----|
| stock     | `/home/memorai/k10d-re/FWDC162B.BIN` | (pending) |
| fcc       | `/home/memorai/k10d-firmware-c/cpu/out/candidate_FWDC162B.BIN` | (pending) |
| gcc       | (overlay step, `scripts/gnu_overlay_fixed.py`) | (pending) |

## 6. Scenarios

(divergence_harness.py `run_scenario()`, per-scenario `#env` lines; results pending build 2)

| Scenario | stock | fcc | gcc | First gcc-vs-fcc divergence |
|----------|-------|-----|-----|------------------------------|
| first_boot | — | — | — | — |
| capture | — | — | — | — |
| playback | — | — | — | — |
| user_update | — | — | — | — |

## 7. Divergence/fix log

(One row per divergence: function, evidence, fix commit, C files touched, fcc verdict from Ferro)
