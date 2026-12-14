/* @k10d FUN_000ca1e6 @ 0x000ca1e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca1e6(void)
{
  IO8(0x3c3bf) = IO8(0x3c285);
  IO8(0x3c416) = IO8(0x3c416) | 8;
  update_camera_state_flags();
  return;
}
