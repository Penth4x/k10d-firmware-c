/* @k10d FUN_000f0da2 @ 0x000f0da2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0da2(void)
{
  IO16(0x3c2ca) = IO16(0x3f3ec);
  IO16(0x3c2cc) = IO16(0x3f3ee);
  return;
}
