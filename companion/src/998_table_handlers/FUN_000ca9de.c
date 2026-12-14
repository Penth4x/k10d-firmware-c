/* @k10d FUN_000ca9de @ 0x000ca9de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca9de(void)
{
  IO8(0x3c402) = IO8(0x3c284);
  IO8(0x3c403) = IO8(0x3c285);
  return;
}
