/* @k10d FUN_000ca12a @ 0x000ca12a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca12a(void)
{
  IO8(0x3c3ba) = IO8(0x3c285);
  IO8(0x3c415) = IO8(0x3c415) | 0x20;
  update_camera_state_flags();
  return;
}
