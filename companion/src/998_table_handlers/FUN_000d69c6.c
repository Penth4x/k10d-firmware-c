/* @k10d FUN_000d69c6 @ 0x000d69c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d69c6(void)
{
  IO8(0x3c335) = IO8(0x3c335) | 1;
  return;
}
