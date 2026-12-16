# K10D firmware-c — Firmware-Fixing Methodology

The goal is a **faithful recompile**: the candidate (`cpu/out/candidate_FWDC162B.BIN`, built from
`cpu/src` by `cpu/build.sh`) must behave like the original `FWDC162B.BIN` (v1.31). **Stock is the
oracle.** Every bug is a point where the candidate's behaviour diverges from stock. The job is to find
the *first* divergence, work out which decompiler or toolchain artefact caused it, and fix that
**class** everywhere — at the source, with a tool, checked against stock. Never mask a symptom.

The end product is maintainable C. Until it is faithful the source stays in fcc's dialect (C89);
modernising (C11 etc.) comes after fidelity, not before.

Bug classes with worked examples: `BESTIARY.md`. FR CPU notes: `docs/FR_ARCHITECTURE.md`.

---

## 1. Where everything lives

| Repo / path | What | Used for |
|---|---|---|
| `k10d-firmware-c` (this repo, `master`) | decompiled C (`cpu/src`), harvested asm (`cpu/gen`), headers (`cpu/include`), build (`cpu/build.sh`), **all trace / scenario / fixer tools** (`scripts/`) | everything below |
| `qemu-frn` (branch `frn-publish`) | the K10D emulator: `FRN_ETRACE` effect trace, `FRN_INPUT` state-triggered input, `[BADPC]` wild-jump detector — see `docs/frn-k10d-debugging.md` there | running stock and candidate |
| `k10d-re` (branch `ferro/harness2`) | the decompile pipeline (`harness2/`: Ghidra catalog `catalog.sqlite`, emit/cleanup tools), the stock image `FWDC162B.BIN`, the Softune toolchain (`softune/`), reference traces (`traces/`) | regenerating source; the catalog's function table is exported for the trace tools as `scripts/data/stock_functions.tsv` |
| `k10d-ghidra-project` | the canonical Ghidra project | names, types, re-decompilation |
| `gcc-src` (build dir `gcc-fr30-build`, install `fr30-toolchain`) | the fr30 gcc port; branch `fr60` (formerly `fr30-earlyclobber-fix`) holds the fr30 backend fixes, including `*addsi_for_reload` | the GNU build |
| `k10d-firmware-gnu` | the GNU (gcc) build of the same source (`Makefile.gnu`, overlay scripts) | second compiler: exposes fcc-only coincidences (§7) |

Environment for `cpu/build.sh`: `SOFTUNE=/home/memorai/k10d-re/softune FW131=/home/memorai/k10d-re/FWDC162B.BIN`.
Emulator: `/home/memorai/qemu-frn/build/qemu-system-frn -machine k10d -bios <image> -display none -serial null -monitor none`.

The trace tools in `scripts/` are self-contained: `etr.py` (decoder / differ), `c_args.py`
(argument splitting), `frdis.py` (stock disassembler), `k10d_headers.py` (the `@k10d NAME @ 0xVA`
header every source file carries — the stock address of each function). The full Ghidra catalog
database (242 MB, mostly pipeline run logs and old instruction-trace tables) is only needed by the
older pipeline tools (`asmdiff.py`, `covdiff.py`, `function_cleanup.py`, `strip_spills.py`,
`catalog_check.py`, `gen_boot_priority.py`, `frdis_roundtrip.py`); `etr.py` can use it instead of the
exported table via `ETR_CATALOG=`.

---

## 2. The instruments

### 2.1 Effect traces (`FRN_ETRACE`) and the differ (`scripts/etr.py`)

An instruction trace is useless across two compilers. The effect trace records only what the program
*does*: loads and stores (address, width, value), every CALL with r4–r7 on arrival (so `call:d`
delay-slot arguments are included), every RET with r4, IRQ entry / RETI, `int` traps, and the RTOS
current-task variable (0x6a003758), so effects are split per **context** (`t0..t42`, `irqNN`, `boot`).

```bash
FRN_ETRACE=out.etr FRN_ETRACE_MAXINSN=1200000000 qemu-system-frn -machine k10d -bios <image> -display none -serial null -monitor none
```

