/* @k10d FUN_000c9e3a @ 0x000c9e3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9e3a(void)
{
  IO8(0x3c46c) = IO8(0x3c285);
  IO8(0x3c412) = IO8(0x3c412) | 0x20;
  update_camera_state_flags();
  return;
}
