/* @k10d FUN_000d10a0 @ 0x000d10a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d10a0(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int iVar5;
  
  if (((IO8(0x3ce62) & 8) != 0) && ((IO8(0x3cb80) & 1) == 0)) {
    iVar5 = (int)IO8(0x3cd58);
    uVar3 = iVar5 >> 2;
    if ((IO8(0x3c102) & 7) != 7) {
      uVar3 = (int)IO8(0x3cd57) >> 2;
    }
    if ((IO8(0x3c102) & 7) == 3) {
      uVar3 = 0xf;
    }
    uVar4 = (uint)(IO8(0x3f4b1) >> 4);
    if ((uVar4 != 0) && ((IO8(0x3c101) & 4) != 0)) {
      uVar1 = FUN_000d1156(uVar3,5);
      IO8(0x3ce65) = (byte)uVar1;
      uVar2 = FUN_000d1156(uVar3,iVar5 >> 2);
      IO8(0x3ce66) = (undefined1)uVar2;
      if ((((IO8(0x3ce65) < uVar4) && ((uVar2 & 0xff) < uVar4)) ||
          ((1 < (int)uVar3 && ((int)uVar3 < 4)))) &&
         (IO8(0x3ce01) = IO8(0x3ce01) & 0x7f, (IO8(0x3f2d9) & 8) != 0)) {
        IO8(0x3ce06) = IO8(0x3ce06) | 2;
      }
    }
  }
  return;
}
