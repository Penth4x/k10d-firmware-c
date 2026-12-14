/* @k10d FUN_000d66c6 @ 0x000d66c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d66c6(void)
{
  IO8(0x3c330) = IO8(0x3c330) | 1;
  return;
}
