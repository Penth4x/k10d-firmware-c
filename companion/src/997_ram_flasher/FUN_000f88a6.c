/* @k10d FUN_000f88a6 @ 0x000f88a6
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f88a6(void)
{
  byte bVar1;
  
  bVar1 = IO8(0x501);
  IO8(0x501) = bVar1 | 4;
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0xfb;
  FUN_000f88e8(5);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  FUN_000f88e8(0x30d3);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  FUN_000f88e8(0x30d3);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  return;
}
