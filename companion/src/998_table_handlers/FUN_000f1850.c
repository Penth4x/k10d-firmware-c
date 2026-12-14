/* @k10d FUN_000f1850 @ 0x000f1850
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1850(void)
{
  IO8(0x3c8aa) = IO8(0x3c284);
  return;
}
