/* @k10d FUN_000f0c36 @ 0x000f0c36
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0c36(void)
{
  uint uVar1;
  uint uVar2;
  
  uVar2 = 0x20;
  uVar1 = 0x20;
  IO8(0x3c2ca) = IO8(0x3c388);
  IO8(0x3c2cb) = IO8(0x3c389);
  IO16(0x3c2cc) = IO16(0x3c38a);
  IO8(0x3c2ce) = IO8(0x3c129);
  do {
    uVar2 = uVar2 - 1 & 0xffff;
    (&DAT_0003c2cf)[uVar2] = (&DAT_0003c100)[uVar2];
  } while (uVar2 != 0);
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    *(undefined1 *)(uVar1 + 0x3c2ef) = (&DAT_0003c140)[uVar1];
  } while (uVar1 != 0);
  return;
}
