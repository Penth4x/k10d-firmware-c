/* @k10d FUN_000c9e94 @ 0x000c9e94
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9e94(void)
{
  IO8(0x3c3a5) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 1;
  update_camera_state_flags();
  return;
}
