/* @k10d FUN_000f8422 @ 0x000f8422
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f8422(void)
{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 1) != 0) {
    FUN_000f85fe();
    bVar1 = IO8(0x2);
    if ((bVar1 & 0x80) != 0) {
      uVar2 = 0;
    }
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return uVar2;
}
