/* @k10d FUN_000c9f0c @ 0x000c9f0c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9f0c(void)
{
  IO8(0x3c3a9) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 0x10;
  update_camera_state_flags();
  return;
}
