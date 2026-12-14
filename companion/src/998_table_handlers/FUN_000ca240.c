/* @k10d FUN_000ca240 @ 0x000ca240
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca240(void)
{
  IO8(0x3c3c3) = IO8(0x3c285);
  IO8(0x3c416) = IO8(0x3c416) | 0x40;
  update_camera_state_flags();
  return;
}
