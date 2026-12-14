/* @k10d FUN_000d69b6 @ 0x000d69b6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d69b6(void)
{
  IO8(0x3c332) = IO8(0x3c332) | 0x40;
  return;
}
