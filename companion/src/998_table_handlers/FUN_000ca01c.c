/* @k10d FUN_000ca01c @ 0x000ca01c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca01c(void)
{
  IO8(0x3c3b1) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 0x10;
  update_camera_state_flags();
  return;
}
