/* @k10d FUN_000ca27c @ 0x000ca27c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca27c(void)
{
  IO8(0x3c3c5) = IO8(0x3c285);
  IO8(0x3c417) = IO8(0x3c417) | 1;
  update_camera_state_flags();
  return;
}
