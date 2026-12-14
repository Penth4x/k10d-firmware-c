/* @k10d FUN_000f12e8 @ 0x000f12e8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f12e8(void)
{
  if ((IO8(0x3c33d) & 4) != 0) {
    clamp_accumulated_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfb;
    FUN_000d6476();
  }
  return;
}
