/* @k10d FUN_000d6ab2 @ 0x000d6ab2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6ab2(void)
{
  IO8(0x3c336) = IO8(0x3c336) | 2;
  return;
}
