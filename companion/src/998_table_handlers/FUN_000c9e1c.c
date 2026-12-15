/* @k10d FUN_000c9e1c @ 0x000c9e1c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9e1c(void)
{
  IO8(0x3c48f) = IO8(0x3c285);
  BITS8(0x3c412).b4 = 1;
  update_camera_state_flags();
  return;
}
