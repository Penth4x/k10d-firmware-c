/* @k10d FUN_000d699e @ 0x000d699e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d699e(void)
{
  IO8(0x3c332) = IO8(0x3c332) | 8;
  return;
}
