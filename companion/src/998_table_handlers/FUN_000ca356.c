/* @k10d FUN_000ca356 @ 0x000ca356
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca356(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c44d) = IO8(0x3c285);
    IO8(0x3c417) = IO8(0x3c417) | 0x20;
    update_camera_state_flags();
  }
  return;
}
