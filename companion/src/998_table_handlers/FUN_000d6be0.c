/* @k10d FUN_000d6be0 @ 0x000d6be0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6be0(void)
{
  IO8(0x3c33d) = IO8(0x3c33d) | 0x40;
  return;
}
