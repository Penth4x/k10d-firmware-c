/* @k10d FUN_000d6b82 @ 0x000d6b82
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b82(void)
{
  IO8(0x3c33a) = IO8(0x3c33a) | 2;
  return;
}
