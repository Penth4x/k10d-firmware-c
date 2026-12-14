/* @k10d FUN_000d6bb8 @ 0x000d6bb8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6bb8(void)
{
  IO8(0x3c33d) = IO8(0x3c33d) | 2;
  return;
}
