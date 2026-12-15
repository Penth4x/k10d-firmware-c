/* @k10d FUN_000f876c @ 0x000f876c
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f876c(void)
{
  byte bVar1;
  
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0x82;
  IO8(0xc7) = 0;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfe | 2;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  return;
}
