/* @k10d FUN_000c9fc2 @ 0x000c9fc2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9fc2(void)
{
  IO8(0x3c3ae) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 2;
  update_camera_state_flags();
  return;
}
