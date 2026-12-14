/* @k10d FUN_000c47ee @ 0x000c47ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c47ee(void)
{
  IO8(0x3c185) = IO8(0x3c185) | 0xa0;
  return;
}
