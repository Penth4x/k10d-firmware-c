/* @k10d FUN_000ca16e @ 0x000ca16e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca16e(void)
{
  IO8(0x3c3bc) = IO8(0x3c285);
  BITS8(0x3c415).b7 = 1;
  update_camera_state_flags();
  return;
}
