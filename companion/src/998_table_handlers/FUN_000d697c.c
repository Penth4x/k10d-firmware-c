/* @k10d FUN_000d697c @ 0x000d697c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d697c(void)
{
  IO8(0x3c332) = IO8(0x3c332) | 1;
  return;
}
