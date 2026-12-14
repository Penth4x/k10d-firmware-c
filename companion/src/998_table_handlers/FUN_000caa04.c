/* @k10d FUN_000caa04 @ 0x000caa04
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa04(void)
{
  IO8(0x3c3fc) = IO8(0x3c284);
  return;
}
