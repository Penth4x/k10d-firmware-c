/* @k10d FUN_000d6678 @ 0x000d6678
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6678(void)
{
  IO8(0x3c331) = IO8(0x3c331) | 4;
  toggle_bit3_with_callback();
  return;
}