Stock goes idle at ~107M instructions (every task last active by 107.4M; afterwards only the idle
task and timer IRQs run), so a 1.2G window covers all of boot. Traced speed is ~5M insns/s.

`scripts/etr.py` views (stock names on both sides — candidate addresses go through the link map to
their `@k10d` stock address):

```bash
etr.py diff  stock.etr cand.etr [--ctx 6]   # per context: identical, or the first divergence with context lines
etr.py fdiff stock.etr cand.etr             # per matched call: the stores it made (frame-level effect diff)
etr.py calls trace.etr [--task t2]          # indented call/ret tree
etr.py tail  trace.etr [--n 40]             # last effects per context (stalls, crashes)
etr.py dump  trace.etr --from N --count M   # raw records, calls interleaved with stores
```

Inputs: `ETR_MAP` (candidate link map, default `cpu/out/firmware.map`), `ETR_CAND` (candidate image,
for veneer resolution), `ETR_CATALOG` (optional). **Image, map and trace must all come from one
build** — mixing builds produces fake divergences (addresses that "changed", veneers that look like
different callees).

`scripts/irq_align.py` aligns IRQ streams (early IRQ differences are often just timing: a handler
registered 7 ticks in instead of 4).

### 2.2 Reference traces (`/home/memorai/k10d-re/traces/`, not in git — regenerate as needed)

| Trace | How |
|---|---|
| `stock_1g2.etr` | stock, `FRN_ETRACE_MAXINSN=1200000000` — the boot regression reference |
| `stock_6g.etr` | stock, 6G — shows the idle steady state |
| `stock_key.etr`, `ok_stock.etr` | stock under `input_run.py`: Down / OK on the language screen |
| `disc1/2/3.etr` | stock first-boot discovery: language OK; city Right + OK; date adjust + OK to camera idle |

### 2.3 State-triggered input (`FRN_INPUT`) and scenarios (`scripts/input_run.py`)

**Never time an input by wall clock, and never by a fixed instruction count.** The recompiled
firmware runs more instructions (register spills) to reach the same point, so either way the key
lands at a *different firmware state* in stock and candidate, and the comparison is meaningless.
Inputs fire on firmware state:

```
trigger:  fn=NAME[*K]   the K-th call of a function (resolved per image: stock via the @k10d headers,
                        candidate via the link map)
          idle=N        no RTOS task switch for N instructions (settled)
          insns=N       N instructions after the previous step (hold times only)
          pc=0xADDR[*K] the same by address
          ~N suffix     deadline: the trigger must happen within N instructions or the run FAILS
action:   key=NAME (press+release)  down=NAME  up=NAME  pause (screenshot)  mark  exit
```

```bash
python3 scripts/input_run.py <image> OUTPREFIX "$(grep -v '^#' scripts/scenarios/first_boot.txt | tr -d '\n')" [--trace out.etr]
# -> OUTPREFIX_<k>.png per pause, RESULT: PASS / FAIL (exit 0 / 1)
```

`scripts/scenarios/first_boot.txt`: language screen → Down/Up → OK → Initial Setting (city Right) →
OK → Date Adjust (edit) → OK → camera idle (`run_mode_event_loop`). Stock passes all 19 steps. PASS
requires the script's final step to run: a guest crash (`[BADPC]` exits 0) is a FAIL.

Finding a screen's marker function for a new scenario step:
```bash
input_run.py FWDC162B.BIN disc '...;idle=20000000:key=ret;idle=20000000:pause' --trace disc.etr
first_calls_after.py disc.etr <ic of the key step>     # functions stock calls for the FIRST time after it
```
Pick the new screen's constructor / `get_*_screen`, or a function that only runs in reaction.

### 2.4 Other instruments

- `[BADPC]` (always on in qemu-frn): a call or jump below 0x10000000 — the null-vtable class. `FROM
  pc`, `rp`, `sp` and registers go to stderr; qemu then exits 0. `sp` in 0x87xx is the interrupt stack.
