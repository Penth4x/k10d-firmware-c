/* @k10d FUN_000c9ffe @ 0x000c9ffe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9ffe(void)
{
  IO8(0x3c3b0) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 8;
  update_camera_state_flags();
  return;
}
