/* @k10d FUN_000ca39e @ 0x000ca39e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca39e(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c458) = IO8(0x3c285);
    IO8(0x3c417) = IO8(0x3c417) | 0x80;
    update_camera_state_flags();
  }
  return;
}
