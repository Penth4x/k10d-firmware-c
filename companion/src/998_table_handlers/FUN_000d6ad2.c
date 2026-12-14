/* @k10d FUN_000d6ad2 @ 0x000d6ad2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6ad2(void)
{
  IO8(0x3c339) = IO8(0x3c339) | 8;
  return;
}
