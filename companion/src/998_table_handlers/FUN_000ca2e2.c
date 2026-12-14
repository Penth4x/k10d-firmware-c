/* @k10d FUN_000ca2e2 @ 0x000ca2e2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca2e2(void)
{
  if (IO8(0x3c285) == '\x01') {
    IO8(0x3c449) = 2;
  }
  else if (IO8(0x3c285) == '\x02') {
    IO8(0x3c449) = 3;
  }
  else {
    IO8(0x3c449) = 0;
  }
  IO8(0x3c417) = IO8(0x3c417) | 8;
  update_camera_state_flags();
  return;
}
