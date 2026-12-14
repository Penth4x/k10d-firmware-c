/* @k10d FUN_000d6a46 @ 0x000d6a46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6a46(void)
{
  IO8(0x3c337) = IO8(0x3c337) | 1;
  return;
}
