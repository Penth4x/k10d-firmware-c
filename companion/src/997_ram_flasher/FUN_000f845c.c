/* @k10d FUN_000f845c @ 0x000f845c
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * Written by hand from stock: the decompile lost the first write (3 to 0x7004) and the delays; stock writes r11, which FUN_000f8274 holds at 0x482 (observed: the byte store writes 0x82).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#define FMCS  (*(volatile unsigned char *)0x00007000)   /* flash control/status */
#define FMWT  (*(volatile unsigned char *)0x00007004)
void FUN_000f845c(void)
{
  FMWT = 3;
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tNOP");
  __asm("\tMUL R2,R3");   /* stock: MUL used as a delay */
  FMWT = 0x82;
  __asm("\tMUL R2,R3");
  __asm("\tNOP");
  FMCS = 0x42;
}
