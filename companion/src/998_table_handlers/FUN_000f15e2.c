/* @k10d FUN_000f15e2 @ 0x000f15e2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f15e2(void)
{
  IO16(0x3c8c2) = IO16(0x3c284);
  IO16(0x3c8c4) = IO16(0x3c286);
  return;
}
