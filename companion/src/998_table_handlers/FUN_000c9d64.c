/* @k10d FUN_000c9d64 @ 0x000c9d64
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9d64(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c442) = IO8(0x3c285);
    IO8(0x3c412) = IO8(0x3c412) | 2;
    update_camera_state_flags();
  }
  return;
}
