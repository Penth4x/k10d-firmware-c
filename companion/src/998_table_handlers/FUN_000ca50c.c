/* @k10d FUN_000ca50c @ 0x000ca50c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca50c(void)
{
  IO8(0x3c3c8) = IO8(0x3c285);
  IO8(0x3c419) = IO8(0x3c419) | 2;
  update_camera_state_flags();
  return;
}
