/* @k10d FUN_000c9ca6 @ 0x000c9ca6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9ca6(void)
{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c284);
  if (0x3c < uVar1) {
    uVar1 = 0x3d;
  }
  (*(code *)TBL_000fa200[uVar1])();
  return;
}
