/* @k10d FUN_000ca554 @ 0x000ca554
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca554(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c482) = IO8(0x3c285);
    IO8(0x3c490) = IO8(0x3c286);
    IO8(0x3c41a) = IO8(0x3c41a) | 8;
    update_camera_state_flags();
  }
  return;
}