- `scripts/frdis.py VA +LEN` — stock disassembly. The header `@k10d NAME @ 0xVA` of every source file
  gives the stock address to disassemble.
- `fr30-elf-objdump -d` for the GNU ELF; the fcc candidate's addresses are in `cpu/out/firmware.map`.
- Older instruments still in the tree (`FRN_UNINIT`, `FRN_CODECHECK`, `FRN_FT` function-sequence
  traces, `asmdiff.py`, `covdiff.py`) answer narrower questions; the effect trace supersedes them for
  finding divergences.

---

## 3. The loop

1. **Build** in the background (`cpu/build.sh`, §6). Never run two builds at once; never edit sources
   while one is compiling.
2. **Regression**: 1.2G trace of the candidate. First `stock_share.py cand_1g2.etr`: the share of calls
   into stock code must stay ~0.3% (kernel paths kept by design) — a candidate running stock code
   "matches" stock trivially (a GNU image once matched in all 53 contexts while running 100% stock
   code). Then `etr.py diff stock_1g2.etr cand_1g2.etr`: all 43 task contexts identical, no `[BADPC]`.
   A fix that breaks this is wrong or incomplete.
3. **Scenario**: `input_run.py` with `first_boot.txt` — only if the build succeeded (a failed build
   leaves the old image on disk). It reports the first step that misses its deadline.
4. **Trace the failing step on both** with the same script (`--trace`), then `etr.py diff`. Find the
   **earliest** divergence across contexts — usually in the task doing the work (t2 for UI input).
   The summary lines show loops (a huge call count) and stalls (a context that stops early).
5. **Read the divergence correctly** (§4) and walk back to the function that first does something
   different. Compare its C with `frdis.py` of stock.
6. **Name the class.** Which decompiler or toolchain artefact produces this? Is it in `BESTIARY.md`?
7. **Fix the class with a tool** (§5): detector plus `--apply`, gated by stock evidence, dry run first,
   checked on the known instance, then applied tree-wide. Hand-fix only a genuinely unique site, and
   still from stock.
8. **Rebuild → regression → scenario.** The scenario must get further; regression must stay 43/43.
9. **Commit** one class per commit on `master`, authored as Andrew, no co-author trailers; the message
   carries the evidence (stock instruction, trace numbers). Never push without Andrew's sign-off.

### 3a. The loop as a harness (`scripts/divergence_harness.py`)

The local model (qwen on llama-server, `:8841`) runs steps 4–7; a deterministic driver runs the rest
and is the only judge:

```bash
python3 scripts/divergence_harness.py [--cases N] [--attempts K] [--turns T] [--commit]
```

1. The driver builds, gates (stock share, 43/43, no `[BADPC]`) and runs the scenario. On a failing step
   it traces that step on stock (cached per script) and candidate and diffs them — the CASE.
2. The model gets the case and tools: `diff_detail`, `calls`, `effects` (trace records of a call),
   `read_source`, `stock_disasm`, `candidate_asm`, `find`, `prototype`, `bestiary`, `run_fixer` (the
   class fixers, dry run or apply), `write_source` (one function file, compiled on write), `compile`,
   `uninit`, and `submit(class, summary, stock evidence)`. Its guidance is §4 and §5 of this file, the
   bestiary index and `docs/FR_ARCHITECTURE.md`, read at run time — improving these docs improves the
   harness.
3. After `submit` the driver rebuilds and re-gates: the build must succeed, the boot regression must
   hold, the scenario must get no worse, and the targeted divergence must move or disappear. Otherwise
   every edit is reverted and the verdict goes back to the model for the next attempt.
4. Accepted fixes are committed only with `--commit` (repo's configured author, the model's summary and
   stock evidence in the message). The `cpu/` tree must be clean when the harness starts. Logs and
   session transcripts: `cpu/out/harness/` — `harness.log` (driver + tool calls), `live.log` (the model's
   reasoning and tool results as they stream; `tail -f` it), `session_*.json` (full transcripts).
