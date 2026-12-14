/* @k10d FUN_000ca29a @ 0x000ca29a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca29a(void)
{
  IO8(0x3c3c6) = IO8(0x3c285);
  IO8(0x3c417) = IO8(0x3c417) | 2;
  update_camera_state_flags();
  return;
}
