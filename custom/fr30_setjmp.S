/* FR30 setjmp / longjmp for freestanding PUC Lua 5.4 (GCC -fleading-underscore).
 * Saves callee-saved registers r8..r13, fp (r14), sp (r15), and rp (9 x 4 = 36 bytes).
 */
	.text
	.p2align 1
	.globl	_setjmp
	.type	_setjmp, @function
_setjmp:
	mov	r4, r1
	st	r8, @r1
	addn	4, r1
	st	r9, @r1
	addn	4, r1
	st	r10, @r1
	addn	4, r1
	st	r11, @r1
	addn	4, r1
	st	r12, @r1
	addn	4, r1
	st	r13, @r1
	addn	4, r1
	st	r14, @r1
	addn	4, r1
	st	r15, @r1
	addn	4, r1
	mov	rp, r2
	st	r2, @r1
	ldi:8	#0, r4
	ret
	.size	_setjmp, .-_setjmp

	.p2align 1
	.globl	_longjmp
	.type	_longjmp, @function
_longjmp:
	mov	r4, r1
	mov	r5, r4
	cmp	#0, r4
	bne	.Lnz
	ldi:8	#1, r4
.Lnz:
	ld	@r1, r8
	addn	4, r1
	ld	@r1, r9
	addn	4, r1
	ld	@r1, r10
	addn	4, r1
	ld	@r1, r11
	addn	4, r1
	ld	@r1, r12
	addn	4, r1
	ld	@r1, r13
	addn	4, r1
	ld	@r1, r14
	addn	4, r1
	ld	@r1, r15
	addn	4, r1
	ld	@r1, r2
	mov	r2, rp
	ret
	.size	_longjmp, .-_longjmp
