/*
 * Pentax K10D Milbeaut M-4 (FR60) Cached-ROM Core Benchmark Kernels (K10D_CORE_BENCH=1)
 *
 * Implements Sections A..G of /home/memorai/k10d-bench/k10d_core_bench_spec.md:
 *   - All kernels live in NOR ROM (0x10xxxxxx) with I-cache ON (timed warm on pass 2).
 *   - Pure hand-written FR30 GAS assembly (zero compiler register spills).
 *   - 8x unrolled bodies + exact matched nop controls.
 *   - Each major block in its own .text.<name> section so gen_inplace_gnu_lk.py packs cleanly.
 *
 * FR30 ABI: args in r4, r5, r6, r7; return in r4; callee-saved r8..r14, r15(sp), rp.
 */

/* ============================================================================
 * SECTION A: Instruction Cache (Capacity, Line Size, Miss Fill, Associativity)
 * ============================================================================ */

/* A1: 32 KB straight-line block of 16,384 x (add #1, r1) [2 B each] + loop tail.
 * Call: bench_a1_run(iters, entry_addr) where entry_addr = _bench_a1_end - size_bytes.
 * Loop tail (3 insns): add2 #-1, r4; beq 1f; jmp @r5. */
	.section .text.bench_a1,"ax",@progbits
	.p2align 6
	.globl	_bench_a1_start
	.globl	_bench_a1_end
	.globl	_bench_a1_run
_bench_a1_start:
	.rept	16384
	add	#1, r1
	.endr
_bench_a1_end:
	add2	#-1, r4
	beq	.La1_done
	jmp	@r5
.La1_done:
	mov	r1, r4
	ret

	.section .text.bench_a1_run,"ax",@progbits
	.p2align 4
_bench_a1_run:
	ldi:8	#0, r1
	jmp	@r5

/* A1/A2/A3 loop-tail-only control (identical add2/beq/jmp @r5 with 0 body insns) */
	.section .text.bench_a_ctrl,"ax",@progbits
	.p2align 4
	.globl	_bench_a_ctrl
_bench_a_ctrl:
	ldi:32	#.La_ctrl_loop, r5
.La_ctrl_loop:
	add2	#-1, r4
	beq	.La_ctrl_done
	jmp	@r5
.La_ctrl_done:
	ret

/* Helper macro for strided bra chains: 2-byte bra to next slot + pad nops (never executed) */
.macro BRA_SLOT pad_nops
	bra	1f
	.rept	\pad_nops
	nop
	.endr
1:
.endm

/* A2/A3 stride 16 B across 32 KB (2048 slots x 16 B) */
	.section .text.bench_a2_s16,"ax",@progbits
	.p2align 6
	.globl	_bench_a2_s16_start
	.globl	_bench_a2_s16_end
_bench_a2_s16_start:
	.rept	2048
	BRA_SLOT 7
	.endr
_bench_a2_s16_end:
	add2	#-1, r4
	beq	.La2_16_done
	jmp	@r5
.La2_16_done:
	ret

/* A2/A3 stride 32 B across 32 KB (1024 slots x 32 B) */
	.section .text.bench_a2_s32,"ax",@progbits
	.p2align 6
	.globl	_bench_a2_s32_start
	.globl	_bench_a2_s32_end
_bench_a2_s32_start:
	.rept	1024
	BRA_SLOT 15
	.endr
_bench_a2_s32_end:
	add2	#-1, r4
	beq	.La2_32_done
	jmp	@r5
.La2_32_done:
	ret

/* A2/A3 stride 64 B across 32 KB (512 slots x 64 B) */
	.section .text.bench_a2_s64,"ax",@progbits
	.p2align 6
	.globl	_bench_a2_s64_start
	.globl	_bench_a2_s64_end
_bench_a2_s64_start:
	.rept	512
	BRA_SLOT 31
	.endr
_bench_a2_s64_end:
	add2	#-1, r4
	beq	.La2_64_done
	jmp	@r5
.La2_64_done:
	ret

/* ============================================================================
 * MATCHED NOP CONTROLS (exact same add2 #-1, r4; bne loop with N nops)
 * ============================================================================ */
.macro DEF_NOP_CTRL n
	.section .text.bench_ctrl_n\n,"ax",@progbits
	.p2align 4
	.globl	_bench_ctrl_n\n
_bench_ctrl_n\n:
1:
	.rept	\n
	nop
	.endr
	add2	#-1, r4
	bne	1b
	ret
