/* @k10d FUN_000f0c94 @ 0x000f0c94
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0c94(void)
{
  uint uVar1;
  
  uVar1 = 0x13;
  IO8(0x3c2ca) = IO8(0x3c38c);
  IO8(0x3c2cb) = IO8(0x3c38d);
  IO8(0x3c2cc) = IO8(0x3c38e);
  IO8(0x3c2cd) = (undefined1)IO16(0x3c6f0);
  IO16(0x3c2ce) = IO16(0x3c56c);
  IO16(0x3c2d0) = IO16(0x3c56e);
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2d2)[uVar1] = (&DAT_0003c180)[uVar1];
  } while (uVar1 != 0);
  return;
}
