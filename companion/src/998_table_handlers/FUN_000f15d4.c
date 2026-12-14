/* @k10d FUN_000f15d4 @ 0x000f15d4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f15d4(void)
{
  IO16(0x3c8c0) = IO16(0x3c284);
  return;
}
