/* @k10d FUN_000f0f44 @ 0x000f0f44
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0f44(void)
{
  copy_16_halfwords_from_0x3c500();
  IO8(0x3c2ea) = (signed char)((int)(uint)IO16(0x3c056) >> 2);
  IO8(0x3c2eb) = 0;
  return;
}
