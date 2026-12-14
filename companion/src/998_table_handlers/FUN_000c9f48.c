/* @k10d FUN_000c9f48 @ 0x000c9f48
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9f48(void)
{
  IO8(0x3c3ab) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 0x40;
  update_camera_state_flags();
  return;
}
