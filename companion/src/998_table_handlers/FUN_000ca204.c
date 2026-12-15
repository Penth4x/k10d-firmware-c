/* @k10d FUN_000ca204 @ 0x000ca204
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca204(void)
{
  IO8(0x3c3c1) = IO8(0x3c285);
  BITS8(0x3c416).b4 = 1;
  update_camera_state_flags();
  return;
}
