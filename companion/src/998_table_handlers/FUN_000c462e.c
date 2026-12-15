/* @k10d FUN_000c462e @ 0x000c462e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c462e(void)
{
  BITS8(0x3c184).b5 = 1;
  if (((BITS8(0x3c588).b1 != 0)) && ((BITS8(0x3c588).b7 != 0))) {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}
