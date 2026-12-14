/* @k10d FUN_000d6ae2 @ 0x000d6ae2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6ae2(void)
{
  IO8(0x3c339) = IO8(0x3c339) | 0x20;
  return;
}
