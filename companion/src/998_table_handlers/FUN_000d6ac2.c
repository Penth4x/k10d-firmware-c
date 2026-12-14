/* @k10d FUN_000d6ac2 @ 0x000d6ac2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6ac2(void)
{
  IO8(0x3c339) = IO8(0x3c339) | 2;
  return;
}
