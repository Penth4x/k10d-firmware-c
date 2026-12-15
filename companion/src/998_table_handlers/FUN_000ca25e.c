/* @k10d FUN_000ca25e @ 0x000ca25e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca25e(void)
{
  IO8(0x3c3c4) = IO8(0x3c285);
  BITS8(0x3c416).b7 = 1;
  update_camera_state_flags();
  return;
}
