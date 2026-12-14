/* @k10d FUN_000d6b1a @ 0x000d6b1a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b1a(void)
{
  IO8(0x3c338) = IO8(0x3c338) | 0x10;
  return;
}
