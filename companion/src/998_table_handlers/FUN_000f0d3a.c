/* @k10d FUN_000f0d3a @ 0x000f0d3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0d3a(void)
{
  int iVar1;
  uint uVar2;
  
  uVar2 = 8;
  do {
    uVar2 = uVar2 - 1 & 0xffff;
    iVar1 = uVar2 * 2;
    *(short *)(&DAT_0003c2ca + uVar2 * 4) =
         *(short *)(iVar1 + 0x3c720) - *(short *)(iVar1 + 0x3c700);
    *(short *)(&DAT_0003c2ca + (iVar1 + 1) * 2) =
         *(short *)(iVar1 + 0x3c730) - *(short *)(iVar1 + 0x3c710);
  } while (uVar2 != 0);
  return;
}
