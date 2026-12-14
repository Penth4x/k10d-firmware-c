/* @k10d FUN_000ca52a @ 0x000ca52a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca52a(void)
{
  if (IO8(0x3c285) != 0xff) {
    IO8(0x3c47f) = IO8(0x3c285);
    IO8(0x3c41a) = IO8(0x3c41a) | 4;
    update_camera_state_flags();
  }
  return;
}
