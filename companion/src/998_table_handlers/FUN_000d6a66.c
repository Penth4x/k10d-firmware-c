/* @k10d FUN_000d6a66 @ 0x000d6a66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6a66(void)
{
  IO8(0x3c337) = IO8(0x3c337) | 0x10;
  IO8(0x3c340) = IO8(0x3c284);
  return;
}
