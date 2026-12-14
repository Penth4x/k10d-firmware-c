/* @k10d FUN_000c9eb2 @ 0x000c9eb2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9eb2(void)
{
  IO8(0x3c3a6) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 2;
  update_camera_state_flags();
  return;
}