5. **Interruptions.** The state (case, attempt, rejection notes, every message, touched files, a
   submission) is checkpointed to `cpu/out/harness/checkpoint.json` after every turn. `--resume`
   continues the same session with its edits in place; a plain start reverts an interrupted session's
   edits (only files the checkpoint lists) and begins fresh. Model-server restarts are waited out
   without losing a turn.

When the model keeps meeting the same class, write a fixer for it and add it to the harness's `FIXERS`.

---

## 4. Reading a divergence (what is and is not a difference)

- **Dead registers.** CALL records carry r4–r7 whether or not the callee takes them. A difference in a
  register the callee does not read is noise (`kernel_sched_setup(void)` receives leftovers). `etr.py
  diff` reports an r4 difference only when the stock callee reads r4. Check the prototype and the stock
  code before chasing a register.
- **Stack addresses legitimately differ** (frame sizes differ between compilers): 0x8650 vs 0x8678 is
  not a layout bug, and stored pointers to stack differ the same way.
- **Kernel services return E_OK = 0** on success; results usually come back through an out-pointer
  (`mempool_get_block`: r6 = &out_block). r4 = 0 there is not "NULL".
- **Veneers and tail calls**: harvested asm reaches far callees through a `_vnr_*` veneer; an
  unresolved veneer looks like a different callee. `etr.py` resolves veneers from `ETR_CAND`.
- **Loops and stalls**: a huge call count in one context (725k vs 5k) is a spin loop — find what its
  exit condition reads. A context that stops early is waiting — find who should signal it (often an
  IRQ that never comes, or a flag never set).
- **The first divergence is upstream of the symptom.** The crash or stall is downstream; keep walking
  back until the first call or store that differs.
- **Status words with extra bits** (0x8008 vs 0x8000) from a register usually mean a wrong access width
  (a 32-bit read joining two 16-bit registers), not a hardware-model bug.
- **Read delay slots.** `call:d` / `bra:d` execute the next instruction before the transfer; an
  "instruction missing before the call" is often sitting in the delay slot.

Worked chains (d339; details in `BESTIARY.md`):
- *Rear key ignored*: irq31 OK → `dispatch_single_subobj` passed a pointer as r5 instead of IRQ 0xf
  (B-20) → the pending-key word `_DAT_8001053c` declared `uint8_t`, so `== 0xffff` was never true
  (B-21) → `poll_virtual_status_flag` dropped the key in r5 (B-20) → `pop_stack_frame_and_swap`
  returned an unwritten frame buffer (B-22).
- *Language OK*: `call_virtual_slot_6` dropped the event (B-20) → `wait_and_copy_status_word` spun on
  a frame word never written (B-22) → `imgp_a_start` double-stored a control register (B-23) → rescon
  status registers read as 32-bit (B-21) → an unrecovered jump table skipped the converter setup
  (B-24) → `menu_item_register` without its item id (B-20).
- *City OK*: `field_0x22 == -1` on a `uint8_t` field (B-25).

---

## 5. Writing fixers (the discipline)

- **Stock is the evidence.** Every rewrite is justified by stock code (`frdis`) or a stock trace, not by
  what the C "obviously means".
- **Gate on stock behaviour.** `check_vcall_forward.py` fixes a dropped register only when a vtable
  target *reached in a stock trace* reads it; `fix_mmio_single_store.py` only where the stock function
  stores the register exactly once.
- **Absence of evidence is not evidence.** A trace only covers what ran. Never narrow a type or remove
  behaviour because a trace did not show the wider use (the pending-key word was narrowed to a byte by a
  boot trace that never pressed a key). Collect evidence per **name**, not per address.
- **Comment-blind, always.** Scan `audit_regunset_subst.mask_comments(text)` (comments and string
  bodies blanked, offsets kept); `A.calls()` does this. A callee named in a header comment once counted
  as a call and broke call matching for ~370 sites.
- **Idempotent.** A second `--apply` changes nothing.
- **Dry run first, check the known instance, then apply.** Print what would change; read a sample.
- **Measure on a scratch copy** when the effect is uncertain (copy `scripts`, `cpu/src`, `cpu/include` to
  a temp dir, run there, count). Revert experiments that make a metric worse (recursive
  forward-widening once turned 488 placeholders into 783).
