# Fujitsu FR (FR60Lite / Milbeaut MB91683) — architecture primer

Reference for reading this camera's machine code when comparing decompiled C against the
original disassembly. FR is obscure; **every fact here is triangulated across three
independent FR implementations — our `frdis.py` decoder (which decodes the real
`FWDC162B.BIN`), the Ghidra SLEIGH spec (`k10d-re/ghidra_fujitsu_fr/data/languages/`:
`fr.sinc` semantics, `fr.cspec` ABI), and the qemu-frn emulator (the runtime oracle) —
not from recollection.** If something is not stated here, do not assume it.

## Core
- **Big-endian.** 32-bit registers `r0`–`r15`. Instructions are **16-bit** (2 bytes); a few
  carry an immediate and are 4 or 6 bytes (`ldi:20` = 4, `ldi:32` = 6).
- ROM is mapped at VA **`0x10000000`** (file offset = VA − `0x10000000`).
- Loads/stores come in three widths: **word (32-bit)** `ld`/`st`, **halfword (16-bit)**
  `lduh`/`sth`, **byte (8-bit)** `ldub`/`stb`.
- C type sizes (from `fr.cspec`): `char`=1, `short`/`wchar`=2, `int`/`long`/pointer/`float`=4,
  `long long`/`double`=8. Alignment: 1→1, 2→2, 4→4, 8→4. So an array of the wrong element
  type strides by the wrong number of bytes — see B-12 below.

## Registers with special roles
| reg | role | how you recognize it |
|-----|------|----------------------|
| `r15` | **stack pointer (SP)** | `ld @r15+,rN` (pop), `st rN,@-r15` (push), `@(r15,N)` stack slots (N scaled ×4), `addsp`, `enter`/`leave` |
| `r14` | **frame pointer (FP)** | `@(r14,disp)` frame-local access — **disp is scaled by width** (see below) |
| `r13` | **index base** for `@(r13,rj)` | `ld/lduh/ldub/st/sth/stb @(r13,rj)` — **unscaled** |
| `r12` | **call-target register (idiom, not hardwired)** | `ldi:32 #addr,r12` then `call @r12` — any reg can be a target, but the compiler uses r12 |
| `rp` | **return-address register (dedicated, not a general reg)** | `call`/`call:d` set `rp = address of the next instruction`; `ret` returns via `rp`. Linkage does not consume a general register. |
| `ps` | program status (CCR/ILM/flags) | `mov ps,rN` / `mov rN,ps`, `ld @r15+,ps` |

Calling convention (from `fr.cspec` — authoritative, not inferred):
**arguments in `r4,r5,r6,r7`** (r4 = 1st, r5 = 2nd, r6 = 3rd, r7 = 4th); further args on the
stack. **Return value in `r4`** (a 5–8-byte / 64-bit return uses the pair `r4:r5`). When you
map a call's arguments, read the arg *register*, not the textual order: a value in `r4` is the
1st argument, `r5` the 2nd, and so on.

**Register save conventions (from `fr.cspec`) — read this before claiming a "saved value":**
- **Callee-saved (preserved across a call): `r8, r9, r10, r11, r14`.** A value sitting in one
  of these across a `call` is *expected to survive* — that is the ABI, **not** evidence of a
  special "save the return value" pattern. Do not invent a data-flow finding from it.
- **Caller-saved / scratch: `r4,r5,r6,r7` (args/return) and the other low temporaries** — these
  may be clobbered by a call, so the compiler reloads them afterward if still needed.
(This is the exact trap behind the earlier `r10` false finding: `r10` was just a callee-saved
temp, correctly preserved; it was not a hidden return-value save.)

## Delay slots — the thing most easily misread
Delayed transfer instructions carry a **`:d`** suffix: `call:d`, `jmp:d`, `ret:d`, and the
delayed branch family (`bra:d`, `beq:d`, `bne:d`, … — decoder hi-nibble `0xF`; the plain,
non-delayed branches are hi-nibble `0xE`).

