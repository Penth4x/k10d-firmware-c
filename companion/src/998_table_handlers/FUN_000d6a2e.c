/* @k10d FUN_000d6a2e @ 0x000d6a2e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6a2e(void)
{
  IO8(0x3c334) = IO8(0x3c334) | 0x20;
  return;
}
