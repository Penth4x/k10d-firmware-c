/* bits8.h -- single-bit access to a byte, the way the companion's original source did it.
 *
 * fcc911s turns a 1-bit bitfield write into ONE uninterruptible FR bit instruction
 * (BITS8(a).b0 = 1 -> BOR #H'1,@R0;  BITS8(a).b7 = 0 -> BAND #H'7F,@R0), the borl/borh/bandl/bandh
 * all over the stock companion code. A mask expression (*p |= 1) instead compiles to LDUB/OR/STB,
 * which an interrupt can split -- a race the stock code does not have on flag bytes shared by the
 * main loop and the interrupt handlers. Use BITS8 for every single-bit flag update.
 *
 * Bit n is bn (b0 = 0x01 ... b7 = 0x80): fcc allocates bitfields from the most significant bit.
 */
#ifndef BITS8_H
#define BITS8_H

typedef struct {
    unsigned char b7:1, b6:1, b5:1, b4:1, b3:1, b2:1, b1:1, b0:1;
} bits8;

#ifdef __clang_analyzer__
/* Opaque MMIO helper for clang-analyzer: prevents false-positive NullDereference on
   FR30 Port-0 (0x0000) absolute addresses while keeping real null-pointer checks active. */
extern volatile void *__k10d_mmio_addr(unsigned long addr);
#define BITS8(addr)  (*(volatile bits8 *)__k10d_mmio_addr((unsigned long)(addr)))
#define IO8(addr)    (*(volatile unsigned char *)__k10d_mmio_addr((unsigned long)(addr)))
#define IO16(addr)   (*(volatile unsigned short *)__k10d_mmio_addr((unsigned long)(addr)))
#define IO32(addr)   (*(volatile unsigned long *)__k10d_mmio_addr((unsigned long)(addr)))
#else
#define BITS8(addr)  (*(volatile bits8 *)(addr))
#define IO8(addr)    (*(volatile unsigned char *)(addr))
#define IO16(addr)   (*(volatile unsigned short *)(addr))
#define IO32(addr)   (*(volatile unsigned long *)(addr))
#endif

#endif