**ARGUMENT-READING PROCEDURE (apply this literally for EVERY call's args — most false
dropped/wrong-arg findings come from skipping it).** To find what call X receives in register
rM: start at X's **own delay slot** and scan **backward** to the most recent instruction that
writes rM; THAT write is the argument. A value placed in rM earlier is X's argument ONLY if
nothing — including X's delay slot and any intervening call's delay slot — rewrote rM since.
In particular: a `ldi #const,rM` or `mov rA,rM` in an **earlier** call's delay slot is that
earlier call's argument and is usually **dead** afterward; do NOT carry it forward as X's
argument when X's own delay slot sets rM. Verified trap:
```
call:d alloc        ; alloc(... , r6)
ldi:8 #1,r6         ; alloc's delay slot: r6 = 1  -> ALLOC's arg, dead after
...                 ; (r9 holds &pair_buf, callee-saved, survives alloc)
call:d clamp        ; clamp(r4, r5, r6)
mov r9,r6           ; clamp's OWN delay slot: r6 = r9 (= &pair_buf) -> clamp's REAL 3rd arg
```
clamp's 3rd arg is `&pair_buf` (r9), NOT `1`. Reading `r6=1` from alloc's delay slot and
reporting "C passes a pointer but asm passes 1" is a false B-3 — r6 was overwritten in clamp's
own delay slot. Always resolve each arg register at the call's own delay slot first.

**The delay slot applies to the FCC OUTPUT too, not just the original disasm.** fcc emits DELAYED
calls — `CALL20:D`, `CALL:D` — and the instruction printed immediately AFTER a `CALL*:D` is that
call's DELAY SLOT: it executes BEFORE the call and sets up that call's argument. So a `LD @R10,R5`
right after `CALL20:D _f` is `_f`'s own 2nd-argument load (`r5 = *r10`), NOT a post-call operation
and NOT the next call's setup. Verified FP: on `init_object_with_two_ids` the first
`build_mode_config_block` call's 2nd arg `*src_id_ptr` is loaded in its delay slot `LD @R10,R5`
(fcc) — the model read that `LD` as "the dereference only appears after the call, for the second
call" and fabricated a dropped-arg B-3. When you compare fcc asm to the original, resolve each
`CALL*:D`'s args at ITS delay slot on BOTH sides.

