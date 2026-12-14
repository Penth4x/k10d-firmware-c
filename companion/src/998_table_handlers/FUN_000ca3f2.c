/* @k10d FUN_000ca3f2 @ 0x000ca3f2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca3f2(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c460) = IO8(0x3c285);
    IO8(0x3c418) = IO8(0x3c418) | 2;
    update_camera_state_flags();
  }
  return;
}
