/* @k10d FUN_000ca4d0 @ 0x000ca4d0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca4d0(void)
{
  IO8(0x3c4a5) = IO8(0x3c285);
  IO8(0x3c418) = IO8(0x3c418) | 0x80;
  update_camera_state_flags();
  return;
}
