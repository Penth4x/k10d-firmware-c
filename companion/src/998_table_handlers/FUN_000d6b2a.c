/* @k10d FUN_000d6b2a @ 0x000d6b2a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b2a(void)
{
  IO8(0x3c338) = IO8(0x3c338) | 0x40;
  return;
}
