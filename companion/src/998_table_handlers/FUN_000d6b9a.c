/* @k10d FUN_000d6b9a @ 0x000d6b9a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6b9a(void)
{
  IO8(0x3c33a) = IO8(0x3c33a) | 0x10;
  return;
}
