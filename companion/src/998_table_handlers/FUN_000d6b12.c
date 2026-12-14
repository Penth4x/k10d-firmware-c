/* @k10d FUN_000d6b12 @ 0x000d6b12
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b12(void)
{
  IO8(0x3c338) = IO8(0x3c338) | 8;
  return;
}
