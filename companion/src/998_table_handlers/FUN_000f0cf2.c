/* @k10d FUN_000f0cf2 @ 0x000f0cf2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0cf2(void)
{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    (&DAT_0003c2ca)[uVar1] = *(undefined1 *)(uVar1 + 0x3c550);
  } while (uVar1 != 0);
  return;
}
