/* @k10d FUN_000d6b6a @ 0x000d6b6a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b6a(void)
{
  IO8(0x3c33b) = IO8(0x3c33b) | 0x40;
  return;
}