- **No new `__frv_reg_unset` placeholders** unless agreed: a placeholder is a known-wrong value. When a
  widening is unavoidable, resolve callers from stock first (`resolve_regunset.py`) and track the
  remainder as a task.
- **Validate a checker on a known answer** before trusting its count: it must flag the instance found
  by hand, and must not flag what stock also does.
- **Uninitialised reads are lost data flows.** `scripts/check_uninit.sh` compiles the tree with gcc
  `-O2 -Wuninitialized` and groups every local read before it is written (d339: 319 definite —
  `caller_r*` pass-throughs, `iStack_*` split structs / dropped stores, `extraout_r*`, `in_stack_*`,
  `stk_frame`). Each is a stock data flow the C lost; triage them against stock by class, and rerun the
  scan after large source changes.
- **Touch callers after prototype changes** — the incremental build's header dependencies are not
  complete; stale objects hide errors (E4167B) until a later rebuild exposes them.

### Tool reference (`scripts/`)

| Tool | Finds / fixes | Class |
|---|---|---|
| `etr.py`, `irq_align.py`, `first_calls_after.py` | trace decode / diff / IRQ alignment / first calls after an input | instruments |
| `input_run.py`, `scenarios/*.txt` | state-triggered input scenarios, PASS/FAIL | instruments |
| `check_vcall_forward.py [--widen] [--trace ...] [--skip NAME]` | vtable calls dropping registers a reached target reads; forwarded → parameter, set → stock value | B-20 / B-3v |
| `resolve_regunset.py` + `audit_regunset_subst.classify` | `__frv_reg_unset(N)` → stock value (LITERAL / PARAM / FIELD / GLOBAL / SUM; branch joins; context pairing) | B-3c / B-16 |
| `widths_from_trace.py TRACE [--apply] [--dump-globals F]` | struct-field and global widths from a stock trace, per name | B-12 / B-21 |
| `fix_stk_frame_alias.py` | `stk_frame` reads and copy-loop writes that are really a named frame local | B-22 |
| `fix_mmio_single_store.py` | I/O read-modify-write stored twice where stock stores once | B-23 |
| `sim_case_table.py`, hand recovery from `frdis` | unrecovered jump tables | B-24 |
| `fix_unsigned_negative_compare.py` | unsigned narrow field compared with a negative literal | B-25 |
| `check_asm_reg_preserve.py` | harvested asm relying on a C callee keeping r4–r7 | B-26 guard |
| `fix_scalar_field_index.py` | `(&p->field)[i]` (undefined behaviour) → pointer arithmetic on the object | UB hygiene |
| `fix_e4167b.py` | E4167B pointer/int argument mismatches (the compiler error is the oracle) | build |
| `fix_in_stack_params.py`, `fix_dropped_stack_args.py`, `fix_raw_call_arity.py`, `fix_reg_in_params.py`, `fix_extraout.py`, `fix_retval_forward.py` | Ghidra placeholders for stack args, raw arity, `r4_in`, `extraout_r4`, forwarded return values | B-3 family |
| `check_escaped_frame_neighbours.py --fix`, `check_alias_overflow.py`, `fix_frame_rebase.py`, `fix_stack_refs.py` | frame-layout artefacts (escaped locals, overflowing small arrays) | B-1 / B-17 / B-19 |
| `check_return_width.py`, `check_param_args_trace.py`, `check_merged_tail_constants.py` | return widths, trace-observed argument values, merged switch tails | B-10 / B-15 |

---

## 6. Build management

`cpu/build.sh` compiles incrementally (only `.c` files whose object is older than the source;
header_deps adds callers of changed symbols) but **the link always runs over all objects** and takes
minutes (8+ with the flat link; per-unit relocatables now cut that) no matter how small the edit — so
batch verified fixes into one build. A clean rebuild (object cache deleted) takes about an hour.
Launch builds in the background and read the log; the image is current only when the log ends with
`-> .../candidate_FWDC162B.BIN` and the build exited 0. Run follow-up steps only on success:

