/* @k10d FUN_000d6a7a @ 0x000d6a7a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6a7a(void)
{
  IO8(0x3c337) = IO8(0x3c337) | 0x20;
  return;
}
