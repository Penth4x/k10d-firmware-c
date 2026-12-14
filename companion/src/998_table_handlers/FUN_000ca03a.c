/* @k10d FUN_000ca03a @ 0x000ca03a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca03a(void)
{
  IO8(0x3c3b2) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 0x20;
  update_camera_state_flags();
  return;
}
