/* @k10d FUN_000ca9c6 @ 0x000ca9c6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca9c6(void)
{
  IO8(0x3c400) = IO8(0x3c284);
  IO8(0x3c401) = IO8(0x3c285);
  return;
}
