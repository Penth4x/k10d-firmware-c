/* @k10d FUN_000ca47c @ 0x000ca47c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca47c(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c489) = IO8(0x3c285);
    IO8(0x3c418) = IO8(0x3c418) | 0x20;
    update_camera_state_flags();
  }
  return;
}