```bash
./cpu/build.sh > build.log 2>&1; rc=$?; [ $rc = 0 ] || exit 1; <regression>; <scenario>
```

**Two builds must never run at once** (they race on `cpu/out/obj` and wineserver). Before building,
check for the real tools, not just the wrappers:
```bash
ps -eo pid,args | grep -iE 'build\.sh|FASM911|FLNK911|fcc911s|F2MS|fplnks|fcpp|fasm911' | grep -viE 'winedevice|wineserver|grep'
```
Non-empty means a build (or an orphaned linker) is running: do not start another.

Stopping a build: `TaskStop` the build task, then kill **by explicit PID** every leftover wrapper
(`FASM911S.EXE` / `FLNK911S.EXE` / `F2MS` / `start.exe` / `fcc911s.exe`) **and** the real binaries they
spawn (`fplnks.exe` / `fcpp.exe` / `fasm.exe`) — killing only a wrapper orphans the real linker, and
orphaned linkers racing a new build corrupt the link. Never `pkill` / `killall`. Re-run the `ps` grep
until empty; leave `winedevice.exe` and `wineserver` alone. A link killed before the overlay phase
leaves the previous image on disk — check its mtime.

Compile errors show as `ABORT: N functions have REAL compile errors`. E4167B (argument type) after a
header change usually means stale objects were hiding a latent mismatch:
`fix_e4167b.py cpu/out/warnings.txt --apply`.

---

## 7. The GNU (gcc) build — a second oracle for the source

`k10d-firmware-gnu` builds the same `cpu/src` with fr30 gcc. fcc tolerates code whose behaviour
depends on its particular register allocation; gcc exposes it. Every GNU-only failure so far was a real
source bug that fcc happened to mask:

- **Uninitialised returns** (`return r4_value;` of an unset local, to "pass r4 through"): fcc leaves the
  caller's r4, gcc returns 0 — the kernel trap path got a null argument (B-26).
- **Harvested asm relying on a C callee preserving r4–r7** — guarded by `check_asm_reg_preserve.py`.
- **fr30 backend bug**: `*addsi_for_reload` lacked earlyclobber on its ldi:20 / ldi:32 alternatives, so
  `base + K` became `ldi K,rX; addn rX,rX` when dst == src (659 instances). Fixed in `gcc-src`
  (`"=&r,&r,&r"` — the `=` appears once, `&` per alternative). Gate: the ELF must contain no `ldi K,rX`
  immediately followed by `addn rX,rX` (byte-accurate objdump scan; `ldi:32` spans two lines).

GNU CFLAGS (a realistic firmware build in fcc's dialect): `-O2 -std=gnu89 -ffreestanding
-funsigned-char -fleading-underscore -fno-strict-aliasing -fno-delete-null-pointer-checks -fwrapv`.
For `etr.py` on a GNU trace, write the symbol map in the fcc format (`XXXXXXXX(ABS)  Addr.  TAG  _name`)
and set `ETR_MAP` / `ETR_CAND` to that build's map and image.

---

## 8. Traps that cost time (do not repeat)

- Timing inputs by wall clock or instruction count (§2.3). Every "the key doesn't work" before
  `FRN_INPUT` was unsound evidence.
- Narrowing types from a trace that never exercised the wide access (B-21's origin).
- Scanning comments as code.
- Chasing dead registers, stack-address differences, unresolved veneers, or a trace and an ELF from
  different builds.
- Reporting PASS when the emulator merely exited 0 (`[BADPC]` exits 0).
- Calling something a compiler bug from the C idiom without reading the emitted code — and the
  reverse: accepting a "miscompile" / "missing instruction" claim without reading the delay slot.
- Handing out a fix without checking its syntax (`"=&r,=&r,=&r"` is rejected; `"=&r,&r,&r"` is right)
  — a rejected fix invites a wrong workaround (`"0"` forced the bug eightfold).
- Building a story from static disassembly of a function before checking that it executes.
- Trusting a checker without validating it on a known answer and diffing stock.
- Concluding from a single snapshot near a late event; measure the whole window.
