/* @k10d FUN_000ca80e @ 0x000ca80e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca80e(void)
{
  IO8(0x3c3ec) = IO8(0x3c284);
  return;
}
