/* Minimal bare-metal FR30 startup for K10D QEMU unit tests.
 * Loaded at 0x10000000 via `FRN_COMPANION=0 FRN_ENTRY=0x10000000 qemu-system-frn -M k10d -bios`. */
    .section .text.start, "ax"
    .global _start
_start:
    ldi:32  0x80200000, r15

    /* Copy .data from ROM LMA to SDRAM VMA */
    ldi:32  __data_load_start, r4
    ldi:32  __data_start, r5
    ldi:32  __data_end, r6
1:
    cmp     r6, r5
    bge     2f
    ldub    @r4, r0
    stb     r0, @r5
    add     #1, r4
    add     #1, r5
    bra     1b
2:
    /* Zero .bss */
    ldi:32  __bss_start, r5
    ldi:32  __bss_end, r6
    ldi:8   #0, r0
3:
    cmp     r6, r5
    bge     4f
    stb     r0, @r5
    add     #1, r5
    bra     3b
4:
    ldi:32  _main, r12
    call    @r12

/* Halt loop (QEMU exits cleanly at FRN_ETRACE_MAXINSN) */
5:
    bra     5b
