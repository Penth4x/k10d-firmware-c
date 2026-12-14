/* @k10d FUN_000d66ea @ 0x000d66ea
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d66ea(void)
{
  IO8(0x3c330) = IO8(0x3c330) | 8;
  toggle_bit5_of_dat_0003c410();
  return;
}
