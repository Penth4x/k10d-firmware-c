/* @k10d FUN_000c9d28 @ 0x000c9d28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9d28(void)
{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c284);
  if (0x14 < uVar1) {
    uVar1 = 0x15;
  }
  (*(code *)TBL_000fa2f8[uVar1])();
  return;
}
