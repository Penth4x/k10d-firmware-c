/* Minimal FR30/FR60 libgcc runtime helpers (stand-in for libgcc.a which this
 * GCC mirror build doesn't produce). Compiled with -fleading-underscore so
 * symbols come out as ___divsi3 etc. (matching the triple-underscore refs
 * GCC emits for 32-bit int div/mod on FR30).
 *
 * HISTORY:
 *   v1 (buggy): `return a / b;` — FR30 has no divide instruction, so gcc
 *   lowered the `/` operator to a CALL to __divsi3: the "helpers" recursed
 *   forever (t0 call #611, grow_dynamic_buffer's 0x3552f0 % 0x14 ate the
 *   stack and killed the RTOS).
 *
 *   v2 (software): restoring shift-subtract, 64 insns per division —
 *   correct, host-unit-tested (0x3552f0/0x14 = 174732 rem 0), boots.
 *
 *   v3 (this, d341): FR60 HARDWARE division — the K10D silicon is
 *   FR60-class (stock binary census: 238 div0u/div1 sites) and the manual's
 *   canonical sequence is exactly stock's bytes at 0x1000f7d0:
 *       mov rX, mdl        ; dividend
 *       div0u rY           ; setup (quotient->MDL, remainder->MDH)
 *       div1 rY            ; x32 iterative steps
 *       mov mdl, rZ        ; quotient   (mov mdh, rZ = remainder)
 *   35 insns vs 64. Identical results in qemu-frn (whose div0u models the
 *   complete division, div1 = nop — both models converge on the same
 *   MDL/MDH end state) and on silicon (true iterative semantics per the
 *   FR-ISA manual: each DIV1 is one restoring-division step with quotient
 *   bit into MDL[0], per-step C flag interlock only on back-to-back MD
 *   reads, which this sequence never does).
 *   Signed: stock contains ZERO div0s sites — Softune itself does signed
 *   division as abs + unsigned + sign-fix, so the wrappers mirror that.
 *   Zero divisor: unguarded, matching stock (silicon does not trap; MDL
 *   result is undefined, MDH unchanged — same tolerance class as stock).
 *
 * No /, %, or * operators anywhere outside the asm block. */

static unsigned int fr60_udivrem(unsigned int a, unsigned int b,
                                 unsigned int *rem)
{
    unsigned int q, r;
    /* MDL/MDH are touched only inside this block; the compiler never
     * allocates them (the .md mul patterns use them transiently per-insn),
     * so no clobber entries are needed for them. */
    __asm__ (
        "mov %2, mdl\n\t"
        "div0u %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t" "div1 %3\n\t"
        "mov mdl, %0\n\t"
        "mov mdh, %1"
        : "=r"(q), "=r"(r)
        : "r"(a), "r"(b)
        : "cc");
    if (rem) *rem = r;
    return q;
}

int __divsi3(int a, int b)
{
    unsigned int ua = (a < 0) ? (unsigned int)(-a) : (unsigned int)a;
    unsigned int ub = (b < 0) ? (unsigned int)(-b) : (unsigned int)b;
    unsigned int q = fr60_udivrem(ua, ub, 0);
    if ((a < 0) ^ (b < 0)) return -(int)q;
    return (int)q;
}

int __modsi3(int a, int b)
{
    unsigned int ua = (a < 0) ? (unsigned int)(-a) : (unsigned int)a;
    unsigned int ub = (b < 0) ? (unsigned int)(-b) : (unsigned int)b;
    unsigned int r;
    fr60_udivrem(ua, ub, &r);
    return (a < 0) ? -(int)r : (int)r;
}

unsigned int __udivsi3(unsigned int a, unsigned int b)
{
    return fr60_udivrem(a, b, 0);
}

unsigned int __umodsi3(unsigned int a, unsigned int b)
{
    unsigned int r;
    fr60_udivrem(a, b, &r);
    return r;
}

/* FR-V register clear — no-op on FR30 (the decompiler emitted it for a
 * register-bank clear that has no FR30 equivalent). */
void __frv_reg_unset(void) { }
