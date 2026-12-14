/* @k10d FUN_000ca148 @ 0x000ca148
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca148(void)
{
  IO8(0x3c3bb) = IO8(0x3c285);
  IO8(0x3c4a4) = IO8(0x3c285);
  IO8(0x3c415) = IO8(0x3c415) | 0x40;
  update_camera_state_flags();
  return;
}
