/* @k10d FUN_000ca380 @ 0x000ca380
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca380(void)
{
  IO8(0x3c454) = IO8(0x3c285);
  IO8(0x3c417) = IO8(0x3c417) | 0x40;
  update_camera_state_flags();
  return;
}