.endm

DEF_NOP_CTRL 8
DEF_NOP_CTRL 16
DEF_NOP_CTRL 24
DEF_NOP_CTRL 32
DEF_NOP_CTRL 40
DEF_NOP_CTRL 48
DEF_NOP_CTRL 56
DEF_NOP_CTRL 64

/* ============================================================================
 * SECTION B: ALU Latency, Throughput, Shifts/Exts, Wide Immediates
 * ============================================================================ */

/* B1: dependent add chain (16 insns/iter) */
	.section .text.bench_b1_add_dep,"ax",@progbits
	.p2align 4
	.globl	_bench_b1_add_dep
_bench_b1_add_dep:
	ldi:8	#1, r1
	ldi:8	#2, r2
1:
	.rept	8
	add	r1, r2
	add	r2, r1
	.endr
	add2	#-1, r4
	bne	1b
	mov	r1, r4
	ret

/* B2: independent add round-robin r1..r3,r7 (16 insns/iter) */
	.section .text.bench_b2_add_indep,"ax",@progbits
	.p2align 4
	.globl	_bench_b2_add_indep
_bench_b2_add_indep:
	ldi:8	#1, r0
	ldi:8	#0, r1
	ldi:8	#0, r2
	ldi:8	#0, r3
	ldi:8	#0, r7
1:
	.rept	4
	add	r0, r1
	add	r0, r2
	add	r0, r3
	add	r0, r7
	.endr
	add2	#-1, r4
	bne	1b
	add	r2, r1
	add	r3, r1
	add	r7, r1
	mov	r1, r4
	ret

/* B3: shift & extension dependent chains (8 insns/iter each) */
.macro DEF_B3 name, insn
	.section .text.bench_b3_\name,"ax",@progbits
	.p2align 4
	.globl	_bench_b3_\name
_bench_b3_\name:
	ldi:8	#0x55, r1
1:
	.rept	8
	\insn
	.endr
	add2	#-1, r4
	bne	1b
	mov	r1, r4
	ret
.endm

DEF_B3 lsl,   "lsl #1, r1"
DEF_B3 asr,   "asr #1, r1"
DEF_B3 extub, "extub r1"
DEF_B3 extsb, "extsb r1"
DEF_B3 extuh, "extuh r1"
DEF_B3 extsh, "extsh r1"

/* B4: ldi:8 vs ldi:20 vs ldi:32 (8 insns/iter each) */
	.section .text.bench_b4_ldi8,"ax",@progbits
	.p2align 4
	.globl	_bench_b4_ldi8
_bench_b4_ldi8:
1:
	.rept	8
	ldi:8	#0x55, r1
	.endr
	add2	#-1, r4
	bne	1b
	mov	r1, r4
	ret

	.section .text.bench_b4_ldi20,"ax",@progbits
	.p2align 4
	.globl	_bench_b4_ldi20
_bench_b4_ldi20:
1:
	.rept	8
	ldi:20	#0x12345, r1
	.endr
	add2	#-1, r4
	bne	1b
	mov	r1, r4
	ret

	.section .text.bench_b4_ldi32,"ax",@progbits
	.p2align 4
	.globl	_bench_b4_ldi32
_bench_b4_ldi32:
1:
	.rept	8
	ldi:32	#0x12345678, r1
	.endr
	add2	#-1, r4
	bne	1b
	mov	r1, r4
	ret

/* ============================================================================
 * SECTION C: Load-Use Interlock (N=0..3, ld/ldub/lduh, SRAM & SDRAM) + Addr Modes
 * Call: bench_c*(iters, ptr)
 * ============================================================================ */
.macro DEF_LU prefix, ldop, n
	.section .text.bench_\prefix\()_n\n,"ax",@progbits
	.p2align 4
	.globl	_bench_\prefix\()_n\n
_bench_\prefix\()_n\n:
	ldi:8	#0, r2
	ldi:8	#0, r3
1:
	.rept	8
	\ldop	@r5, r1
	.rept	\n
	add	#1, r3
	.endr
	add	r1, r2
	.endr
	add2	#-1, r4
	bne	1b
	add	r3, r2
	mov	r2, r4
	ret
.endm

