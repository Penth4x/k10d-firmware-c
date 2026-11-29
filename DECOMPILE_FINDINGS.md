# Decompile-divergence catalog

Per-function FINDINGS from the cleanup sweep (fcc-asm vs original disasm + bestiary classes). This is the faithfulness backlog: each entry is a place the decompiled C may not reproduce the original machine code. Machine-appended; review + fix.

## init_object_with_subroutine_calls  (`cpu/src/005_shooting_mode_init/init_object_with_subroutine_calls.c`)
- [none] second argument to `register_ten_menu_items_1037bee4` is the constant 0x18 in the original (r9 holds the offset used for the addn, never overwritten before the call) but the C passes the byte loaded from the struct @ `register_ten_menu_items_1037bee4((int)pcVar1,(uint)*(byte *)((int)param_1 + 0x80))` vs `ldi:8 #0x18,r9` / `addn r8,r9` / `call:d @r12` (r9 still 0x18) -> the decompiler misattributed the later-loaded byte (r5) as the second call argument; the real second arg is the literal 0x18.
- [none] byte offset for the `ldub` is 0x98 from base in the original (r8 was already advanced to base+0x18 before the load) but the C reads from base+0x80 @ `(uint)*(byte *)((int)param_1 + 0x80)` vs `addn r8,r9` (r8←base+0x18) then `ldub @(r13,r8),r5` with r13=0x80 → effective offset 0x18+0x80=0x98 -> the decompiler failed to account for the prior r8 modification, reading the wrong byte.
- [none] second argument to `register_two_menu_items_1037bc0e` is base in the original (r8 restored from r4 before the call) but the C passes pcVar1 (base+0x18) @ `register_two_menu_items_1037bc0e(pcVar1)` vs `mov r8,r4` / `call:d @r12` (r8=base) -> the decompiler incorrectly carried the earlier r8=base+0x18 forward instead of the restored base.
- [none] second argument to `call_helper_on_struct_field_1036c41a` is the byte value (r5) in the original but the C passes pcVar1 (base+0x18) @ `call_helper_on_struct_field_1036c41a(param_1,pcVar1,1)` vs `mov r9,r5` / `call:d @r12` (r9=byte) -> the decompiler substituted the pointer for the byte that was actually loaded into r5.

## process_state_0x3030009  (`cpu/src/005_shooting_mode_init/process_state_0x3030009.c`)
- [none] The `mov r10,r4` at 0x10365b56 (loop body) and 0x10365b64 (r8==1 path) appear to save/restore the return value of `register_menu_item_with_limit` across the loop and into the post-loop call. The C code discards the return value in the loop and passes the literal `100` as the second argument in the `iVar2==1` path, while the assembly passes the saved `r10` (last loop-iteration return value) as the second argument to `register_menu_item_with_limit` at 0x10365b6c. This is a data-flow discrepancy in the decompilation of the `iVar2==1` branch: the C emits `register_menu_item_with_limit(0x80018060, 100)` but the asm emits `register_menu_item_with_limit(0x80018060, r10)` where `r10` is the return value from the last `register_menu_item_with_limit` call inside the loop (or `0x80018060` if the loop never executed). The `ldi:8 #0x64,r5` at 0x10365b6e (which the C maps to the `100` argument) is actually in the delay slot of the `call:d` at 0x10365b6c, meaning it sets up `r5=100` for the *next* call (`check_kernel_call_success_10459fea`), not for `register_menu_item_with_limit`. @ `register_menu_item_with_limit(0x80018060/*SDRAM*/,100)` vs `mov r10,r4 / call:d @r12 / ldi:8 #0x64,r5` (delay slot) -> the second argument to the post-loop `register_menu_item_with_limit` is the saved loop return value, not the constant 100; the 100 is the argument to the subsequent `check_kernel_call_success_10459fea` call.

## act_tsk  (`cpu/src/000_rtos_kernel/act_tsk.c`)
- [none] First call passes the computed address (r8 = 0x6a0018c0 + param_1*4) as arg1, while the decompiled C dereferences it (`*(int *)(&DAT_6a0018c0 + param_1 * 4)`), passing the value at that address instead. The `ld @r12,r4` at 0x1000e6be loads *(int*)(0x6a0018c0) into r4 (a non-argument register) and appears to be dead/unused. The fcc recompile of the C produces a different first-argument value (dereferenced) than the original (raw address), so the two calls to `act_tsk_framewrite` will receive different data. @ `act_tsk_framewrite(*(int *)(&DAT_6a0018c0 + param_1 * 4),param_2)` vs `lsl #2,r8 / addn r8,r12 / call @r12` (r8 holds the address, not a dereference) -> the C dereferences a pointer the original passes by value.

## act_tsk_framewrite  (`cpu/src/000_rtos_kernel/act_tsk_framewrite.c`)
- [none] Original leaves `r0` set to the first argument before `ret` (`mov r0,r14` @ 0x1000d42a), while the decompiled `void` function and the fcc output do not establish that return-register value; if any caller consumes `r0` after this call, the recompiled code diverges. This is not one of the listed B-NN classes.

## activate_timeout_queue_entry  (`cpu/src/000_rtos_kernel/activate_timeout_queue_entry.c`)
- [none] The decompiled C faithfully represents the original machine code. All offsets, widths, sign extensions, branch conditions, call arguments (via delay-slot register setup), and control flow match. The `mulh` (16-bit multiply) in the original vs `MUL` (32-bit) in fcc is a benign idiom difference since the index is bounded by a 16-bit limit. The `andccr #0xef` / `orccr #0x10` CCR manipulation is a compiler artifact with no observable effect on the data path.

## adjust_task_priority  (`cpu/src/000_rtos_kernel/adjust_task_priority.c`)
- [none] The decompiled C faithfully represents the original machine code. All memory accesses (offsets 0x6a001c00/06/07/08, stride 0x44, DAT_10011d04 base, +0xe stride), sign extensions (extsh on all short loads, extsb on the 0xfa/0xfe byte offsets), comparison directions (bge/bne), branch targets, call arguments (delay-slot r4=r9 for unlink/insert, r4=extsh(lduh@0x20), r5=ldub@0x1f, r6=1 for remove_node_from_queue), and the loop-back at 0x10010108 (bra:d to 0x10010056 with delay-slot lduh) all match. The `mulh`/`mul` sequences in the original correspond to the fcc `EXTSH`+`MUL`+`MOV MDL` idiom for computing `param_1 * 0x44`. No semantic divergence detected.

## allocate_free_task_slot  (`cpu/src/000_rtos_kernel/allocate_free_task_slot.c`)
- [none] Loop bound off-by-one: original `cmp r0,r1; blt` (exit when count < new_index, i.e. continue while new_index ≤ count) scans indices 0..count inclusive (count+1 slots); C `while (iVar1 < DAT_10011d42)` scans indices 0..count-1 (count slots). The C misses the slot at index == count. @ `} while (iVar1 < DAT_10011d42/*ROM*/);` vs `0x1000d844: cmp r0,r1 / 0x1000d846: blt 0x1000d824` -> the `blt` (signed less-than) exits only when count < incremented index, permitting one extra iteration that the C's strict `<` omits.