**A delay-slot `ld @p,r4` (or `ld @(..),r4`) before a `call:d` loads that call's ARGUMENT — and a
decompiled `f(*p)` captures it EXACTLY.** The deref is the argument, evaluated before the call, so
`result = f(*p); return result;` is faithful to `call:d f / ld @p,r4 (delay slot) / … / ret` (which
returns f's result in r4). Do NOT report that the C "loads `*p` AFTER the call", "clobbers the return
value", or "passes the raw pointer `p` instead of `*p`": a dereference that is syntactically a call
*argument* happens before the call regardless of where you imagine the load lands. Verified FP:
`call:d run_seq / ld @r11,r4` with C `result = run_sequential_update_steps(*record_out); return
result;` was wrongly flagged as "ld @r11,r4 after the call destroys the return" — it is the delay-slot
ARG load and the C is correct. (A real bug here would need the C to read `*p` on a SEPARATE line
AFTER the call and assign it to the return, not to pass `*p` as the argument.)

**The single instruction immediately after a delayed transfer is its DELAY SLOT, and it
executes BEFORE control transfers.** Consequences you must apply:
- A register written in the delay slot of a `call:d` **is already set when the callee runs**,
  so that value is an **argument to THAT call**, not to a later one. Do **not** conclude a
  delay-slot `ldi`/`mov` "belongs to the next call" because it is printed after the call line
  — that is backwards.
- The saved return address / fall-through is the instruction **after** the delay slot.

Example (verified): `call:d @r12` / `ldi:8 #0x64,r5` — r5 is set to 0x64 **for the function
in r12**; the decompiler rendering that call's 2nd argument as `100` is correct.

**To read a `call:d`'s arguments, look at the argument registers AS OF ITS OWN DELAY SLOT —
not at an earlier instruction.** This matters most with two delayed calls close together,
because each call's first-argument setup often lives in that call's delay slot. Worked example
(verified against the real disasm):
```
call:d @r12        ; call A
mov r9,r4          ; delay slot of A  -> A's 1st arg r4 = r9
                   ; (after A returns, r4 = A's return value, call it V)
mov r4,r5          ; r5 = V
ldi:32 #...,r12    ; load B's address
call:d @r12        ; call B
mov r10,r4         ; delay slot of B  -> B's 1st arg r4 = r10   (NOT V!)
```
So B is called with `(r4 = r10, r5 = V)`. A common mistake is to carry r4 = V forward from
`mov r4,r5` and report B's 1st arg as V — but B's delay slot `mov r10,r4` overwrites r4 with
r10 before B runs. Always trace the arg register down to, and including, the delay slot of the
exact call you are describing.

**A `mov r4,r5` sitting BETWEEN two calls is NOT "set up both args for the next call".** It
almost always parks the *previous* call's return value (r4) into r5 — i.e. the NEXT call's **2nd**
argument — while that next call's **own delay slot** supplies its **1st** argument (r4). Worked
example (verified — reading it the wrong way fabricated a false dropped-arg B-3):
```
call:d @r12        ; alloc_two_word_pair  -> returns pair-buffer in r4
ld @(r14,-12),r6   ;   (alloc's delay slot)
mov r4,r5          ; r5 = pair-buffer      -> the NEXT call's 2nd arg
ldi:32 #copy_two_shorts,r12
call:d @r12        ; copy_two_shorts_from_source(r4, r5)
mov r9,r4          ; DELAY SLOT of the copy call: r4 = r9 (= obj_ptr) -> its real 1st arg
```
So the call is `copy_two_shorts_from_source(obj_ptr, pair_buffer)`, matching a C that passes
`(obj_ptr, pair_ptr)`. Reading `mov r4,r5` as "both r4 and r5 are the alloc return" and skipping
the delay-slot `mov r9,r4` invents a bogus "object pointer never used / wrong 1st arg" finding.
The 1st arg of ANY `call:d` is whatever its delay slot leaves in r4 — check there, every time,
even when an earlier `mov r4,rN` seems to describe the arguments.

## Two-operand register ops — the DESTINATION is the RIGHTMOST operand
In FR (and in this disassembler's output) a two-register ALU/move op is written **`OP Rj, Ri`** and
computes **`Ri = Ri OP Rj`** — the **second/rightmost** register is the destination and is the one
written; the first register `Rj` is a read-only source, **unchanged**. (SLEIGH is explicit:
`:addn ta_reg_j, ta_reg_i { ta_reg_i = ta_reg_i + ta_reg_j }`.) This is the opposite of Intel
"dst, src" order. It holds for `add`/`addn`/`sub`/`subn`/`and`/`or`/`eor`/`mov`/`mul`/… .
(`mov Rj,Ri` → `Ri = Rj`; `cmp Rj,Ri` is the exception that writes **no** register — it only sets
flags; stores write memory, not a register.)

**`cmp Rj,Ri` compares `Ri` AGAINST `Rj` — it computes `Ri - Rj`** (SLEIGH:
`:cmp ta_reg_j, ta_reg_i { resultflags(ta_reg_i - ta_reg_j) }`), i.e. the SECOND/rightmost operand
is the left side of the subtraction, same primary-operand convention as the ALU ops. So after
`cmp r4,r10`, a signed `ble` branches when **`r10 <= r4`** (not `r4 <= r10`), `bgt` when `r10 > r4`,
etc. Verified FP: `cmp r4,r10 / ble` with r10=param_1, r4=max_id branches when `param_1 <= max_id`,
so the out-of-range (fall-through) case is `param_1 > max_id`, which a C `max_id < param_1` renders
CORRECTLY — reading `cmp r4,r10` as "max_id <= param_1" (reversed operands) fabricates a bogus
boundary off-by-one (B-9). Always read `cmp Rj,Ri` as `Ri ? Rj`.

**Before reporting a call drops/forwards arguments, check the callee's ARITY in funcs.h.** A
`void`/0-arg callee (e.g. `bool rtos_can_dispatch(void)`) takes NO arguments, so `mov r4,r10 /
mov r5,r11 / mov r6,r9` sitting before the call are **register SAVES** (preserving param_1/2/3 into
callee-saved r9/r10/r11 so they survive the call), NOT argument setup. Reading those saves as
"the original passes param_1..3 but the C dropped them" fabricates a false B-3. `mov rN,r{8-11,14}`
(callee-saved targets) before a call is almost always a save-for-later, not an argument.

**`mov` especially — the written register is the SECOND one; whichever register is FIRST is only
read and is left unchanged.** So `mov r4,r8` sets **r8 = r4** and leaves r4 alone (it is COPYING r4
OUT, e.g. saving it or setting up r8 as the next call's arg); `mov r8,r4` sets **r4 = r8**. A `mov`
whose *first* operand is r4 does NOT change the 1st argument — the call that follows still gets the
old r4. Worked example (verified — misreading these `mov`s as "r4 gets overwritten" fabricated THREE
false B-3 dropped-arg findings on one function):
```
st r8,@-r15        ; save caller's r8
call:d A           ; A(r4 = ctx)
mov r4,r8          ; A's delay slot: r8 = r4 (= ctx).  r4 UNCHANGED -> A really does get ctx
                   ;   (after A returns, r4 = A's return V1; r8 is still ctx, callee-saved)
mov r4,r5          ; r5 = r4 (= V1).  r4 still = V1
call:d B           ; B(...)
mov r8,r4          ; B's delay slot: r4 = r8 (= ctx) -> B's 1st arg is ctx, its 2nd (r5) is V1
```
So the calls are `A(ctx)` and `B(ctx, V1)` — exactly a C that passes `(ctx)` then `(ctx, V1)`.
Reading `mov r4,r8` / `mov r4,r5` as "r4 is overwritten" (destination-first) makes A and B look like
they get the wrong 1st arg and invents dropped-arg findings that are not real. First operand r4 =
read; second operand r4 = written.

So after **`addn r1,r12`**, it is **`r12`** that becomes `r12 + r1` — **`r1` is untouched**. A later
`@r12`/`@(r13,r12)` therefore addresses the *updated* `r12`.

Worked example (verified — this exact misread fabricated a false "vtable slot" finding):
```
ld   @r0,r12       ; r12 = *r0  = vtable base
ldi:8 #0x10,r1     ; r1  = 0x10
addn r1,r12        ; r12 = r12 + 0x10   <-- r12 updated to vtable+0x10 (NOT r1!)
lduh @r12,r4       ; r4  = *(vtable+0x10)      = entry[2].adj   (16-bit, extsh'd)
ldi:8 #0x4,r13
ld   @(r13,r12),r12; r12 = *(vtable+0x10 + 4)  = entry[2].fn
call:d @r12        ; calls vtable entry[2]
```
Reading `addn r1,r12` as "`r1 = vtable+0x10`, r12 still = vtable+0" (destination-first) makes the
loads look like `entry[0]` and invents a bogus slot-index divergence against a C that correctly uses
`[2]`. The fcc output is the tie-breaker: it loads from `vtable+0x10`/`+0x14`, i.e. the same entry[2].
Always apply `Ri = Ri OP Rj` and carry the UPDATED register forward.

## Branch conditions — `bp`/`bn` and the signed/unsigned split
`bp` branches when **NF==0**, i.e. the result is **non-negative (≥ 0, INCLUDING zero)** — it is NOT "strictly positive". `bn` branches when NF==1 (**< 0**). So a countdown `sub #1,rN; bp:d loop` runs while `rN ≥ 0`, which is exactly a C `while (-1 < i)` / `while (i >= 0)` — that is faithful, NOT an off-by-one. Do not read `bp` as `> 0`. Signed vs unsigned compares: `blt/bge/ble/bgt` are signed, `bls/bhi/bc/bnc` are unsigned; `beq/bne` test Z. Check the condition before claiming a loop-bound or off-by-one divergence.

## Addressing modes
| form | meaning | scaling |
|------|---------|---------|
| `@rj` | register indirect | — |
| `@r15+` | post-increment (pop) | — |
| `@-r15` | pre-decrement (push) | — |
| `@(r13,rj)` | base `r13` + index `rj` | **unscaled** — effective offset is the raw `rj` byte count |
| `@(r14,disp)` | frame-local, signed 8-bit disp | raw field ×width — **but this disassembler PRINTS the already-scaled byte offset** |
| `@(r15,N)` | stack slot, unsigned 4-bit N | raw field ×4 — **printed already-scaled** |

**The displacement shown for `@(r14,disp)` / `@(r15,N)` in THIS disassembler's output is already the
final BYTE offset — the ×width scaling is baked into the printed number. Do NOT multiply it again.**
So `st r5,@(r14,36)` writes to `r14 + 0x24` (36 decimal), NOT `r14 + 0x90`; if r14 was just set to a
tcb pointer (`mov r4,r14`), that is `tcb + 0x24`, matching a C `*(tcb + 0x24)`. Taking the printed
disp and multiplying by the access width a SECOND time invents false offset/field divergences
(verified: `st r5,@(r14,36)` = tcb+0x24 was misread as tcb+0x90, a bogus B-9). The raw-encoding ×width
note is about the instruction *encoding*; the number you READ is post-scaling — use it as-is.

**`r14` is the FRAME POINTER (set by `enter`), NOT a parameter — unless this function explicitly
repurposed it with a `mov rX,r14` early on.** So `mov r14,r4` / `addn rN,r4` computes a
**frame-relative** address (`frame ± offset`), i.e. a stack-local / scratch buffer, which the
decompiler correctly renders as a C local (e.g. `&ctx[5]`, `auStack_NN`). Do NOT report this as
"param_1-relative" or a param-vs-FP divergence: the original is frame-relative and so is the C.
A frame-local scratch buffer handed to a callee matches a C stack local **even if its absolute
offset differs** (it is private scratch, written then read consistently) — that is not a bug.
Verified FP: `mov r14,r4; addn r10,r4` (r10=−32) = `frame−32` was misread as `param_1−32` and
reported as a bogus B-4; param_1 had been pushed to the stack at entry and r14 was the plain frame
pointer. Only when you SEE `mov r4,r14` (or similar) does r14 hold a parameter for the rest of the
function (e.g. a tcb field-writer that does `mov r4,r14; st r5,@(r14,disp)`).

**Arithmetic immediates do NOT scale — only addressing modes do.** The disassembler prints the immediate add/subtract opcodes as **`add4`/`addn4`** (positive 4-bit immediate 0–15) and `add2`/`addn2` (negative immediate −16…−1). **The `4`/`2` in that mnemonic is a disassembler label for the opcode variant — NOT a multiplier on the operand.** `addn4 #N,Ri` computes `Ri = Ri + N` (raw N), full stop; there is no ×4/×width multiply. Width scaling happens ONLY inside the `@(r14,disp)`/`@(r15,N)` addressing modes above. So `addn4 #4,r8` adds **4**, not 16: a loop whose index is advanced by `addn4 #4` between four per-iteration checks at `base+0x88,+0x8c,+0x90,+0x94` has a **4-byte** stride and matches a C that reads `+0x88,+0x8c,+0x90,+0x94`. Never read `addn4 #N`/`add4 #N` as `+N×4`.

**Shifts are the exception — there the numeric suffix DOES change the count.** `lsl2 #N`, `lsr2 #N`, `asr2 #N` shift by **`N + 16`** (SLEIGH: `xp16 = tc_x + 16`), i.e. the `2`-variant covers shift counts 16–31. So `lsr2 #0` is `>> 16`, not `>> 0`; `lsl2 #4` is `<< 20`. The plain `lsl/lsr/asr #N` (no `2`) shift by N (0–15). Moral: FR mnemonic suffixes are inconsistent — the `4` in `addn4` is a bare label, the `2` in `add2`/`addn2` means a negative immediate, and the `2` in `lsl2/lsr2/asr2` adds 16 to the shift. Check the opcode against SLEIGH rather than guessing from the suffix.

The `@(r13,rj)` **unscaled** index is the heart of the **B-12 stride** bug class: the C
`(&DAT)[i]` strides by `sizeof(decl)`, but the asm index `rj` is a **raw byte offset** — if
the table is byte/halfword data wrongly declared `uint32_t`, the strides disagree. Always
check the declared element width against the load/store width actually used.

## Sign vs zero extension (a common decompile divergence)
**Every load is UNSIGNED (zero-extended):** `ld`, `lduh`, `ldub` all zero-extend. There is no
signed-load opcode. A *signed* byte/halfword value is produced by an **explicit** following
`extsb` / `extsh` (and `extub`/`extuh` zero-extend). So:
- `ldub @rj,ri` alone → `ri = (uint8)` zero-extended. C should read `(uint)*(byte*)…`.
- `ldub …` **then** `extsb ri` → signed byte. C should read `(int)*(signed char*)…` (plain `char` is unsigned in fcc).
When the C's signedness disagrees with the presence/absence of an `extsb`/`extsh`, that is a
real finding. When it agrees, it is not.

## Idioms worth recognizing (so you don't flag them as bugs)
- **Constant build:** `ldi:8` loads an 8-bit value (zero-extended); larger constants use
  `ldi:20` / `ldi:32`. `ldi:8 #0x64,r5` sets r5 = 0x64 exactly.
- **Call target:** `ldi:32 #addr,r12` + `call @r12` (or `call:d @r12`) is one logical call to
  `addr`; the `ldi:32` is just materializing the address.
- **Divide** is a multi-instruction sequence: `div0s`/`div0u`, `div1`×n, `div2`/`div3`/`div4s`.
  **Multiply:** `mul`/`mulu` (32→64 via MDH/MDL), `mulh`/`muluh` (16-bit). One C `/` or `*`
  can expand to several instructions — not a bug.
- **Register-window / block ops:** `enter`/`leave` (frame), `ldm0`/`ldm1`/`stm0`/`stm1`
  (multi-register load/store), `dmov` (direct-address move via r13/stack). These move several
  registers/words in one instruction.
- **Bit ops on memory:** `bandl/bandh/borl/borh/beorl/beorh/btstl/btsth #n,@ri` operate on a
  nibble of the byte at `@ri`.

## fcc vs the original compiler (why fcc asm is bigger than the disasm)

`fcc911s` (Softune) is NOT the compiler that built the firmware, and it is a markedly WEAKER
optimizer. Expect its assembly to differ from the original disasm in BENIGN, non-semantic ways --
do not read these as bugs:
- **Stack spills (the big one).** fcc parks locals and loop variables on the stack -- `ld`/`st`
  to `@(fp,-N)` / `@(r15,...)` / `@(sp,...)` -- and reloads them each use or iteration, where the
  original compiler kept them in registers. So fcc emits FAR more `ld`/`st` than the original.
  These are frame spills, NOT data accesses, and NOT findings. (Measured: a byte-copy loop is 137
  instructions in the firmware vs ~220 from fcc -- the whole difference is spills, same 12 `ldub`
  + 12 `stb` of real data.)
- **Extra branches**: fcc adds loop-guard / epilogue branches the original folded.
- **Different register allocation, instruction scheduling, addressing idioms, and `enter #N`
  frame size.** All benign.

So when comparing fcc asm (or the decompiled C) to the original disasm, judge **EQUIVALENCE of the
DATA operations and the control-flow LOGIC, not instruction count**:
- COMPARE: the real memory operations to DATA addresses (`ldub/lduh/ld/stb/sth/st` with their
  widths and effective offsets) and the branch/call logic.
- IGNORE: `@(fp/sp/r15,...)` stack spills, register moves, extra loop guards, register names,
  `enter` size, instruction ordering.
Flag a FINDING only for a semantic divergence in the DATA operations (wrong width/offset/mask,
missing/extra real memory access) or the control-flow logic -- never for fcc being more verbose.

## When to raise a FINDING vs stay silent
We compile the decompiled C with `fcc911s`, which is **not** the original build compiler, so
compare fcc-asm (and the original disasm) for **equivalence, not identity**. Benign and
**not** findings: register allocation, instruction scheduling, idiom/peephole choices,
equivalent addressing. Real findings (the decompiled C does **not** faithfully represent the
machine code): a different operation, a wrong offset/width/mask/immediate, a missing or extra
memory access or side effect, mismatched sign/zero extension, or control flow that differs.
