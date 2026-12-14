/* @k10d FUN_000f0998 @ 0x000f0998
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0998(void)
{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  if ((IO8(0x3c02b) & 0x10) == 0) {
    uVar3 = 8;
    uVar2 = 0;
    do {
      uVar3 = uVar3 - 1 & 0xffff;
      iVar1 = uVar3 * 2;
      uVar2 = (uVar2 + ((uint)*(ushort *)(iVar1 + 0x3c720) - (uint)*(ushort *)(iVar1 + 0x3c700)) &
              0xffff) + ((uint)*(ushort *)(iVar1 + 0x3c730) - (uint)*(ushort *)(iVar1 + 0x3c710)) &
              0xffff;
    } while (uVar3 != 0);
    IO16(0x3c07c) = (ushort)(uVar2 >> 4);
    IO8(0x3c383) = IO8(0x3c383) & 0xdf;
    if (8 < IO16(0x3c07c)) {
      IO8(0x3c383) = IO8(0x3c383) | 0x20;
    }
  }
  IO8(0x3c2ca) = IO8(0x3c564);
  IO8(0x3c2cb) = IO8(0x3c565);
  IO8(0x3c2cc) = IO8(0x3c566);
  IO8(0x3c2cd) = IO8(0x3c37f);
  IO8(0x3c2ce) = IO8(0x3c380);
  IO8(0x3c2cf) = IO8(0x3c381);
  IO8(0x3c2d0) = IO8(0x3c382);
  IO8(0x3c2d1) = IO8(0x3c383);
  IO8(0x3c2d2) = IO8(0x3c579);
  IO8(0x3c2d3) = IO8(0x3c575);
  IO8(0x3c2d4) = IO8(0x3c576);
  IO8(0x3c2d5) = IO8(0x3c577);
  IO8(0x3c2d6) = IO8(0x3c384);
  IO8(0x3c2d7) = IO8(0x3c385);
  IO8(0x3c2d8) = IO8(0x3c48d);
  IO8(0x3c2d9) = IO8(0x3c386);
  return;
}
