/* @k10d FUN_000d693c @ 0x000d693c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d693c(void)
{
  IO8(0x3c333) = IO8(0x3c333) | 1;
  return;
}
