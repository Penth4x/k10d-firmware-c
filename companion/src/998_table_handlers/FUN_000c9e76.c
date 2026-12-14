/* @k10d FUN_000c9e76 @ 0x000c9e76
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9e76(void)
{
  IO8(0x3c3a4) = IO8(0x3c285);
  IO8(0x3c412) = IO8(0x3c412) | 0x80;
  update_camera_state_flags();
  return;
}
