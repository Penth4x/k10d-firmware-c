/* @k10d FUN_000c9ed0 @ 0x000c9ed0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9ed0(void)
{
  IO8(0x3c3a7) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 4;
  update_camera_state_flags();
  return;
}
