/* @k10d FUN_000c9f2a @ 0x000c9f2a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9f2a(void)
{
  IO8(0x3c3aa) = IO8(0x3c285);
  IO8(0x3c413) = IO8(0x3c413) | 0x20;
  update_camera_state_flags();
  return;
}
