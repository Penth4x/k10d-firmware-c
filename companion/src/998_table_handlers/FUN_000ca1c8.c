/* @k10d FUN_000ca1c8 @ 0x000ca1c8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca1c8(void)
{
  IO8(0x3c3c0) = IO8(0x3c285);
  IO8(0x3c416) = IO8(0x3c416) | 4;
  update_camera_state_flags();
  return;
}
