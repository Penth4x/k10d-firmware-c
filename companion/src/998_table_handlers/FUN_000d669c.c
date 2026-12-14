/* @k10d FUN_000d669c @ 0x000d669c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d669c(void)
{
  IO8(0x3c331) = IO8(0x3c331) | 0x10;
  return;
}
