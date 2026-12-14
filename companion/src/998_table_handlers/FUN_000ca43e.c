/* @k10d FUN_000ca43e @ 0x000ca43e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca43e(void)
{
  IO8(0x3c479) = IO8(0x3c285);
  IO8(0x3c418) = IO8(0x3c418) | 8;
  update_camera_state_flags();
  return;
}
