/* @k10d FUN_000f8480 @ 0x000f8480
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: stock stores r11 through r12, both left by the caller: observed in a stock update run, r12 = 0x7000 and r11 = 0x482, so the store is 0x82 to 0x7000.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FMCS  (*(volatile unsigned char *)0x00007000)   /* flash control/status */
#define FMWT  (*(volatile unsigned char *)0x00007004)
void FUN_000f8480(void)
{
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tMUL R2,R3");   /* stock: MUL used as a delay */
  FMCS = 0x82;
  __asm("\tMUL R2,R3");
  __asm("\tNOP");
  FMCS = 0x40;
  FMWT = 1;
}