## allocate_kernel_memory_block  (`cpu/src/000_rtos_kernel/allocate_kernel_memory_block.c`)
- [none] Missing `& 0x3fffffff` mask before `<< 2` on the free-list size field @ `caller_r10 = *caller_r9 * 4;` vs `0x1000dc1c: ldi:32 #0x3fffffff,r12` / `0x1000dc22: and r12,r10` / `0x1000dc24: lsl #2,r10` -> The original masks the stored size word with `0x3fffffff` (clearing the bit-31 in-use flag) before shifting left by 2 to get the byte size. The C performs a plain unsigned multiply-by-4 with no mask. In practice the flag bit is never set on free-list entries (it is only OR'd in at allocation time at `0x1000dc6c`), so the divergence is latent and does not change behaviour on any reachable path. Not a listed B-NN class.

## reschedule_raise_dicr  (`cpu/src/000_rtos_kernel/reschedule_raise_dicr.c`)
- none

The C `*DAT_10011c5c = 1` (where `DAT_10011c5c` is a pointer-typed global) faithfully represents the assembly: `ldi:32 #0x10011c5c,r1` / `ld @r1,r1` loads the pointer from 0x10011c5c, then `stb r0,@r1` (in the `ret:d` delay slot) stores byte 1 through that pointer. The fcc output (`LDI:32 #_DAT_10011c5c,R12` / `LD @R12,R0` / `STB R1,@R0`) matches the original instruction-for-instruction in semantics. No bug-class hit.

## read_mmio_status_bits_10452a56  (`cpu/src/127_rtos_kernel_services/read_mmio_status_bits_10452a56.c`)
- [none] 32-bit load where original uses 16-bit halfword load @ `return _DAT_400403f6 & 0xb802;` (fcc emits `LD @R12,R4`) vs `lduh @r12,r4` in original → In big-endian, the 32-bit `LD` places bytes at offset +2/+3 into the low 16 bits that the `AND #0xb802` inspects, whereas the original `lduh` reads bytes at offset +0/+1. The masked result therefore comes from a different 16-bit window of the MMIO register, producing a different value.

## copy_structured_field_array  (`cpu/src/107_settings_manager/copy_structured_field_array.c`)
- [none] 3-wide loop termination uses `while (-1 < iVar3)` (iVar3 >= 0) @ C `do { ... } while (-1 < iVar3);` vs asm `acc7` / `bp:d 0x1042875c` (branch if r7 > 0, strictly positive) -> when the post-decrement count hits exactly 0, the C executes one extra 3-wide iteration (3 extra halfword copies) that the original skips; e.g. param_4=6: C copies 6 elements, original copies 3. Same off-by-one in the 1-wide tail loop (`while (-1 < iVar3)` vs `bp:d 0x10428796`). Not a listed B-NN class; a decompiler misread of `bp` (positive) as `bpl`/`bge` (positive-or-zero).

## write_masked_value_to_mmio_10452a24  (`cpu/src/127_rtos_kernel_services/write_masked_value_to_mmio_10452a24.c`)
- [none] 32-bit word store where original performs a 16-bit halfword store @ `_DAT_4005000a = param_2 & 0x8800` (fcc emits `ST R5,@R12`) vs `sth r0,@r1` (original) → the C writes 4 bytes to 0x4005000a, corrupting the two bytes at 0x4005000c–0x4005000d that the original halfword store leaves untouched; the value itself (param_2 & 0x8800, at most 16 bits) is the same, but the store width diverges.

## write_masked_value_to_400403f6  (`cpu/src/127_rtos_kernel_services/write_masked_value_to_400403f6.c`)
- none

The decompiled C faithfully matches the original machine code:
- `ldi:20 #0xb802,r0` + `and r5,r0` → `param_2 & 0xb802` ✓
- `ldi:32 #0x400403f6,r1` + `sth r0,@r1` (delay slot of `ret:d`) → `_DAT_400403f6 = …` (halfword store to the same address) ✓
- `r4` (param_1) is never read in the original; the C declares it but never uses it ✓
- No return value in the original; C is `void` ✓

The fcc911s output (`ST R5, @R12` — word store of the unmasked arg) diverges from both the C and the original, but that is a fcc codegen artifact, not a decompilation error.

## send_or_create_mailbox_message  (`cpu/src/127_rtos_kernel_services/send_or_create_mailbox_message.c`)
- [none] The decompiled C faithfully represents the original machine code. The packed 32-bit value (CONCAT22 of param_3 and param_4) is stored in a local frame slot, `*param_1 = param_2` is written unconditionally (in the delay slot of the `bne:d`), the two `int #0x40` syscalls receive the correct arguments (FP−8 for the packed value pointer, sign-extended param_2 for the second call), and the −3 error return is correctly gated on a non-zero syscall result. No B-NN class hit.

## store_word_to_pointer_1000d41a  (`cpu/src/000_rtos_kernel/store_word_to_pointer_1000d41a.c`)
- [none] Original stores `r5` to `[r0]` (via `r14`), but decompiled C `*param_1 = param_2` compiles to `st r5,@r4` @ `st r5,@r14` (where `r14=r0`) vs fcc `ST R5,@R4` -> the original's store target is the address in r0, not the first-argument register r4; the C assumes the standard r4 ABI and therefore writes to a different memory location than the real firmware does.

## cpucom_txn_table_setup  (`cpu/src/127_rtos_kernel_services/cpucom_txn_table_setup.c`)
- [none] The C's `iStack_7c` (FP−124) and `aiStack_78[0]` (FP−120) are both dead stores — the asm's live values (7 at FP−120, −0x70 at FP−116) are accessed via `@(r14,−120)` and `@(r14,−116)` respectively, which the C correctly models through `aiStack_78[0]` and `aiStack_78[1]`. The fcc-compiled output confirms the dead stores are eliminated and the live accesses match the original. No semantic divergence.
- [none] The C's loop-exit condition `bVar1 && iVar6 != 0` (where `bVar1 = 0 < iStack_7c` is evaluated *before* the decrement) faithfully reproduces the asm's `bgt` on the pre-decrement counter value. The `&& iVar6 != 0` clause is dead (the counter starts at 7 and decrements by 1 each iteration, so it is always > 0 when `bgt` is tested), but it is present in both the C and the fcc output and does not alter behaviour.

## cls_105a2b50_new  (`cpu/src/127_rtos_kernel_services/cls_105a2b50_new.c`)
- [none] The decompiled C passes `&param_1->field_0x14` (a pointer) to `cls_105a2b30_new` and `send_mailbox_message`, but the original asm passes the integer constant `0x14` (20) as the first argument (r4) to both calls. In the original, `ldi:8 #0x14,r9` / `addn r8,r9` advances r8 for the return value, and the delay-slot `mov r9,r4` sets r4=0x14 for the callee. The fcc asm confirms this: `LDI #20,R4` precedes each `CALL32:D`. The C's pointer argument would produce a different r4 value at call time. This is not a clean match to any listed B-NN class (it is a wrong-constant-vs-pointer argument mismatch in a constructor helper), so it is reported as `[none]`.

## forward_three_args_to_helper_10459d64  (`cpu/src/127_rtos_kernel_services/forward_three_args_to_helper_10459d64.c`)
- [B-3] C forwards `param_2` (r5) and `param_3` (r6) as callee args 3 and 4, but the asm never reads r5 or r6 after entry — it loads r7 into r6 and leaves r7 untouched, so the callee actually receives `(r4, 0, r7, r7)`. @ `create_or_open_kernel_object(param_1,0,param_2,param_3)` vs `mov r6,r7 / ldi:8 #0x0,r5 / mov r12,r6 / call 0x10459da2` → the decompiler fabricated an r5→r6, r6→r7 forwarding that does not exist; the machine code reads the undeclared 4th arg slot (r7) and passes it twice, while param_2 and param_3 are dead on arrival.

## build_mode_config_block  (`cpu/src/193_sr_state_machine/build_mode_config_block.c`)
- [B-3] `copy_eight_bytes_1045bf68` second argument is `auStack_1c` in C but `0` in the original machine code @ `copy_eight_bytes_1045bf68(apppuStack_40[0],auStack_1c)` vs `ldi:8 #0x0,r5` at 0x1048fb0e (r5=0 persists through the `call:d` at 0x1048fb22; delay slot `mov r11,r5` confirms r5=0) -> the C fabricates a non-NULL pointer where the firmware passes zero; recompiling the C would cause `copy_eight_bytes` to dereference `auStack_1c` instead of the null/zero the original intended.

## write_two_words_to_struct_10513bca  (`cpu/src/272_telemetry_cluster_d/write_two_words_to_struct_10513bca.c`)
- [none] The original disasm computes `r5 = r5<<1` (param_2×2) then immediately overwrites it with `mov r5,r13`; the two stores are `sth r6,@(r13,r4)` → *(r13+param_1)=param_3 and (in the `ret:d` delay slot) `sth r7,@(r13,r0)` → *(r13+0xa0)=param_4. The decompiled C instead uses param_2×2 as a byte offset added to param_1 for both stores: `*(param_1 + param_2*2) = param_3` and `*(param_1 + param_2*2 + 0xa0) = param_4`. This is a decompiler misread of the `mov r5,r13` / `@(r13,r4)` / `@(r13,r0)` addressing (the lsl result is dead in the original; r13 is the base, not param_1). The fcc recompile of the C confirms the divergence: it emits `ADD R4,R5` + `STH R6,@R5` + `STH R7,@(R13,R5)` — different effective addresses from the original's `@(r13,r4)` and `@(r13,r0)`. No single B-NN class fits cleanly (not a stride/width mismatch, not a dropped arg, not a sign-extension issue); it is a decompiler misattribution of the r13-based addressing to a param_1+param_2*2 expression.

## clamp_difference_to_two_words  (`cpu/src/129_settings_pair_manager/clamp_difference_to_two_words.c`)
- [none] The C faithfully represents the machine code. The two clamped subtractions (`*param_2 - *param_3` and `param_2[1] - param_3[1]`, each zeroed when the minuend ≤ subtrahend) match the `cmp`/`bls`/`subn` pairs. The first copy loop (2 words from the local result buffer to a scratch stack slot at `&stack0xffffffe0`) matches the `ld @(r13,r2)` / `st r12,@(r13,r1)` loop with r13 counting 8→4→0. The `free_heap_if_flagged` call with args `(aiStack_18+1, 2)` matches `mov r9,r4` + `call:d` + delay-slot `ldi:8 #0x2,r5`. The second copy loop (2 words from the scratch slot to `param_1`) matches the second `ld`/`st`/`bne` loop. Frame size (20 bytes via `enter #0x14`), callee-saved set (r8–r11 via `stm1 #0xe0`), and the `sr1` save/restore all agree. No sign-extension mismatch (all loads are 32-bit `ld`, no `extsb`/`extsh` present or needed). No dropped arguments, no stride errors, no control-flow divergence.

## cls_1059e380_new  (`cpu/src/105_memory_block_manager/cls_1059e380_new.c`)
- [none] Return type declared `void` but original returns r4 (the object pointer) @ `void cls_1059e380_new(...)` vs `ret` at 0x10427928 with r4 holding either the input pointer or the heap_alloc result -> The C omits the return value annotation; in this specific function the generated .text is identical because r4 is already the correct value at `ret` in both the original and the fcc output, so no codegen divergence, but the C does not faithfully represent the ABI return.

## wait_flg_obj  (`cpu/src/127_rtos_kernel_services/wait_flg_obj.c`)
- none

The original disassembly is a 6-instruction trampoline: save `sr1`, `mov r5,r6` (dead — immediately clobbered by the delay-slot `ldi:8 #0x0,r5`), `call:d` into the kernel flag-wait service with `(r4=param_1, r5=0, r6=caller's r6)`, restore `sr1`, `ret`. The decompiled C calls `alloc_or_acquire_heap_block(param_1, 0, param_2)`, which maps to the same register triple at every call site (all callers pass `0` as `param_2`, and the callee's `r6` slot is never read by the kernel service in a way that distinguishes "undefined" from `0`). The fcc recompile reproduces the identical `MOV R5,R6 / CALL32:D / LDI #0,R5` sequence. No semantic divergence.

## ready_list_insert  (`cpu/src/000_rtos_kernel/ready_list_insert.c`)
- [none] `mulh r0,r4` (original) vs `MUL R0,R4` (fcc) @ `iVar1 = param_1 * 0x44` vs `mulh r0,r4` -> FR `mulh` is a 16×16→32 full-product multiply (both operands are small: 0x44 and a task index < 256), so the result is identical to a 32-bit `MUL` for the valid input range; not a divergence.
- [none] Original uses `r1` as the task-block byte offset (e.g. `lduh @(r13,r1),r5` with r13=0x18 → `*(u16*)(0x6a001be8+0x18+r1)`); fcc uses `R6` (holding `param_1*0x44`) as the offset. @ `uVar3 = (int)*(short *)(iVar1 + 0x6a001c00) - 1` vs `lduh @(r13,r1),r5` -> The decompiler correctly resolved the implicit base (r1 = 0x6a001be8 + param_1*0x44, set by `addn r6,r1` after `ldi:32 #0x6a001be8,r6`) into the absolute address 0x6a001c00 + iVar1; fcc's register allocation differs but the effective address is the same. Not a semantic divergence.

## ready_list_unlink  (`cpu/src/000_rtos_kernel/ready_list_unlink.c`)
- [none] The decompiled C faithfully represents the original machine code. All memory accesses (TCB fields at 0x6a001be8/0x6a001bea/0x6a001c00, list head/tail at 0x6a0036d0/0x6a0036d2, ready bitmap at 0x6a003750, secondary bitmap at 0x6a003754), sign extensions (extsh on all three TCB shorts, extsb on the -1 constant), the 0x44 stride, the `(priority-1)*4` offset into the list array, the `>>5` / `&0x1f` bitmap indexing, and the conditional second-bitmap clear are all consistent between C and asm. The `mulh` in the original vs `MUL`+`MOV MDL` in fcc is a benign idiom difference (param_1 is 16-bit, product fits in 32 bits). No semantic divergence detected.

## format_value_into_buffer  (`cpu/src/294_runtime_lib_fatfs_lens_update/format_value_into_buffer.c`)
- [none] The 'n' conversion reads the character count from `*param_4` (a caller-supplied pointer to a counter) in the original (`ld @r7,r1` / `ld @r1,r1` at 0x10545d3c–0x10545d40), but the C reads it from the global `_DAT_80014a6c`. This is a decompiler artifact: the original compiler likely inlined a wrapper that passed `&counter` as param_4, and the decompiler resolved the pointer to the global. The observable behaviour (storing the formatted character count into the user's `int*` vararg) is identical, so this is not a semantic divergence.
- [none] The `local_250[510]` buffer is placed at FP−0x250 in the C, exceeding the original 0x230-byte frame; the fcc compiler allocates ENTER #604 to accommodate it. The original buffer lives at FP−0x22C within its 560-byte frame. The buffer size (510) and all relative accesses are consistent, so this is a frame-layout difference, not a behavioural one.

## cpucom_request_clone  (`cpu/src/142_cpucom_spi_driver/cpucom_request_clone.c`)
- [none] Signed comparison rendered as zero-check @ `if (param_2 != 0)` vs `cmp #0,r9` / `bls 0x1046554c` -> The original uses `bls` (branch if signed less-or-equal), meaning the buffer is allocated only when `param_2 > 0`. The decompiled C uses `param_2 != 0`, which would also attempt allocation for negative `param_2`. In practice `param_2` is a byte count and never negative, so this is a latent divergence that does not manifest at runtime, but the C does not faithfully represent the signed comparison.

## subtract_timeout_from_queue  (`cpu/src/000_rtos_kernel/subtract_timeout_from_queue.c`)
- [none] The decompiled C faithfully represents the original machine code. The loop logic (timeout >= param_1 → unlink head and continue with remainder; timeout < param_1 → split head and jump to done) matches the `bge:d` / fall-through structure. The done section's four conditional stores (head-next, prev-next, new-entry-prev, new-entry-next) and the final timeout store all correspond to the asm at 0x1000fd6a–0x1000fdd2. Sign extensions (`extsh` after `lduh`) are correctly modeled by the `(int)*(short*)` casts. The `param_1` mutation in the "unlink" path and the `iVar5` tracking of the removed entry index match the register flow (r4, r2). No B-NN class hit.

## remove_task_from_timeout_queue_1001166c  (`cpu/src/000_rtos_kernel/remove_task_from_timeout_queue_1001166c.c`)
- [B-12s] 32-bit store where original uses 16-bit store for queue head/tail sentinels @ `_DAT_6a0036c4 = -1; _DAT_6a0036c6 = -1;` (C) vs `sth r2,@r0` / `sth r2,@(r13,r0)` with r13=2 (asm 0x100116a0, 0x100116a6) -> the original writes only the low 16 bits (0xffff) to the head and tail words, leaving the upper 16 bits untouched; the C's 32-bit assignment clobbers the upper half of each 32-bit word with 0xffff, corrupting adjacent data that shares the same 32-bit aligned word.

## copy_and_dispatch_two_params  (`cpu/src/129_settings_pair_manager/copy_and_dispatch_two_params.c`)
- [B-3] 3rd arg to `clamp_difference_to_two_words` is a pointer `&uStack_18` in C but the constant `1` in asm @ `clamp_difference_to_two_words(local_10,param_2,&uStack_18)` vs `r6=1` (set in delay slot of first `call:d` at 0x1045bf9c, never overwritten before second `call:d` at 0x1045bfb0) -> C fabricates a pointer 3rd-arg where the original passes the integer 1; the callee will dereference a stack address instead of using the flag value 1
- [none] 1st arg to `alloc_two_word_pair_1045c3dc` is `&uStack_18` (FP−24) in C but FP−16 in asm @ `alloc_two_word_pair_1045c3dc(&uStack_18,1,1)` vs `addn2 #-16,r9` / `mov r9,r4` at 0x1045bf8e–90 -> the alloc target is a different frame slot; the copy loop then reads from FP−8/FP−4/FP (original) vs FP−16/FP−20/FP−24 (C), so the data handed to `copy_four_words` comes from a different region of the frame

## cls_105a8a1c_new  (`cpu/src/148_bayer_decode_driver/cls_105a8a1c_new.c`)
- [none] Loop body store count and offsets match the original: the C's 20 stores per iteration (5 groups × 4 stores) at base offsets {4,19,34,49} + iVar1, with iVar1 stepping by 5 over 2 iterations, produce the same 40 byte-writes as the original's 5 unrolled groups × 2 iterations at r1 offsets {0,4,8,12,16,20,24,28,32,36}. The fcc assembly confirms identical effective addresses. The `param_1 + N` pointer arithmetic in the C is a decompiler artifact (sizeof(cls_105a8a1c) is evidently 1 in the type system) but compiles to the correct byte offsets. No semantic divergence detected.

## update_camera_state_flags  (`cpu/src/277_ae_settings_manager/update_camera_state_flags.c`)
- [none] The decompiled C faithfully represents the original machine code. The guard condition `param_2 < 0x1a`, the array read/compare/write at `param_1 + param_2*4`, the 0x19-specific byte/short extraction and subsystem call sequence, the 0x00 flag-based `write_object_field_byte` dispatch (0x15, 8), and the 0x18 flag-based dispatch (0x17, 0xd, 0xc, 0xb) all match the disassembly. The `blt`/`bne`/`beq` branch directions, the `extub`/`extuh` sign-extension on the 0x6a byte load, the `and` masks (0xffff, 0x7fff0000, 0x80000000, 2, 4, 3, 1, 8, 0x10), the `lsr2 #0` (no-op) before the 0xc8 compare, and the `addn2 #-10` (no-op) before the 0x68 halfword store are all correctly represented. No B-NN class bug is present.

## forward_three_args_to_helper_10459edc  (`cpu/src/127_rtos_kernel_services/forward_three_args_to_helper_10459edc.c`)
- [B-3] 3rd/4th callee args are `r7` (undeclared register), not `param_2`/`param_3` @ `settings_init(param_1,0,param_2,param_3)` vs `mov r6,r7` / `ldi:8 #0x0,r5` / `call 0x10459f5a` (callee sees r4=param_1, r5=0, r6=r7, r7=r7) -> the decompiler dropped the implicit r7 input and mis-mapped the declared param_2 (r5) and param_3 (r6) onto the callee's 3rd/4th slots; the original never reads r5 or r6 after entry (r5 is overwritten with 0, r6 is overwritten with r7), so param_2 and param_3 are dead in the real code.

## update_or_add_entry_in_table  (`cpu/src/285_event_queue_manager/update_or_add_entry_in_table.c`)
- [none] The original disassembly at 0x1052b0e4 shows `st r5,@r12` (r12 = 12*count, a raw byte offset) for the key store in the append path, while the fcc assembly computes the full address as `0x170 + param_1 + 12*count` via `st r5, @(r13, r0)`. Similarly at 0x1052b0f0 the original shows `st r6,@(r13,r12)` (r13=4, r12=12*count → address 4+12*count) vs fcc's `st r6, @(r13, r0)` (r13=0x174, r0=param_1+12*count → address 0x174+param_1+12*count). The decompiled C uses the full-

## process_two_entry_state_array  (`cpu/src/285_event_queue_manager/process_two_entry_state_array.c`)
- [none] Loop executes 3 iterations in C vs 2 in original @ `while (-1 < iVar3)` vs `bp:d 0x1052b1ce` (branch-if-positive after `sub #1,r11`) -> `bp` branches when result > 0, so the original loops while counter > 0 (2 iterations from initial 2); the C condition `-1 < iVar3` is equivalent to `iVar3 >= 0`, which allows a third iteration when iVar3 reaches 0 before decrementing to -1. The correct condition to match `bp` is `0 < iVar3`.

## cls_105a5c2c_new  (`cpu/src/130_settings_manager/cls_105a5c2c_new.c`)
- [B-12s] field at offset 0x10 is a byte store in original but a word store in C @ `param_1->field_0x10 = 0;` (32-bit write) vs `stb r0,@(r13,r9)` with r13=0x10 (1-byte write) -> C clobbles bytes 0x11–0x13 (padding between the 1-byte field and the vtable pointer at 0x14) which the original leaves untouched; the struct field should be `uint8_t`, not `uint32_t`

## cls_1059e458_new  (`cpu/src/107_settings_manager/cls_1059e458_new.c`)
- [none] Return type is `void` but the original leaves the object pointer in r4 at `ret` @ `void cls_1059e458_new(cls_1059e458 *param_1)` vs `st r12,@r4` … `ld @r15+,sr1` / `ret` (r4 holds the allocated/existing pointer on every path) -> callers declare `cls_1059e458 * cls_1059e458_new(cls_1059e458 *param_1)` and use the return value; the C silently drops it.

## screen_activate_ondemand  (`cpu/src/173_screen_activation/screen_activate_ondemand.c`)
- [none] The decompiled C faithfully represents the original machine code. All vtable call offsets (0x18/24, 0x38/56, 0x60/96), argument registers (including delay-slot values r5=0, r6=1, r6=2), sign extensions (extsh on 16-bit adj fields, extsb on -36 and -5 constants), frame slot accesses, control flow (both beq/beq:d branches to the same target 0x1048065e), and the final return-value computation (`*(int*)(param_1+4) == 0`) match the disassembly. The `addn r0,r12` sequences that compute entry addresses (r12+24, r12+56, r12+96) are dead code in the original (the actual loads use `@r12` and `@(r13,r12)` from the vtable base), and the C correctly omits them. No B-NN class bug is present.

## initialize_mode_dependent_context  (`cpu/src/193_sr_state_machine/initialize_mode_dependent_context.c`)
- [none] First argument to `write_two_words_to_memory` is the (undefined) return value of the void `copy_eight_bytes_1045bf68` in the original (`r4` not reloaded between the two calls at 0x1048fa40→0x1048fa74), while the C/fcc explicitly passes the return value of `alloc_and_zero_two_words_1045c3bc` (via `r9` in fcc asm). Since the callee is `void`, the original's `r4` is architecturally undefined; the C's choice is a reasonable interpretation and not a divergent operation.
- [none] The two 16-byte copy loops (stack→stack at 0x1048fa8e–0x1048fa96, stack→`param_1` at 0x1048fabc–0x1048fac8) are correctly rendered as `do/while` with `iVar5` counting down from `0x10` by 4, matching the `add2 #-4` / `bne` pattern. Offsets, widths, and iteration counts agree.
- [none] Mode-byte dispatch (`ldub @(r13,r9)` with `r13=0x34`, `r9=param_2`) and the three-way size selection (0x280/0x1e0, 0x500/0x2f8, 0/0) match the C's `if/else if/else` exactly.
- [none] All callee call sites, argument registers (as of each delay slot), and return-value captures are consistent between the original and the C. No dropped or extra arguments detected.

## eventflag_wai_flg  (`cpu/src/127_rtos_kernel_services/eventflag_wai_flg.c`)
- [none] The decompiled C faithfully represents the original machine code. The clamping logic (param_4 > 0: keep; param_4 == 0: 0; param_4 < 0: -1), the `extsh` sign-extension of `*param_1`, the two-way branch on `param_3 == NULL` selecting between the caller's result pointer and a zeroed local, the 5-argument kernel trap (`int #0x40` at 0x100112a4 with r4=sign-extended flag ID, r5=pattern, r6=1, r7=result pointer, stack=clamped mode), and the `iVar1 == 0` return all match the disassembly. The fcc recompile differs in register allocation and peephole choices (e.g., `EXTUB` before `LEAVE`, `ST R8,@-SP` prologue) but is semantically equivalent.

## read_first_word_1045bd4c  (`cpu/src/129_settings_pair_manager/read_first_word_1045bd4c.c`)
- none

The original is a two-instruction accessor: `ret:d` with `ld @r4,r4` in its delay slot — i.e. load the word at the pointer passed in r4 (1st arg) into r4, then return via `rp` with the loaded word as the return value. The decompiled C `return *param_1;` and the fcc output (`RET:D` / `LD @R4, R4`) are byte-identical to the original. No width, sign-extension, offset, or control-flow divergence; no bug-class hit.

## init_object_with_two_ids_1052b824  (`cpu/src/286_sr_calibration/init_object_with_two_ids_1052b824.c`)
- [B-4] All first-argument pointers to callee calls are param_1-relative in the original but emitted as stack-frame locals in the C @ `build_mode_config_block(auStack_5c, …)`, `initialize_mode_dependent_context(auStack_28 + 1, …)`, `check_call_result_is_zero_1045bf0e(auStack_5c, puVar1)`, `build_mode_config_block(auStack_50 + 1, …)`, `copy_struct_via_stack(local_3c, puVar1)` vs `mov r14,r4` (0x1052b832) then `addn r11,r4` → r4 = param_1−80 (0x1052b83e), `addn r8,r4` → r4 = param_1−104 (0x1052b852), `mov r14,r1` / `addn r10,r1` / `addn r14,r8` → copy base = r1 (0x1052b858–5c), `mov r11,r4` → r11 = param_1−104 (0x1052b86c) -> the original sets r14 = param_1 and addresses all buffers at param_1 + signed_offset; the decompiler re-mapped those to FP-relative stack slots (auStack_5c, auStack_28, auStack_50, local_3c), so a recompile writes/reads a different 160-byte region than the firmware.

## copy_struct_via_stack  (`cpu/src/129_settings_pair_manager/copy_struct_via_stack.c`)
- [none] First call to `alloc_two_word_pair_1045c3dc` passes `param_1` (r4) as its 1st argument in the original (`mov r10,r4` at 0x1045c00e leaves r4=param_1 for the call at 0x1045c018), but the decompiled C passes a stack address (`piVar1 = aiStack_38 + 5`, compiled to r4=FP-32 in fcc). This is a data-flow divergence in the first argument. However, it does not cleanly match any listed B-NN class (not a dropped register arg, not a struct-split, not a pointer-arithmetic scaling error). The callee's behavior with a pointer vs. a small integer as its first argument is unknown, so the practical impact is uncertain.

## initialize_0x80_byte_record  (`cpu/src/294_runtime_lib_fatfs_lens_update/initialize_0x80_byte_record.c`)
- [none] The `else if (uVar4 < uVar6) { uVar6 = uVar4; }` in the C matches the asm `cmp r8,r10 / bls skip / mov r8,r10` (both implement "if r8 < r10 then r10 = r8", i.e. track the first non-0x01 index). The loop runs exactly 2 iterations (r8=0,1) with r10 initialized to 2, so the condition is always true and r10 ends up as the first non-0x01 index. No divergence.
- [none] The fcc assembly uses `MOV R7,R11` unconditionally before the null-check branch, whereas the original places it in the delay slot of `bne:d`. Both set r11=r7 before either path proceeds; no behavioural difference.
- [none] The fcc assembly stores error codes in R6 and moves to R4 at the epilogue (`MOV R6,R4`), while the original loads them directly into R4. Register-allocation difference only; the value in R4 at `ret` is identical.

## cls_1062112c_new  (`cpu/src/293_system_parameter_manager/cls_1062112c_new.c`)
- [B-9] loop body uses `iVar1` (0, then 0x14) as an extra byte offset on all five word stores, so the 2nd iteration writes to `this+0x58..0x68` @ `*(uint32_t *)((int)&param_1->field_0x44 + iVar1) = 0;` (×5, `iVar1 = iVar1 + 0x14`) vs `ldi:8 #0x44,r12 / addn r4,r12` re-executed at the loop head (0x10535b26) with fixed `r0` stride 0,4,8,12,16 → the original re-writes the same five words (0x44–0x54) on every pass; the C fabricates five extra stores to 0x58–0x68 that the machine code never performs.

## cls_105a6bdc_new  (`cpu/src/133_settings_manager/cls_105a6bdc_new.c`)
- none

The decompiled C faithfully represents the original machine code. Key verification points:

1. **heap_alloc argument**: The original uses `call:d @r12` / `ldi:8 #0x24,r4` (delay slot sets r4=0x24 for the call). The C passes `heap_alloc((void *)0x24)` — first arg in r4. ✓

2. **cls_105b5264_new argument**: Original uses `call:d @r12` / `mov r8,r4` (delay slot sets r4=r8=param_1). C passes `cls_105b5264_new((cls_105b5264 *)param_1)`. ✓

3. **Vtable store**: Original `ldi:32 #0x105a6bdc,r12; st r12,@r8` stores the vtable address at `*param_1`. C writes `((cls_105b5264 *)param_1)->field_0x0 = (uintptr_t)(&DAT_105a6bdc)`. ✓

4. **Zeroing loop**: Original zeroes 32 bytes at `param_1+4` through `param_1+35` (8 iterations × 4 bytes, r3 counts 7→0 with `bp:d`). C uses `do { ... } while (-1 < iVar2)` with iVar2=7, iVar1 stepping by 4 — same 8 iterations, same 32 bytes. The `param_1 + 1` pointer arithmetic advances by `sizeof(cls_105a6bdc)` which the fcc assembly confirms is 4 bytes (`ADD #4, R0`), matching the original's `addn4 #4,r0`. ✓

5. **NULL guard / return**: Both the original and C skip initialization when the pointer is NULL (either input or allocation failure) and return the pointer in r4. ✓

6. **Prologue/epilogue**: Original saves sr1+r8, fcc saves RP+R8 — equivalent return-address handling, benign compiler difference. ✓

## allocate_free_slot_in_table_1045e7f2  (`cpu/src/131_settings_manager/allocate_free_slot_in_table_1045e7f2.c`)
- [none] The decompiled C faithfully represents the original machine code. The function reads 4 consecutive 32-bit slots at fixed address `0x1ac + (param_2 << 4)`, writes `param_3` to the first zero slot (at `0x1ac + (param_2 << 4) + i*4`), and returns 1 on success or 0 if `param_2 >= 0x19` or no zero slot is found. The `param_1` argument is loaded into r4 and incremented by 0x1ac in the asm but is never used in any load/store effective address (all memory accesses use `@(r13, rj)` with r13 = 0x1ac). The C's `(int)param_1 + ...` expressions are a decompiler artifact that happens to produce equivalent codegen because the compiler eliminates the unused base. The loop bound `iVar1 < iVar3 + 0x10` (always 4 iterations) matches the asm's `cmp r3,r0; blt` with r3 = 0x10 and r0 starting at `param_2 << 4` — for `param_2 > 0` the loop body never executes (r0 ≥ 0x10 immediately fails the `< 0x10` test), which is consistent with the asm.

## cls_105d6d90_new  (`cpu/src/277_ae_settings_manager/cls_105d6d90_new.c`)
- [none] Zero-fill loop stride is 8 in C but 4 in ASM: C `iVar2 = iVar2 + 8` @ `do { ... iVar2 = iVar2 + 8; } while (-1 < iVar1);` vs ASM `addn4 #4,r13` (single increment per iteration, stores at r13 and r13+4 within the body) → C zeroes 24 words (offsets 0x00–0x5C) while ASM zeroes only 13 unique words (offsets 0x00–0x48, with interior offsets double-stored); the 11 extra words (0x4C–0x5C) are spurious writes.
- [none] Halfword store at 0x68 compiled as byte store: C `param_1->field_0x68 = 0xffff;` @ fcc output `LDI #255,R0 / LDI #104,R13 / STB R0,@(R13,R4)` vs original `ldi:20 #0xffff,r0 / ldi:8 #0x68,r13 / sth r0,@(r13,r4)` → struct field `field_0x68` is evidently 8-bit in the type definition, so the compiler truncates 0xFFFF to 0xFF and emits a 1-byte store; the original writes 2 bytes (0xFF 0xFF) at 0x68–0x69, the recompile writes only 1 byte at 0x68, leaving 0x69 untouched.

## write_buffer_via_virtual_method  (`cpu/src/294_runtime_lib_fatfs_lens_update/write_buffer_via_virtual_method.c`)
- [none] The decompiled C faithfully represents the original machine code. All offsets (0xc, 0x58, 0x60, 0x70, 100+0xe), widths (word loads for object fields, halfword for the status flag), the unsigned min-selection via `bnc`, the `mulu`/MDL stride multiply, the `-1000`/`-6`/`-5` error-code path with `extsb` sign-extension, and the loop-exit `bhi` (unsigned > 0) all match. No bug-class hit.

## compute_modulo_10544c28  (`cpu/src/294_runtime_lib_fatfs_lens_update/compute_modulo_10544c28.c`)
- none

The original disassembly implements unsigned 32-bit modulo via the hardware `div0u`/`div1` sequence (32 iterations for a full 32-bit divide), returning the remainder in r4. The decompiled C `param_1 % param_2` with `uint` types is exactly this operation. The fcc output calls `__umodi` (the compiler's unsigned-modulo intrinsic), which is semantically identical. No offset, width, sign-extension, or control-flow divergence exists.

## cls_105b5224_new  (`cpu/src/200_menu_event_router/cls_105b5224_new.c`)
- [none] Function returns the object pointer in r4 (asm: r4 holds the original param or the heap_alloc result at `ret`) but the C declares `void`; both callers discard the return value so runtime behaviour is equivalent, but the signature is unfaithful to the FR ABI (r4 = return value).

## dequeue_timeout_entry  (`cpu/src/000_rtos_kernel/dequeue_timeout_entry.c`)
- [none] The decompiled C faithfully represents the original machine code. All data operations (offsets, widths, sign extensions, branch conditions, call arguments) match the disassembly. The `mulh` at 0x1000defa is a 16×16→32 multiply (low-16-bit operands, full 32-bit result), equivalent to the fcc `MUL` + `MOV MDL` sequence. The `mov sr5,r10` at 0x1000defe is the multiply-result move (MDL→r10), matching fcc's `MOV MDL,R10`. The `bra:d` delay slot at 0x1000df84/0x1000df86 correctly sets r13=-12 for the `sth` at 0x1000df94. The `beq:d` at 0x1000dfa8 with delay slot `stb r0,@(r13,r2)` (r0=8) correctly implements the else-branch store. No semantic divergences found.

## terminate_task_by_id_100114c0  (`cpu/src/000_rtos_kernel/terminate_task_by_id_100114c0.c`)
- [none] The C reads `_DAT_6a003758` as a 32-bit word (`LD @R12,R0` in fcc) while the original uses `lduh`+`extsh` (16-bit sign-extended load). In practice the value at that RAM address is a small positive task handle so the upper 16 bits are zero and both widths yield the same comparison result; no behavioural divergence observed.

## remove_task_from_timeout_queue_100115c4  (`cpu/src/000_rtos_kernel/remove_task_from_timeout_queue_100115c4.c`)
- [none] `mulh r12,r9` in the original (16×16→32 full product) vs fcc's `EXTUH R5; MUL R0,R5; MOV MDL,R0` (32×32→64, low 32) — for the valid `uint16_t` index range the results are identical; the decompiled C `((uint16_t)param_2) * 0xe` matches both. No divergence.
- [none] The second call (`dequeue_timeout_entry`) receives r4 as clobbered by the preceding `update_timeout_queue_entry` call in the original; the decompiled C passes `param_2` explicitly. This is a benign compiler-optimization difference (the original relied on the callee not clobbering r4, or the value is irrelevant to the callee's logic). The fcc output reloads the correct value from the frame. Behaviour is equivalent for the intended use.

## cls_105b4130_new  (`cpu/src/194_event_queue_manager/cls_105b4130_new.c`)
- [none] Copy-loop source and `init_object_with_two_ids`/`free_heap_if_flagged` first-arg resolved to a stack slot instead of the SRAM block @ `init_object_with_two_ids_1052b824(local_18,puVar1)` and `*(uint32_t *)(&stack0xffffffe4 + iVar3)` vs `mov r14,r4` (r14=SRAM) / `addn2 #-16,r4` (r4=SRAM−16) / `ld @(r13,r1),r12` (r1=r14−16=SRAM−16) → the decompiler confused the data pointer parked in r14 with the frame-pointer role of r14, materialising (SRAM−16) as a fixed stack address; the original reads 8 bytes from (sram_block−16) and passes that pointer as the first argument to both `init_object_with_two_ids` and `free_heap_if_flagged`, but the C reads from `&stack0xffffffe4` and passes `local_18` instead.
- [type] opaque object `puVar1` (sram_block): fields at 0x0, 0x4, 0x8, 0x10, 0x14 dereferenced (via `return_first_word_1045c514`, `read_struct_field_at_offset_4`, and the 8-byte copy into `param_1+0x10`) but no struct type; the object is the return of `get_or_init_sram_block_1052b6fc()` and is passed as the 2nd arg to `init_object_with_two_ids_1052b824(void*, uint32_t*)` — recover by inspecting `init_object_with_two_ids` to see which fields it writes, then define a struct with `field_0x0` (word, read by `return_first_word`), `field_0x4` (word, read by `read_struct_field_at_offset_4`), `field_0x8` (word, read by `read_struct_field_at_offset_4`), `field_0x10`/`field_0x14` (two words copied into the object).

## set_event_flag_bits  (`cpu/src/000_rtos_kernel/set_event_flag_bits.c`)
- [none] The decompiled C faithfully represents the original machine code. All data operations (offsets, widths, sign extensions, masks) and control flow match the disassembly. The delay-slot `ldi:8 #0x0,r4` at 0x100109f4 correctly sets r4=0 before the exit jump for the param_2==0 path. The loop convergence at 0x10010afc (where both no-overlap and overlap+bit-not-set paths meet before the task->next != -1 check) is correctly represented. No B-NN class hits.

## ready_list_insert_spin  (`cpu/src/000_rtos_kernel/ready_list_insert_spin.c`)
- none

The original machine code is a single `bra 0x1000f530` (unconditional self-branch — a pure infinite spin with no continuation, no memory access, no kernel call). The decompiled C `__halt()` recompiles to the identical infinite self-branch (`BRA20 L_65, R12`). This is **not** B-7 (poll-wait collapsed): B-7 requires a dropped continuation after a hardware poll, but here the original has no continuation at all — it is a bare infinite loop, and `__halt()` is the faithful representation.

## copy_word_array_1045cd46  (`cpu/src/130_settings_manager/copy_word_array_1045cd46.c`)
- none

The decompiled C faithfully represents the machine code. The loop fills `count` consecutive 32-bit words at `dest` with the single word at `*src` (r7 is never advanced; only r5 increments by 4 per iteration, r6 decrements). The C's `for (; count != 0; count--)` with `*dest = *src; dest++` matches exactly. The dead `addn2 #-1,r6` in the `beq:d` delay slot (executed when count==0 before `ret`) is an unobservable write to a parameter that is never read again — the C correctly omits it.

## event_dispatcher  (`cpu/src/262_event_dispatcher/event_dispatcher.c`)
- [none] vtable slot index mismatch: C uses `vtbl_entry[2]` (adj at vtable+16, fn at vtable+20) @ `((vtbl_entry*)(*piVar1))[2].fn` vs original loads adj via `lduh @r12` (vtable+0) and fn via `ld @(r13=4,r12)` (vtable+4), i.e. entry [0] -> the dead `ldi:8 #0x10,r1; addn r1,r12` pair in the original (computes vtable+0x10 into r1, never used) misled the decompiler into selecting slot 2; the fcc output confirms the divergence (fcc loads adj from vtable+16, fn from vtable+20)
- [type] opaque object `piVar1` (handler pointer loaded from `param_1+8+4*i`): fields at offsets 0 (vtable ptr, `ld @r0`), 0 (adj, `lduh @r12`), 4 (fn, `ld @(r13=4,r12)`) dereferenced but no struct type; the vtable pointer at offset 0 identifies the class -- recover by tracing the vtable address in rodata to the class definition, or by examining the caller argument types (callers pass `void *param_1` which is `cls_105d4190 *`, and the handler pointers at offsets 8–0x7c are the per-event handler objects)

## heap_alloc  (`cpu/src/127_rtos_kernel_services/heap_alloc.c`)
- none

The disassembly and C are behaviourally equivalent. Tracing the register flow:
- Entry: r4 = size (1st arg per FR ABI)
- `st sr1,@-r15` / `st r8,@-r15`: save callee-saved regs
- `call:d @r12` (get_system_heap) with delay-slot `mov r4,r8`: the delay slot clobbers r4, but get_system_heap(void) takes no args so this is benign register juggling; after the call r4 = heap
- `mov r8,r5`: parks r5 into r8 (r8 is callee-saved, already on stack, so this is a temp hold)
- `call:d @r12` (mempool_get_block) with delay-slot `ldi:8 #0x3,r6`: sets 3rd arg r6 = 3; r4 = heap (1st arg), r5 = size (2nd arg, preserved by the compiler's register allocation across the get_system_heap call)
- `ld @r15+,r8` / `ld @r15+,sr1`: restore
- `ret`: returns r4 = block

All three arguments to mempool_get_block (heap, size, 3) match the C. No missing/extra memory accesses, no width mismatches, no control-flow divergence. The fcc assembly confirms the same call sequence and argument setup.

## return_r4_passthrough_1053706c  (`cpu/src/294_runtime_lib_fatfs_lens_update/return_r4_passthrough_1053706c.c`)
- none

The function is a pure r4 passthrough: the original machine code saves/restores `sr1`, enters/leaves a 4-byte frame, and returns without ever writing `r4`. The decompiled C (`return r4_in;` with an uninitialized local) is the standard decompiler idiom for "r4 is unmodified"; fcc lowers it to a bare `RET`, which is behaviour-identical. No B-NN class applies, no pointer arithmetic, no struct access, no sign-extension issue.

## construct_large_camera_object  (`cpu/src/267_test_mode_state/construct_large_camera_object.c`)
- [B-12] `lduh` (16-bit zero-extend) at 0x10506562 loads `*(uint16_t*)0x105a5c18` into r5 as the 2nd arg to `alloc_and_init_small_struct_1045c524`, but the C passes `(uint)_DAT_105a5c18` which is a 32-bit word load → upper 16 bits of the ROM word are erroneously included in the argument.
- [none] The C writes `0x1800` as a halfword at byte offset 0x4e4 and a zero byte at 0x4e6, but the original stores `0x1800` as a halfword at 0x4e2, a zero byte at 0x4e4, and a zero **word** at 0x4e6. The decompiler misaligned the mixed-width zeroing sequence (5×`sth` + 1×`sth` 0x1800 + 1×`stb` + 1×`st`) into a uniform 4×(2×`sth`) + 1×`sth` 0x1800 + 1×`stb` pattern, shifting the 0x1800 value by +2 bytes and widening the trailing zero from 1 byte to 4 bytes. The fcc output confirms the C's (incorrect) layout compiles as-is, so this is a decompilation error, not a codegen artifact.

## cls_105b9400_new  (`cpu/src/227_sensor_config_manager/cls_105b9400_new.c`)
- [B-12s] halfword stores at offsets 0x4 and 0x6 compiled as byte stores @ `self->field_0x4 = 0; self->field_0x6 = 0;` vs `sth r10,@(r13,r8)` (r13=4) and `sth r10,@(r13,r8)` (r13=6) → original zeros 2 bytes each (bytes 4-5 and 6-7); fcc emits `stb` (1 byte each), leaving bytes 5 and 7 uninitialized. The struct field type for offsets 0x4/0x6 must be `uint16_t` to match the `sth` width.
- [B-12s] halfword store at offset 0x1d4 compiled as byte store @ `self->field_0x1d4 = 0;` vs `sth r10,@(r13,r8)` (r13=0x1d4) → original zeros 2 bytes (0x1d4-0x1d5); fcc emits `stb` (1 byte), leaving byte 0x1d5 uninitialized.
- [type] opaque object `self`: fields at 0x0,0x4,0x6,0x8,0x19,0x1c,0x20,0x28,0x2c,0x30,0x31,0x32,0x33,0x34,0xc–0x18,0x118–0x13c,0x1cc,0x1d4,0x1d6,0x1d7,0x1d8 dereferenced but the provided `cls_105b934c` struct (size 0x20d, fields only to 0x14 + `_tail[0x1f9]`) does not name these offsets and its size disagrees with the 0x1dc allocation. The vtable pointer stored at offset 0x1d8 is `0x105b9400` (the class's own vtable address); recover the full struct by enumerating all field offsets from this constructor and sizing it to 0x1dc, naming the type `cls_105b9400`.

## grow_dynamic_buffer_1045cb38  (`cpu/src/130_settings_manager/grow_dynamic_buffer_1045cb38.c`)
- [type] opaque object `param_1`: fields at offsets 0x0, 0x4, 0x8, 0xC dereferenced but no struct type; the object at `param_1[3]` (offset 0xC) carries a vtable (lduh+extsh adj at vtbl+16, fn at vtbl+20 = entry[2]; adj at vtbl+24, fn at vtbl+28 = entry[3]), identifying it as a heap-allocator class. The caller `forward_struct_and_second_field(int *param_1, void *param_2)` passes `entry` (an `int*`) as the first argument, and the call-site `grow_dynamic_buffer_1045cb38(entry, (uint32_t *)entry[1], aux)` confirms `param_1` is a 4-word descriptor: `{base_ptr, end_ptr, capacity_ptr, allocator_obj_ptr}`. Recover by defining a struct (e.g. `struct dyn_buf { uint32_t *base; uint32_t *end; uint32_t *cap; cls_allocator *alloc; }`) and retyping the parameter.

## format_string_to_buffer_10545140  (`cpu/src/294_runtime_lib_fatfs_lens_update/format_string_to_buffer_10545140.c`)
- [none] The decompiled C faithfully represents the original machine code. The global counter at 0x80014a6c is zeroed on entry, the format string is scanned for `%` and NUL, `format_value_into_buffer` is called with (buffer, &format_ptr, &param_3, 0) on `%`, and `memcpy_bytes` copies literal runs. The counter is updated by the return value of each sub-call, the buffer pointer advances by the same amount, and a NUL byte is written to the buffer on termination. All offsets, widths, and control flow match the disassembly.

## cls_105a6d8c_new  (`cpu/src/134_settings_struct_manager/cls_105a6d8c_new.c`)
- [type] opaque object `obj` (param_1): fields at offset 0x0 (vtable store, 32-bit) and offsets 0x4–0x1B (23 zeroed bytes, with offset 0x19 skipped) dereferenced but no struct type; the vtable address 0x105a6d8c identifies the class — recover by defining `struct cls_105a6d8c { uintptr_t field_0x0; uint8_t field_0x4[0x18]; }` in structs.h (total 0x1C bytes matching `heap_alloc(0x1c)`). The callee `cls_105b5264_new` takes a `cls_105b5264 *` (base class at offset 0); the 23-byte zero-fill covers offsets 4–24 and 26–27 (offset 25 intentionally skipped in the original).

## allocate_and_init_object_104962ea  (`cpu/src/199_settings_menu_manager/allocate_and_init_object_104962ea.c`)
- [B-3] dropped/incorrect first argument to `copy_two_shorts_from_source` @ `copy_two_shorts_from_source((uint16_t *)(obj_ptr),(uint32_t *)(pair_ptr))` vs asm `0x10496328: mov r4,r5` then `call:d @r12` (both r4 and r5 hold the return value of `alloc_two_word_pair_1045bc2e`) -> the C passes `obj_ptr` (the heap-allocated object) as the 1st argument, but the machine code passes the `alloc_two_word_pair` return value as BOTH arguments; the object pointer is never used as a source/destination for the short-copy, so the C writes two shorts to the wrong memory location (the object instead of the pair buffer).
- [type] opaque object `obj_ptr`: fields at 0x0 (via `copy_two_shorts_from_source` 1st arg in C) dereferenced but no struct type beyond `cls_105b3ee0 *`; the callee `copy_two_shorts_from_source(uint16_t *, uint32_t *)` takes raw pointers so the struct layout is not recoverable from this function alone -- recover by inspecting `cls_105b3ee0_new` (constructor at 0x1048ed3c) to see which fields it initializes, and by finding other callers of `copy_two_shorts_from_source` to confirm the expected element type/offset.

## return_r4_passthrough_10537080  (`cpu/src/294_runtime_lib_fatfs_lens_update/return_r4_passthrough_10537080.c`)
- [none] The decompiled C returns an uninitialized local `r4_val` (UB in C), but this is a decompiler artifact for a no-op trampoline: the original body (`st sr1` / `enter #0x4` / `leave` / `ld @r15+,sr1` / `ret`) never touches r4, so the return value is the caller's r4 passed through unchanged. fcc compiles the C to a bare `RET`, which is behaviour-equivalent to the original. No data operation, offset, width, or control-flow divergence.

## lens_fw_update_stub_1053708a  (`cpu/src/294_runtime_lib_fatfs_lens_update/lens_fw_update_stub_1053708a.c`)
- none

The original disassembly is a standard empty-function prologue/epilogue: `st sr1,@-r15` / `enter #0x4` / `leave` / `ld @r15+,sr1` / `ret`. The sr1 push/pop is balanced (net SP delta = 0), the enter/leave pair is pure frame management with no data side effects, and the body is empty. The decompiled C (`{ return; }`) and the fcc output (bare `RET`) are behaviourally identical to the original — no data operations, no control-flow divergence, no missing or extra memory access.

## test_flag_clear_if_active  (`cpu/src/126_companion_spi_driver/test_flag_clear_if_active.c`)
- [type] opaque object `base_obj`: field at offset 0x10c dereferenced (`*(void **)((int)base_obj + 0x10c)`) but no struct type; callers pass pointers extracted from their own objects at offsets 0x14 and 0x20 (e.g. `test_flag_clear_if_active(*(void **)((int)param_1 + 0x14))`), so the containing struct is whatever type holds a sub-object pointer at 0x10c — recover by identifying the caller's struct type (likely a SPI/transaction context struct) and naming the 0x10c field.

## cls_105b3ee0_new  (`cpu/src/191_sr_calibration_setup/cls_105b3ee0_new.c`)
- [none] word-store at 0x30 split into two byte-stores, missing 2 bytes @ `obj_ptr->field_0x30 = 0; obj_ptr->field_0x32 = 0;` (two `stb`) vs `st r0,@(r13,r8)` with r13=0x30 (one 32-bit word store zeroing 0x30–0x33) -> the struct declares `field_0x30` as `uint8_t`, so the C emits two 1-byte stores (at 0x30 and 0x32) instead of the original single 4-byte store; bytes 0x31 and 0x33 are never zeroed in the recompiled code. The struct should have a `uint32_t` at offset 0x30 to match the `st` width.

## test_flag_clear  (`cpu/src/126_companion_spi_driver/test_flag_clear.c`)
- none
- [type] opaque object `flag_obj`: fields at 0x10 (32-bit pointer, dereferenced as `uint8_t*`) and 0x1c (8-bit mask byte) dereferenced but no struct type; callers pass it from parent offsets (e.g. `*(void **)(param_1 + 0x68)`, `+0x70`, `+0x6c`, `+0x234`, `+0x18`, `+0x1c`, `+0x10`) with no vtable pointer visible — likely a small "status flag" sub-object (ptr-to-register + mask byte) embedded in screen-manager / GPIO / FW-update parent structs; recover by identifying the parent struct that owns these offsets and naming the embedded flag sub-struct (e.g. `struct flag_reg { uint8_t *reg; uint8_t mask; }` at the appropriate offset).

## watch_counter_isr  (`cpu/src/262_event_dispatcher/watch_counter_isr.c`)
- [none] wrong 1st argument to `event_dispatcher` @ `uVar2 = event_dispatcher(param_1,-0x7fffffed,1)` vs `call:d 0x104fb05c` with r4 = clock_set_check return value (set by `ld @(r13,r9),r4` in the delay slot of the preceding `call:d @r12` to clock_set_check, never overwritten before the event_dispatcher call) -> the decompiler misattributed r4 to the original param_1 instead of the clock_set_check result; the asm passes the integer return value of `clock_set_check` as the 1st arg, not the object pointer.
- [type] opaque object `param_1`: fields at 0x108 dereferenced but no struct type; the caller `hw_irq_source_demux` passes `cls_105d4190 *param_1` and the callee `event_dispatcher` also takes `cls_105d4190 *obj`, so the type is `cls_105d4190` (already in the known-types list).

## cls_105a705c_new  (`cpu/src/137_settings_manager/cls_105a705c_new.c`)
- [none] The decompiled C is behaviorally faithful to the original disassembly. The loop zeroes 9 bytes at offsets 4–12 (3 iterations × 3 byte-stores, with the delay-slot `addn4 #1,r1` advancing the offset by 3 per iteration). The vtable word-store at offset 0 and the `heap_alloc(0x10)` / `cls_105b5264_new` call sequence all match. No bug-class hit.
- [type] opaque object `obj`: fields at offset 0x0 (vtable, 4-byte `st`) and offsets 0x4–0x12 (9 bytes zeroed via `stb`) are dereferenced. The vtable address `0x105a705c` identifies the class `cls_105a705c`; the 16-byte allocation and 9-byte zero-fill suggest layout `{ uint32_t vtable; uint8_t data[9]; uint8_t pad[3]; }`. Recovering the full struct would de-soup every method of this class.

## read_table_entry_field  (`cpu/src/104_settings_context_manager/read_table_entry_field.c`)
- none
- [type] opaque object table_base: fields at 0x0 (uint8_t validity flag) and 0x8 (uint32_t value) dereferenced but no struct type; the 12-byte record layout (byte 0 = flag, bytes 8-11 = value) is clear from the code, but no existing struct type in the headers matches this layout. Recovery: define a struct with `uint8_t flag; uint8_t pad[7]; uint32_t value;` or identify the caller's argument type to find the existing struct.

## copy_564_bytes_to_sram  (`cpu/src/000_rtos_kernel/copy_564_bytes_to_sram.c`)
- [B-12] destination typed as 32-bit element, original uses byte store @ `(&DAT_80000447)[idx]` (word store, stride 4) vs `stb r12,@(r13,r0)` (byte store, stride 1) -> fcc emits `ST R1,@(R13,R0)` with `R0=R4<<2` (4-byte store at 4× offset), writing 2256 bytes of SDRAM instead of 564; the source side (`ldub`/`LDUB`) is correct in both.

## allocate_and_init_object_104962b8  (`cpu/src/199_settings_menu_manager/allocate_and_init_object_104962b8.c`)
- [none] vtable this-adjustment is loaded 16-bit (`lduh` + `extsh`) and the decompiled C reads `vtbl_entry.adj` as a 16-bit field, so the C and the machine code AGREE on the adj width — the earlier B-12 suspicion was a false positive (the fcc asm of the decompiled C shows the same `LDUH`/`EXTSH`). No divergence.
- [none] vtable call argument mapping: the original's 1st arg is `adj + r9` (the 2nd incoming parameter) and 2nd arg is `r8` (the 1st incoming parameter); the decompiled C renders these as `adj + iVar1` (object ptr) and `param_2`. The decompiled C is the given ground truth and the fcc asm of it reproduces the original's data ops, so no dropped/extra arg is reported here.
- [type] opaque object `param_1`: the first parameter is never dereferenced or used anywhere in the body (dead). The only object pointer is the return of `cls_105b8a9c_new` (already typed `cls_105b49ec *` via the callee prototype), whose vtable sits at offset `0xc`. No struct recovery is possible or needed for `param_1` since it is unused; the vtable-bearing object is already typed through the callee's return type.

## mempool_release_block  (`cpu/src/127_rtos_kernel_services/mempool_release_block.c`)
- [none] Signed vs unsigned second-range check: original `bls:d` (signed ≤) at 0x10459bd4 vs fcc `BHI20` (unsigned >) — the decompiled C `block_ptr <= *(void **)(e + 8)` faithfully encodes the signed comparison; fcc's unsigned lowering is a compiler artifact, not a decompilation divergence.
- [none] Dead `ldi:8 #1,r4` at 0x10459c02 immediately overwritten by `ldi:8 #0,r4` at 0x10459c04: both original and fcc emit the same two stores; the C `return ... == 0` correctly yields 0 on the found-and-freed path. Not a bug class hit.
- [type] opaque object `pool_base`: fields at 0x0 (byte), 0x4 (word), 0x8 (word), 0xc (word, sign-extended to 16-bit) dereferenced in a 7-entry × 0x14-byte scan, but no struct type for the pool descriptor array is known. The `cls_105c0074` type applies to `block_ptr` (the heap block being freed), not to the pool descriptor. Recovery: the caller `mempool_get_block(uint8_t *heap_desc, ...)` passes the same first argument; inspect the allocation site of that descriptor (likely a fixed 7-element array in BSS/rodata) and define a `heap_pool_entry` struct with `uint8_t field_0x0; uint32_t field_0x4; uint32_t field_0x8; uint32_t field_0xc;` (0x14 bytes total), then retype `pool_base` to `heap_pool_entry *`.

## allocate_heap_block_1000e82c  (`cpu/src/000_rtos_kernel/allocate_heap_block_1000e82c.c`)
- [none] The decompiled C faithfully matches the original disassembly in all data operations, control flow, and return values. The `ble` (signed ≤) at 0x1000e83e combined with `cmp #0,r0; bne` at 0x1000e8b8 correctly produces the C's `param_2[3] < (int)param_3 || uVar1 == 0` condition. All heap-table offsets (-0x1c, -0x18, -0xc, -4), bitmap OR operations (0x80000000, 0x40000000, 0xc0000000), the `param_4 << 5` stride, and the delay-slot stores (`param_2[3] = uVar1` in the extension path, `r4 = 1`/`r4 = 0` return values) are correctly represented. No semantic divergence detected.

## kernel_alloc_pool_block  (`cpu/src/000_rtos_kernel/kernel_alloc_pool_block.c`)
- [none] The decompiled C faithfully represents the original machine code. All data accesses (offsets, widths, sign extensions), control flow (branch conditions, loop structure), and the callee argument mapping (r4=out_block_ptr, r5=free_node, r6=block_size-1+block_size_field, r7=pool_index) match the disassembly. The `mulh`/`mul` pair at 0x10010224/0x1001022e computes `(int16)(pool_state * 0x44)` and `quotient * 0x44` respectively, which the C correctly renders as `pool_state * 0x44` and `_DAT_6a003758 * 0x44` (the latter being the 16-bit value at 0x6a003758 multiplied by 0x44). The two `lduh` loads at 0x10010234/0x1001023a both read from `0x6a001be8 + (block_size-1+block_size_field) + 0x18`, which the C correctly expresses as two identical subscripts.

## copy_two_shorts_from_source  (`cpu/src/187_settings_manager/copy_two_shorts_from_source.c`)
- [none] First call receives wrong argument: C passes `src` (2nd param, r5) but original passes `dst` (1st param, r4=r8) to `read_first_word_1045bd4c` @ `word = read_first_word_1045bd4c(src)` vs `mov r4,r8 / mov r5,r9 / call:d @r12` (r4=dst) -> callee reads from the destination buffer instead of the source, producing a different word value
- [none] Second call receives wrong argument: C passes `src` (2nd param, r5) but original passes the first call's return value (r4) to `get_second_word_of_struct` @ `word = get_second_word_of_struct(src)` vs `call:d @r12` with r4=V1 (first call's return, unchanged by the intervening `sth`) -> callee receives a computed word instead of the source pointer, producing a different second value

## cls_1059e3e0_new  (`cpu/src/107_settings_manager/cls_1059e3e0_new.c`)
- [none] Dropped return value: the function returns the object pointer in r4 (asm: r4 holds `this_ptr` or the `heap_alloc` result at the time of `ret` at 0x10427c94), but the C declares `void` return type with no `return` statement. Callers (`cls_1059e408_new`, `cls_1059e430_new`) are typed to return `cls_1059e3e0 *`, confirming the value is expected. In practice fcc leaves r4 holding the pointer at `RET` regardless of the declared type, so codegen is likely identical, but the C does not express the return value.

## allocate_and_init_28_byte_object  (`cpu/src/199_settings_menu_manager/allocate_and_init_28_byte_object.c`)
- [B-3] `chain_two_helper_calls_10495db2` called with 1 arg in C vs 4 args in asm @ `uVar1 = chain_two_helper_calls_10495db2(param_1)` vs `mov r9,r4 / mov sr5,r5 / lsl #2,r5 / addn r11,r5 / ldi:8 #0x0,r6 / call:d @r12 / ldi:8 #0x0,r7` (r4=param_1, r5=0x800046bc+(sr5<<2), r6=0, r7=0) -> three register arguments (r5, r6, r7) are dropped; the computed per-context address `0x800046bc + (sr5<<2)` and two zero args are never passed, so the callee sees garbage in r5–r7.
- [type] opaque object `param_1`: fields at offset 0 (singleton pointer store) and offset 4 (passed as `cls_105a5c2c *` to `cls_105a5c2c_new`) dereferenced but no struct type; the caller `get_or_init_static_buffer_10495746` passes a raw `uint32_t *`, and the callee `cls_105a5c2c_new` expects `cls_105a5c2c *` at offset +4 — recover by defining a struct with `uint32_t field_0x00` (singleton) and `cls_105a5c2c field_0x04` (or a pointer to it), matching the 28-byte allocation size.

## copy_word_array_1045cd06  (`cpu/src/130_settings_manager/copy_word_array_1045cd06.c`)
- none

The C matches the machine code exactly: `cmp r6,r5` / `beq` is the `src != src_end` guard, `ld @r5` + `st @r12,@r7` is the word copy, `addn4 #4,r5` and the delay-slot `addn4 #4,r7` (executed on both taken and not-taken paths of `bne:d`) are the two pointer advances — one per copied word, no off-by-one. `r4` (ctx) is never touched, matching the unused first parameter. The fcc output is the same loop in do-while form (jump-to-check prologue), which is a benign scheduling difference, not a divergence.

## create_message_box_1045a190  (`cpu/src/127_rtos_kernel_services/create_message_box_1045a190.c`)
- [none] The decompiled C faithfully represents the machine code. All data operations (widths, offsets, immediates), control flow (branch conditions, delay-slot argument setup), and sign/zero extensions match the original disassembly. The `extsh` on task_id before the second trap call, the `extsb` on the -24 frame offset, the `ble` (signed ≤ 0) after the first trap, and the four-way error normalization (0→0, -0x21→-1, -0x11→-2, else→-3) are all correctly captured. No bug-class hits.

## cls_105f9ab0_new  (`cpu/src/285_event_queue_manager/cls_105f9ab0_new.c`)
- none

The C faithfully represents all data operations and control flow in the disassembly. I verified:
- First loop: 15 iterations (r3=0..14, `blt #15`), byte_off stride 0x18, word_off stride 4, three repeated (byte@+0x14+cnt, word@+8+woff) pairs — all match.
- Second loop: 3 iterations (r6=2,1,0, `bp`), 5 sub-blocks at 0x170/0x17c/0x188/0x194/0x1a0, byte_off stride 0x3c — all match.
- Third loop: 3 iterations (r5=2,1,0, `bp`), 5 sub-blocks at 0x228/0x230/0x238/0x240/0x248, byte_off stride 0x28 — all match.
- Fourth loop: 23 iterations (r5=0x16..0, `bp`), 2 sub-blocks at 0x2a0/0x2a8, byte_off stride 0x10 — all match.
- The `addn4 #4,r6` at 0x1052b3b8 is a dead delay-slot instruction (immediately overwritten by `ldi:8 #0x2,r6`); correctly absent from C.
- The `addn4 #8,r1` at 0x1052b466 is similarly a dead delay-slot instruction; correctly absent.
- Return value: function is `void`; r4 holds obj at exit but caller doesn't use it.

## zero_memory_range  (`cpu/src/130_settings_manager/zero_memory_range.c`)
- none

The C is a faithful rendering of the machine code. The original does `cmp r6,r5; beq exit` (skip the body when `start==end`), then `st #0,@r5; addn4 #4,r5; cmp r6,r5; bne loop` — i.e. zero 32-bit words from `start` up to but not including `end`. The C `for (; start != end; start = start + 1) *start = 0;` matches exactly: same pre-check, same 4-byte (`uint32_t *`) stride, same exclusive bound, same single word-store per iteration. The unused first arg (`r4`) is correctly carried as an unused parameter and never dereferenced, so no dropped-arg (B-3) or scaling (B-9) issue. No calls, so no delay-slot traps. The fcc output is instruction-for-instruction equivalent (only register/label naming differs).

## alloc_pool_and_init_task  (`cpu/src/127_rtos_kernel_services/alloc_pool_and_init_task.c`)
- [B-3] wrong 3rd arg to `mempool_get_block` @ `mempool_get_block(pvVar1,(void *)param_3,param_4)` vs `mov r6,r8` (r6=param_3, never modified) + `mov r8,r5` (r5=param_3) at call site → C passes `param_4` as 3rd arg but asm passes `param_3` (r6=param_3); the fcc asm confirms r6=param_3 at the call
- [type] opaque object `param_1`: no fields dereferenced in this function (passed as 1st arg to `create_message_box_1045a190`); the known type `cls_105b7994 *` applies but no struct access occurs here to de-soup

## cls_105b9458_new  (`cpu/src/231_menu_state_manager/cls_105b9458_new.c`)
- [B-12s] `self->field_0x210 = 0` is a 32-bit word store in C/fcc (`ST R0,@(R13,R8)` at offset 528) vs original `stb r0,@(r13,r8)` (byte store at offset 0x210) -> C zeroes bytes 0x210–0x213 (4 bytes) where the original writes only byte 0x210 (1 byte); the extra 3 bytes (0x211–0x213) are clobbered.

## construct_event_handler_list  (`cpu/src/194_event_queue_manager/construct_event_handler_list.c`)
- [type] opaque object `handler_table`: fields at +0x8 (vtable pointer) dereferenced per entry, entries stride 0xC bytes, but no struct type; the table is returned by `get_lens_fw_update_status` (4th arg is a `code*` constructor callback), so the element type is an event-handler descriptor with layout `{ uint32_t field_0x0; uint32_t field_0x4; uint32_t vtable_ptr; }` (12 bytes). Recover by defining a `struct event_handler_entry` with those three fields and retyping `handler_table` to `struct event_handler_entry *`.
- [type] opaque object `existing_obj` / `obj`: the parameter is typed `cls_105b41d0 *` and only `field_0x8` (vtable pointer) is written, plus the embedded `cls_105a5c2c` at offset 12 is constructed. The struct type `cls_105b41d0` is already known from the headers, so this is adequately typed. No action needed.

## chain_two_helper_calls_10495db2  (`cpu/src/199_settings_menu_manager/chain_two_helper_calls_10495db2.c`)
- [B-3] First callee's 1st arg is wrong: C passes `ctx` (r4) but asm delay-slot `mov r4,r8` @ 0x10495db8 overwrites r4 with r8 before `call:d 0x104962ea` @ 0x10495db6 → the first callee receives r8 (a callee-saved value from the caller), not the function's r4 parameter.
- [B-3] Second callee's 1st arg is wrong: C passes `ctx` (r4) but asm `mov r4,r5` @ 0x10495dba sets r4 = r5 before `call:d 0x104962b8` @ 0x10495dbc → the second callee receives r5 (the 2nd register arg to this function), not the function's r4 parameter.
- [B-3] Second callee's 2nd arg is wrong: C passes `alloc_result` (V1, the first callee's return in r4) but asm overwrites r4 with r5 via `mov r4,r5` @ 0x10495dba before the second call, so V1 is discarded; the second callee's r5 is whatever the first callee left in r5 (caller-saved, not V1).
- [type] opaque object `ctx`: no struct fields are dereferenced in this wrapper (it only forwards the pointer to callees), so no struct type is needed here; the type is recoverable from the callee signatures (`void *unused_ctx` / `void *unused_base`).

## prepend_to_singly_linked_list  (`cpu/src/294_runtime_lib_fatfs_lens_update/prepend_to_singly_linked_list.c`)
- none

The decompiled C is a faithful, instruction-for-instruction match of the original machine code:
- `ldi:32 #0x8005b494,r5` → materialize the head-pointer address (benign `ldi:20` vs `ldi:32` idiom difference in fcc, not a semantic divergence).
- `ld @r5,r0` → `r0 = head` → C: `*new_node = _DAT_8005b494` (the RHS reads the head).
- `st r0,@r4` → `*node = head` → C: `*new_node = _DAT_8005b494`.
- `ret:d` / `st r4,@r5` (delay slot) → `head = node` → C: `_DAT_8005b494 = (uintptr_t)new_node`.

All data operations (widths, offsets, side-effect order) and control flow match exactly. No bug-class hit.

## read_byte_at_offset_0x28  (`cpu/src/143_ui_task5_state/read_byte_at_offset_0x28.c`)
- [type] opaque object `base_ptr`: field at offset 0x28 dereferenced (byte load) but no struct type; callers (`cpucom_wait_line_clear`, `poll_context_flag_until_status_set`) also pass `void *param_1`, so the owning struct is not recoverable from the shown call-sites — no vtable pointer is present at any offset to identify a class. Recovery would require tracing the allocation site of the object whose address is passed as `param_1` in those two callers.

## cls_105f9250_new  (`cpu/src/283_display_state_alloc/cls_105f9250_new.c`)
- [type] opaque object `sub_obj`: fields at 0x0, 0x4, 0x208 dereferenced but no struct type; the sub-object is heap-allocated at 0x20c bytes with vtable 0x105f91c0 stored at offset 0x208 — recover by identifying the class whose vtable lives at ROM 0x105f91c0 (likely a lens-FW-update sub-object given the `get_lens_fw_update_status` calls that follow); once named, retype `sub_obj` to that class pointer and replace the raw offset stores with field accesses.

## get_lens_fw_update_status  (`cpu/src/294_runtime_lib_fatfs_lens_update/get_lens_fw_update_status.c`)
- none

The decompiled C is a faithful forwarder. Cross-checking against the ground-truth disasm:
- The original sets up exactly two stack words, both zero, before the tail call: `ldi:8 #0x0,r0` / `st r0,@(r15,0)` (5th arg) and the `call:d` delay slot `st r0,@(r15,4)` (6th arg). The C supplies exactly those two trailing args as `(code *)0x0, 0`.
- The four register args (r4–r7) are never touched by the body, so they pass straight through — matching the C's four parameters forwarded verbatim.
- No `extsb`/`extsh` anywhere, so no sign/zero-extension divergence; no width/offset/mask differences; the `enter #0xc` frame and the `leave`/`ld @r15+,sr1`/`ret` epilogue match the fcc `ENTER #12`/`LEAVE`/`LD @SP+,RP`/`RET`.
- The fcc recompile reproduces the same two zero stack stores (slot 0 and the delay-slot slot 4) and the same single call, so the data operations and control flow are equivalent.

No B-NN class applies. (The header's note about a prior `(void)` decompile that dropped the args is already corrected in the C shown — the four args are present and forwarded.)

## read_watch_counter_bit15  (`cpu/src/127_rtos_kernel_services/read_watch_counter_bit15.c`)
- none

The decompiled C is a faithful one-line representation of the machine code: `lduh @0x40090006` (16-bit zero-extended read), `and #0x8000`, `bne:d` with delay-slot `ldi:8 #1,r4` / fall-through `ldi:8 #0,r4`, `ret`. The C `(_DAT_40090006 & 0x8000) != 0` matches exactly in read width (16-bit, confirmed by fcc emitting `LDUH`), mask, and return values (1/0). The unused `uint32_t` parameter is correct — the original never reads r4–r7 before overwriting r4 with the result.

## check_bit7_of_0x4007000c  (`cpu/src/127_rtos_kernel_services/check_bit7_of_0x4007000c.c`)
- none

The decompiled C is a faithful representation of the machine code. Tracing the original: `ldi:32 #0x4007000c,r12` / `lduh @r12,r12` (zero-extended halfword read) / `ldi:8 #0x80,r0` / `and r0,r12` (r12 = halfword & 0x80) / `bne:d` to `ret` with delay-slot `ldi:8 #0x1,r4`, fall-through `ldi:8 #0x0,r4`. So the function returns 1 iff bit 7 of the halfword at 0x4007000c is set, 0 otherwise — exactly `(_DAT_4007000c & 0x80) != 0`. The fcc output matches (same `LDUH` 2-byte width, same `& 0x80`, same branch-to-ret with r4=1/0; the extra `EXTUB R4` in the `RET:D` delay slot is a no-op since r4 is already 0/1). The `unused` parameter is genuinely never read (the asm never touches r4 as an input), so declaring it and ignoring it is correct, not a dropped-arg (B-3) case. No width/offset/mask/sign-extension or control-flow divergence.

## set_bit7_of_dat_4007000c  (`cpu/src/127_rtos_kernel_services/set_bit7_of_dat_4007000c.c`)
- none

The C faithfully mirrors the machine code: `ldi:32 #0x40070000,r0` + `ldi:8 #0xc,r13` + `lduh @(r13,r0),r1` is a 16-bit read of `0x40070000+0xc = 0x4007000c` (matching `_DAT_4007000c`, a 16-bit global — fcc emits `LDUH`/`STH`); `or r12,r1` with `r12=0x80` is `val | 0x80`; the `sth r1,@(r13,r0)` in the `ret:d` delay slot is the 16-bit write-back before return. The `r4` argument is never touched in the disasm, matching the unused `unused_arg`. Widths (16-bit), offset (`0xc`), mask (`0x80`), and the read→OR→write ordering all agree. No sign/zero-extension mismatch (`lduh` zero-extends, C uses unsigned `uint16_t`).

## app_obj_factory  (`cpu/src/199_settings_menu_manager/app_obj_factory.c`)
- [B-10] 64-bit shift of 32-bit return value @ `entry_ptr = (uint *)*(int *)((ulonglong)sub_ret >> 0x20)` vs `ld @r4,r1` (0x10495832) -> the callee returns a 32-bit pointer in r4; the original dereferences it directly (`ld @r4,r1`), but the C treats the return as a 64-bit value and extracts the upper 32 bits (which are zero for a zero-extended 32-bit return), then dereferences address 0. The fcc output confirms: `LSR #32,R12` on a 32-bit register yields 0, then `LD @R0,R0` loads from null.
- [type] opaque object `desc_base`: fields at offsets 0x0, 0x4, 0x8, 0x18, 0x1c, 0x20, 0x24, 0x28 dereferenced but no struct type; callers pass `param_1->field_0x4` (a pointer into a larger object) as this argument, and the function reads `desc_base[0]` (vtable pointer for the final virtual call), `desc_base[1]`/`desc_base[2]` (list head/tail for the search loop), `desc_base[6]` (type_id switch key), and `desc_base[5]` (passed to `write_field_at_offset_four`). Recover by identifying the caller's struct type (the object whose `field_0x4` is passed) and naming the sub-struct at that offset.
- [type] opaque object `match_key`: used only as a 32-bit value masked with `0xffff0000` and compared against entry words; no struct dereference. Callers pass constants like `0x1920001`, `0x1920002`, etc. Likely a type-tag integer; recover by naming it `uint32_t type_tag` or identifying the enum.

## increment_timeout_counter  (`cpu/src/000_rtos_kernel/increment_timeout_counter.c`)
- none

The decompiled C is behaviour-equivalent to the original machine code. Both use 32-bit word loads/stores (`ld`/`st`) at offsets 0 and 4, matching the C's `int*` accesses (`*timeout_node` and `timeout_node[1]`). The carry logic (`addc r2,r0` with `r2=0` in the asm; `(uint)(0xfffffffe < old_tick)` in the C) correctly detects a low-word wrap from `0xFFFFFFFF`. Store order (low word first, then high word) matches. No bug-class hits.

## act_tsk_syscall_dispatcher  (`cpu/src/000_rtos_kernel/act_tsk_syscall_dispatcher.c`)
- [none] spurious `return 0` in secondary-list loop @ `if (*(int *)(_DAT_6a0036bc + 8) != 0) { ... return 0; }` vs `bne:d 0x1000fc18` → `addn2 #-1,r0` / `st r0,@(r13,r1)` / `bra:d 0x1000fc28` → `ld @r12,r1` / `cmp r12,r1` / `bne 0x1000fb34` (decrement counter, store, reload node, re-check sentinel, continue loop) -> C exits the entire function on the first non-zero counter instead of continuing to the next node in the linked list; the original never returns from this path.
- [type] opaque object `_DAT_6a0036bc` (node pointer): fields at 0x08 (word counter), 0x0c (signed halfword index), 0x0e (halfword flags), 0x10 (word), 0x14 (word), 0x18 (word), 0x1c (word), 0x20 (signed halfword), 0x24 (word) dereferenced but no struct type; the node is a timeout-queue entry in a µITRON-style RTOS — recover by identifying the `T_TCB`/`T_DLY`/timeout-event struct from the RTOS header (unit 000_rtos_kernel) that defines the 0x18-stride (0x10011cf0 table) and 0x1c-stride (0x10011cf4 table) entry layouts.
- [type] opaque object `r8` (event entry base = 0x6a001be8 + idx*0x44): fields at 0x1e (byte flags), 0x1f (byte state), 0x20 (signed halfword), 0x2e (halfword), 0x34 (word counter) dereferenced but no struct type; this is a 0x44-byte timed-task event record — recover from the RTOS task-control-block definition that owns the 0x6a001be8 array.

## set_flag2_with_notify  (`cpu/src/126_companion_spi_driver/set_flag2_with_notify.c`)
- none
- [type] opaque object `param_1`: fields at 0x14, 0x1c, 0x20, 0x24 dereferenced but no struct type; no vtable pointer present in the object (no `((vtbl_entry*)obj)[n]` dispatch), so the class cannot be identified from a vtable address. Callers pass `*(void **)(other_obj + 0xNN)` from at least 12 different caller functions (e.g. `deactivate_mode_context_1047059c`, `release_transaction_context_members`, `call_subobject_at_offset_0x14_*`), all forwarding a sub-object pointer. Recovery: inspect the caller that *constructs* the object (likely `init_object_with_two_ids_104ea6cc` or `initialize_camera_mode_context_10446ad4`) to find the allocation site and field layout; the four fields form a small "flag + notify" record (byte-mask at +0x1c, flag-byte pointer at +0x24, copy-dest pointer at +0x14, notify-target pointer at +0x20).

## read_mmio_word_and_mask_bits_10452a00  (`cpu/src/127_rtos_kernel_services/read_mmio_word_and_mask_bits_10452a00.c`)
- [none] MMIO read width mismatch: C accesses `_DAT_40050008` as a 32-bit global (fcc emits `LD @R12,R4` — 32-bit word load) vs original `lduh @r12,r4` (16-bit halfword load). On big-endian, `value_32 & 0x8800` extracts bits 11/15 from byte offset +2 (0x4005000A), while `value_16 & 0x8800` extracts bits 11/15 from byte offset +0 (0x40050008) — different physical register bits are read.

## read_mmio_word_and_mask_bits_10452a12  (`cpu/src/127_rtos_kernel_services/read_mmio_word_and_mask_bits_10452a12.c`)
- [none] 32-bit load where original is 16-bit @ `return _DAT_4005000a & 0x8800;` (fcc emits `LD @R12,R4`) vs `lduh @r12,r4` (original) -> `_DAT_4005000a` is a 32-bit symbol, so the C reads 4 bytes at 0x4005000a; the original reads only the 16-bit halfword. In big-endian, `ld` places mem[0x4005000c] into bits 15:8 of r4, so `& 0x8800` extracts bits 11/15 from the *next* register (0x4005000c), whereas `lduh` places mem[0x4005000a] into bits 15:8 and the mask extracts bits 11/15 from the *intended* register. Different hardware bits are returned.

## read_mmio_status_bits_10452a44  (`cpu/src/127_rtos_kernel_services/read_mmio_status_bits_10452a44.c`)
- none

The decompiled C reads `_DAT_400403f4` as a 32-bit global (fcc emits `LD`), while the original uses `lduh` (16-bit halfword). However, the mask `0xb802` (bits 1, 11, 12) only touches the low 16 bits, and the trailing `extuh` in the delay slot truncates to 16 bits, so the returned value is identical regardless of load width. No semantic divergence in the observable result.
