/* @k10d FUN_000d6afa @ 0x000d6afa
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6afa(void)
{
  IO8(0x3c338) = IO8(0x3c338) | 1;
  return;
}
