/* @k10d FUN_000d66b4 @ 0x000d66b4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d66b4(void)
{
  IO8(0x3c331) = IO8(0x3c331) | 0x80;
  toggle_bit4_around_call();
  return;
}
