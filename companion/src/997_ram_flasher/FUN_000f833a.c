/* @k10d FUN_000f833a @ 0x000f833a
 * name: ghidra (companion RAM flasher, d349): stored in flash at 0xf8274, copied to and run at 0x3ec00 by copy_1798_bytes_from_rodata
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

int FUN_000f833a(uint param_1,int param_2)
{
  byte bVar1;
  int iVar2;
  uint uVar3;
  int iVar4;
  
  if (param_1 < 5) {
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x5);
    }
    if (param_2 == 1) {
      FUN_000f867a(param_1);
      FUN_000f8694();
    }
    iVar4 = *(int *)(param_1 * 4 + 0x3f308);
    iVar2 = FUN_000f84a4(iVar4);
    if (param_2 == 1) {
      FUN_000f869c();
    }
    uVar3 = *(uint *)(param_1 * 4 + 0x3f31c) >> 0xc;
    while ((uVar3 != 0 && (iVar2 == 0))) {
      uVar3 = uVar3 - 1;
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(0x5);
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 | 0x80;
      iVar2 = FUN_000f87aa((int)&DAT_0003c100,0x2000);
      if (iVar2 == 0) {
        bVar1 = IO8(0x5);
        while ((bVar1 & 2) != 0) {
          bVar1 = IO8(0x5);
        }
        iVar2 = FUN_000f84e2(iVar4,(int)&DAT_0003c100,0x1000);
        if (iVar2 == 0) {
          if (param_2 == 1) {
            FUN_000f86b8();
          }
          iVar4 = iVar4 + 0x2000;
        }
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
    }
  }
  else {
    iVar2 = 4;
  }
  return iVar2;
}
