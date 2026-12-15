/* @k10d FUN_000f87aa @ 0x000f87aa
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

undefined4 FUN_000f87aa(int param_1,uint param_2)
{
  byte bVar1;
  signed char cVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined4 uStack_14;
  
  uStack_14 = 0;
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x40;
  IO8(0xc1) = 0;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xbf;
  bVar1 = IO8(0xc0);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0xc0);
  }
  cVar2 = IO8(0xc1);
  bVar1 = IO8(0x5);
  while ((bVar1 & 1) != 0) {
    bVar1 = IO8(0x5);
  }
  if (cVar2 == -0x10) {
    uVar4 = 0;
    if (param_2 != 0) {
      do {
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 | 0x40;
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) == 0) {
          bVar1 = IO8(0x5);
        }
        IO8(0xc1) = 0;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0xbf;
        bVar1 = IO8(0xc0);
        while ((bVar1 & 0x10) == 0) {
          bVar1 = IO8(0xc0);
        }
        uVar3 = IO8(0xc1);
        *(undefined1 *)(uVar4 + param_1) = uVar3;
        bVar1 = IO8(0x5);
        while ((bVar1 & 1) != 0) {
          bVar1 = IO8(0x5);
        }
        uVar4 = uVar4 + 1;
      } while (uVar4 < param_2);
    }
  }
  else {
    uStack_14 = 5;
  }
  return uStack_14;
}
