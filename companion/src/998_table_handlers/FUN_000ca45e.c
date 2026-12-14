/* @k10d FUN_000ca45e @ 0x000ca45e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca45e(void)
{
  IO8(0x3c47c) = IO8(0x3c285);
  IO8(0x3c418) = IO8(0x3c418) | 0x10;
  update_camera_state_flags();
  return;
}
