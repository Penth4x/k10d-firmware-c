/* @k10d FUN_000ca10c @ 0x000ca10c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca10c(void)
{
  IO8(0x3c3b9) = IO8(0x3c285);
  IO8(0x3c415) = IO8(0x3c415) | 0x10;
  update_camera_state_flags();
  return;
}
