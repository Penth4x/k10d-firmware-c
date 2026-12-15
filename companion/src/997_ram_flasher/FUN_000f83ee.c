/* @k10d FUN_000f83ee @ 0x000f83ee
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f83ee(int param_1)
{
  byte bVar1;
  
  if (param_1 == 1) {
    FUN_000f86a4();
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  FUN_000f8832();
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return 0;
}
