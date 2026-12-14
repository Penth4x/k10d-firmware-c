/* @k10d FUN_000d668a @ 0x000d668a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d668a(void)
{
  IO8(0x3c331) = IO8(0x3c331) | 8;
  FUN_000ca77e();
  return;
}