DEF_LU c1_ld,   ld,   0
DEF_LU c1_ld,   ld,   1
DEF_LU c1_ld,   ld,   2
DEF_LU c1_ld,   ld,   3
DEF_LU c2_ldub, ldub, 0
DEF_LU c2_ldub, ldub, 1
DEF_LU c2_ldub, ldub, 2
DEF_LU c2_ldub, ldub, 3
DEF_LU c2_lduh, lduh, 0
DEF_LU c2_lduh, lduh, 1
DEF_LU c2_lduh, lduh, 2
DEF_LU c2_lduh, lduh, 3

/* C4: Addressing modes (8 loads/iter, no load-use stall — independent dest regs r0..r3) */
	.section .text.bench_c4_base,"ax",@progbits
	.p2align 4
	.globl	_bench_c4_base
_bench_c4_base:
1:
	.rept	2
	ld	@r5, r0
	ld	@r5, r1
	ld	@r5, r2
	ld	@r5, r3
	.endr
	add2	#-1, r4
	bne	1b
	mov	r3, r4
	ret

	.section .text.bench_c4_r13,"ax",@progbits
	.p2align 4
	.globl	_bench_c4_r13
_bench_c4_r13:
	st	r13, @-r15
	mov	r5, r13
	ldi:8	#4, r6
1:
	.rept	2
	ld	@(r13, r6), r0
	ld	@(r13, r6), r1
	ld	@(r13, r6), r2
	ld	@(r13, r6), r3
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, r13
	mov	r3, r4
	ret

	.section .text.bench_c4_r14,"ax",@progbits
	.p2align 4
	.globl	_bench_c4_r14
_bench_c4_r14:
	st	r14, @-r15
	mov	r5, r14
