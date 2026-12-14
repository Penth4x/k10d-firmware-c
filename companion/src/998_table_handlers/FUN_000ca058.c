/* @k10d FUN_000ca058 @ 0x000ca058
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca058(void)
{
  IO8(0x3c3b3) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 0x40;
  update_camera_state_flags();
  return;
}
