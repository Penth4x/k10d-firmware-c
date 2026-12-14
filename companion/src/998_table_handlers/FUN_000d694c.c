/* @k10d FUN_000d694c @ 0x000d694c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d694c(void)
{
  IO8(0x3c333) = IO8(0x3c333) | 4;
  return;
}