1:
	.rept	2
	ld	@(r14, #4), r0
	ld	@(r14, #4), r1
	ld	@(r14, #4), r2
	ld	@(r14, #4), r3
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, r14
	mov	r3, r4
	ret

/* ============================================================================
 * SECTION D: Multiply (mul/mulu/mulh/muluh, N=0..5) & Signed Divide (div0s..div4s)
 * ============================================================================ */
.macro DEF_MUL prefix, mop, n
	.section .text.bench_\prefix\()_n\n,"ax",@progbits
	.p2align 4
	.globl	_bench_\prefix\()_n\n
_bench_\prefix\()_n\n:
	ldi:20	#0x12345, r1
	ldi:20	#0x07654, r2
	ldi:8	#0, r7
1:
	.rept	8
	\mop	r1, r2
	.rept	\n
	add	#1, r7
	.endr
	mov	mdl, r3
	.endr
	add2	#-1, r4
	bne	1b
	add	r7, r3
	mov	r3, r4
	ret
.endm

DEF_MUL d1_mul,   mul,   0
DEF_MUL d1_mul,   mul,   1
DEF_MUL d1_mul,   mul,   2
DEF_MUL d1_mul,   mul,   3
DEF_MUL d1_mul,   mul,   4
DEF_MUL d1_mul,   mul,   5

DEF_MUL d2_mulu,  mulu,  0
DEF_MUL d2_mulu,  mulu,  1
DEF_MUL d2_mulu,  mulu,  2
DEF_MUL d2_mulu,  mulu,  3
DEF_MUL d2_mulu,  mulu,  4
DEF_MUL d2_mulu,  mulu,  5

DEF_MUL d2_mulh,  mulh,  0
DEF_MUL d2_mulh,  mulh,  1
DEF_MUL d2_mulh,  mulh,  2
DEF_MUL d2_mulh,  mulh,  3
DEF_MUL d2_mulh,  mulh,  4
DEF_MUL d2_mulh,  mulh,  5

DEF_MUL d2_muluh, muluh, 0
DEF_MUL d2_muluh, muluh, 1
DEF_MUL d2_muluh, muluh, 2
DEF_MUL d2_muluh, muluh, 3
DEF_MUL d2_muluh, muluh, 4
DEF_MUL d2_muluh, muluh, 5

/* D3: Full 32-bit signed divide (div0s + 32 x div1 + div2 + div3 + div4s + setup/read = 38 insns x 2 = 76 insns/iter) */
	.section .text.bench_d3_div_full,"ax",@progbits
	.p2align 4
	.globl	_bench_d3_div_full
_bench_d3_div_full:
	ldi:32	#0x12345678, r5
	ldi:20	#0x00123, r6
1:
	.rept	2
	mov	r5, mdl
	div0s	r6
	.rept	32
	div1	r6
	.endr
	div2	r6
	div3
	div4s
	mov	mdl, r3
	.endr
	add2	#-1, r4
	bne	1b
	mov	r3, r4
	ret

	.section .text.bench_d3_div_ctrl,"ax",@progbits
	.p2align 4
	.globl	_bench_d3_div_ctrl
_bench_d3_div_ctrl:
1:
	.rept	76
	nop
	.endr
	add2	#-1, r4
	bne	1b
	ret

/* D3b: pure 32 x div1 step alone (32 insns/iter, paired with bench_ctrl_n32) */
	.section .text.bench_d3_div1_32,"ax",@progbits
	.p2align 4
	.globl	_bench_d3_div1_32
_bench_d3_div1_32:
	ldi:32	#0x12345678, r5
	ldi:20	#0x00123, r6
	mov	r5, mdl
	div0s	r6
1:
	.rept	32
	div1	r6
	.endr
	add2	#-1, r4
	bne	1b
	mov	mdl, r4
	ret

/* ============================================================================
 * SECTION E: Branches (taken/not-taken, delayed/non-delayed), Calls, Indirect
 * ============================================================================ */

/* E1a: beq taken, no delay slot (8 branches/iter, Z=1 maintained by cmp r0,r0?
 * Wait: add2 #-1, r4 modifies Z! So set Z=1 once inside loop via cmp r0,r0
 * OR use bne taken (r4 != 0 during loop, except very last iter!).
 * Even cleaner: put cmp r0, r0 (1 insn) before the 8x block — total 9 insns/iter,
 * and compare against matched 9-nop control! */
	.section .text.bench_ctrl_n9,"ax",@progbits
	.p2align 4
	.globl	_bench_ctrl_n9
_bench_ctrl_n9:
1:
	.rept	9
	nop
	.endr
	add2	#-1, r4
	bne	1b
	ret

	.section .text.bench_ctrl_n17,"ax",@progbits
	.p2align 4
	.globl	_bench_ctrl_n17
_bench_ctrl_n17:
1:
	.rept	17
	nop
	.endr
	add2	#-1, r4
	bne	1b
	ret

/* E1a: beq taken (1 cmp + 8 taken beq = 9 insns/iter) */
	.section .text.bench_e1_beq_taken,"ax",@progbits
	.p2align 4
	.globl	_bench_e1_beq_taken
_bench_e1_beq_taken:
	ldi:8	#0, r0
1:
	cmp	r0, r0
	.rept	8
	beq	2f
	nop
2:
	.endr
	add2	#-1, r4
	bne	1b
	ret

/* E1b: beq not-taken (1 cmp + 8 not-taken beq = 9 insns/iter) */
	.section .text.bench_e1_beq_ntaken,"ax",@progbits
	.p2align 4
	.globl	_bench_e1_beq_ntaken
_bench_e1_beq_ntaken:
	ldi:8	#1, r0
1:
	cmp	#0, r0
	.rept	8
	beq	.Le1_never
	.endr
	add2	#-1, r4
	bne	1b
.Le1_never:
	ret

/* E2a: beq:d taken with useful add #1, r2 in delay slot (1 cmp + 8*(beq:d + add) = 17 insns/iter) */
	.section .text.bench_e2_beqd_taken,"ax",@progbits
	.p2align 4
	.globl	_bench_e2_beqd_taken
_bench_e2_beqd_taken:
	ldi:8	#0, r0
	ldi:8	#0, r2
1:
	cmp	r0, r0
	.rept	8
	beq:d	2f
	add	#1, r2
	nop
2:
	.endr
	add2	#-1, r4
	bne	1b
	mov	r2, r4
	ret

/* E2b: beq:d not-taken with useful add #1, r2 in delay slot (1 cmp + 8*(beq:d + add) = 17 insns/iter) */
	.section .text.bench_e2_beqd_ntaken,"ax",@progbits
	.p2align 4
	.globl	_bench_e2_beqd_ntaken
_bench_e2_beqd_ntaken:
	ldi:8	#1, r0
	ldi:8	#0, r2
1:
	cmp	#0, r0
	.rept	8
	beq:d	.Le2_never
	add	#1, r2
	.endr
	add2	#-1, r4
	bne	1b
.Le2_never:
	mov	r2, r4
	ret

/* E3a: bra (8 insns/iter, paired with bench_ctrl_n8) */
	.section .text.bench_e3_bra,"ax",@progbits
	.p2align 4
	.globl	_bench_e3_bra
_bench_e3_bra:
1:
	.rept	8
	bra	2f
	nop
2:
	.endr
	add2	#-1, r4
	bne	1b
	ret

/* E3b: bra:d + useful add #1, r2 (16 insns/iter, paired with bench_ctrl_n16) */
	.section .text.bench_e3_brad,"ax",@progbits
	.p2align 4
	.globl	_bench_e3_brad
_bench_e3_brad:
	ldi:8	#0, r2
1:
	.rept	8
	bra:d	2f
	add	#1, r2
	nop
2:
	.endr
	add2	#-1, r4
	bne	1b
	mov	r2, r4
	ret

/* E4: call + ret (16 insns/iter) and call:d + ret:d (32 insns/iter) to leaf */
	.section .text.bench_e4_calls,"ax",@progbits
	.p2align 4
	.globl	_bench_e4_call_ret
	.globl	_bench_e4_calld_retd
	.globl	_bench_e5_call_ind
	.globl	_bench_e5_calld_ind
_bench_leaf_ret:
	ret
	.p2align 4
_bench_leaf_retd:
	ret:d
	add	#1, r3

	.p2align 4
_bench_e4_call_ret:
	st	rp, @-r15
1:
	.rept	8
	call	_bench_leaf_ret
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, rp
	ret

	.p2align 4
_bench_e4_calld_retd:
	st	rp, @-r15
	ldi:8	#0, r2
	ldi:8	#0, r3
1:
	.rept	8
	call:d	_bench_leaf_retd
	add	#1, r2
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, rp
	add	r3, r2
	mov	r2, r4
	ret

/* E5a: indirect call @r6 (16 insns/iter) and call:d @r6 (32 insns/iter) */
	.p2align 4
_bench_e5_call_ind:
	st	rp, @-r15
	ldi:32	#_bench_leaf_ret, r6
1:
	.rept	8
	call	@r6
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, rp
	ret

	.p2align 4
_bench_e5_calld_ind:
	st	rp, @-r15
	ldi:32	#_bench_leaf_retd, r6
	ldi:8	#0, r2
	ldi:8	#0, r3
1:
	.rept	8
	call:d	@r6
	add	#1, r2
	.endr
	add2	#-1, r4
	bne	1b
	ld	@r15+, rp
	add	r3, r2
	mov	r2, r4
	ret

/* E5b: indirect jmp @rX (8 jumps/iter across 8 consecutive labels, 8 insns/iter) */
	.section .text.bench_e5_jmp_ind,"ax",@progbits
	.p2align 4
	.globl	_bench_e5_jmp_ind
_bench_e5_jmp_ind:
	stm1	(r8, r9, r10, r11, r12, r13)
	ldi:32	#.Lj1, r5
	ldi:32	#.Lj2, r6
	ldi:32	#.Lj3, r7
	ldi:32	#.Lj4, r8
	ldi:32	#.Lj5, r9
	ldi:32	#.Lj6, r10
	ldi:32	#.Lj7, r11
	ldi:32	#.Lj8, r12
.Lj0:
	jmp	@r5
.Lj1:	jmp	@r6
.Lj2:	jmp	@r7
.Lj3:	jmp	@r8
.Lj4:	jmp	@r9
.Lj5:	jmp	@r10
.Lj6:	jmp	@r11
.Lj7:	jmp	@r12
.Lj8:
	add2	#-1, r4
	bne	.Lj0
	ldm1	(r8, r9, r10, r11, r12, r13)
	ret

/* ============================================================================
 * SECTION F: Multiple Load/Store (stm1/ldm1, stm0/ldm0, st @-r15 / ld @r15+)
 * Call: bench_f*(iters, stack_top_or_0)
 * If r5 != 0, temporarily switches r15 to r5 (on-chip SRAM stack with >=3 KB headroom);
 * if r5 == 0, uses caller's normal SDRAM stack!
 * ============================================================================ */

/* F1/F2: stm1 / ldm1 (1, 4, 7 regs — r8..r14, loop counter in r4) */
.macro DEF_STM1 name, rlist
	.section .text.bench_f_\name,"ax",@progbits
	.p2align 4
	.globl	_bench_f_\name
_bench_f_\name:
	stm1	(r8, r9, r10, r11, r12, r13, r14)
	mov	r15, r7
	cmp	#0, r5
	beq	1f
	mov	r5, r15
1:
	.rept	8
	stm1	(\rlist)
	ldm1	(\rlist)
	.endr
	add2	#-1, r4
	bne	1b
	mov	r7, r15
	ldm1	(r8, r9, r10, r11, r12, r13, r14)
	ret
.endm

DEF_STM1 stm1_1, "r8"
DEF_STM1 stm1_4, "r8, r9, r10, r11"
DEF_STM1 stm1_7, "r8, r9, r10, r11, r12, r13, r14"

/* F1/F2: stm0 / ldm0 (1, 4, 8 regs — r0..r7, loop counter safely in r12!) */
.macro DEF_STM0 name, rlist
	.section .text.bench_f_\name,"ax",@progbits
	.p2align 4
	.globl	_bench_f_\name
_bench_f_\name:
	stm1	(r12, r13)
	mov	r4, r12
	mov	r15, r13
	cmp	#0, r5
	beq	1f
	mov	r5, r15
1:
	.rept	8
	stm0	(\rlist)
	ldm0	(\rlist)
	.endr
	add2	#-1, r12
	bne	1b
	mov	r13, r15
	ldm1	(r12, r13)
	ret
.endm

DEF_STM0 stm0_1, "r0"
DEF_STM0 stm0_4, "r0, r1, r2, r3"
DEF_STM0 stm0_8, "r0, r1, r2, r3, r4, r5, r6, r7"

/* F3: individual st rX,@-r15 / ld @r15+,rX (1, 4, 8 regs, 8x unrolled) */
	.section .text.bench_f_st1,"ax",@progbits
	.p2align 4
	.globl	_bench_f_st1
_bench_f_st1:
	stm1	(r8, r13)
	mov	r15, r13
	cmp	#0, r5
	beq	1f
	mov	r5, r15
1:
	.rept	8
	st	r8, @-r15
	ld	@r15+, r8
	.endr
	add2	#-1, r4
	bne	1b
	mov	r13, r15
	ldm1	(r8, r13)
	ret

	.section .text.bench_f_st4,"ax",@progbits
	.p2align 4
	.globl	_bench_f_st4
_bench_f_st4:
	stm1	(r8, r9, r10, r11, r13)
	mov	r15, r13
	cmp	#0, r5
	beq	1f
	mov	r5, r15
1:
	.rept	8
	st	r8, @-r15
	st	r9, @-r15
	st	r10, @-r15
	st	r11, @-r15
	ld	@r15+, r11
	ld	@r15+, r10
	ld	@r15+, r9
	ld	@r15+, r8
	.endr
	add2	#-1, r4
	bne	1b
	mov	r13, r15
	ldm1	(r8, r9, r10, r11, r13)
	ret

	.section .text.bench_f_st8,"ax",@progbits
	.p2align 4
	.globl	_bench_f_st8
_bench_f_st8:
	stm1	(r12, r13)
	mov	r4, r12
	mov	r15, r13
	cmp	#0, r5
	beq	1f
	mov	r5, r15
1:
	.rept	4
	st	r0, @-r15
	st	r1, @-r15
	st	r2, @-r15
	st	r3, @-r15
	st	r4, @-r15
	st	r5, @-r15
	st	r6, @-r15
	st	r7, @-r15
	ld	@r15+, r7
	ld	@r15+, r6
	ld	@r15+, r5
	ld	@r15+, r4
	ld	@r15+, r3
	ld	@r15+, r2
	ld	@r15+, r1
	ld	@r15+, r0
	.endr
	add2	#-1, r12
	bne	1b
	mov	r13, r15
	ldm1	(r12, r13)
	ret

/* ============================================================================
 * SECTION G: Trampoline to call any C function with r15 on an alternate stack
 *   uint32_t bench_call_on_stack(uint32_t new_sp, void (*fn)(void *), void *arg)
 * Uses callee-saved r8 (NOT caller-saved r13!) to hold the original SDRAM SP!
 * ============================================================================ */
	.section .text.bench_call_on_stack,"ax",@progbits
	.p2align 4
	.globl	_bench_call_on_stack
_bench_call_on_stack:
	st	rp, @-r15
	st	r8, @-r15
	mov	r15, r8
	cmp	#0, r4
	beq	1f
	mov	r4, r15
1:
	mov	r6, r4
	call	@r5
	mov	r8, r15
	ld	@r15+, r8
	ld	@r15+, rp
	ret
