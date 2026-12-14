/* @k10d FUN_000caa20 @ 0x000caa20
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa20(void)
{
  IO8(0x3c3fe) = IO8(0x3c284);
  return;
}
