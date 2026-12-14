/* @k10d FUN_000ca2b8 @ 0x000ca2b8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca2b8(void)
{
  IO8(0x3c449) = IO8(0x3c285) == '\x01';
  IO8(0x3c417) = IO8(0x3c417) | 4;
  update_camera_state_flags();
  return;
}
