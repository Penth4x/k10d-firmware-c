/* @k10d FUN_000f8734 @ 0x000f8734
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f8734(void)
{
  byte bVar1;
  
  IO8(0xc7) = 0;
  IO16(0xc4) = 7;
  bVar1 = IO8(0xc7);
  IO8(0xc7) = bVar1 | 2;
  IO8(0x3c100) = IO8(0xc1);
  IO8(0xc0) = 0;
  IO8(0xc3) = 0x82;
  IO8(0xc2) = 0x13;
  IO8(0x423) = 3;
  return;
}
