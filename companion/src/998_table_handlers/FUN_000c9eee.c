/* @k10d FUN_000c9eee @ 0x000c9eee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9eee(void)
{
  IO8(0x3c3a8) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 8;
  update_camera_state_flags();
  return;
}
