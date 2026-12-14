/* @k10d FUN_000c9dfe @ 0x000c9dfe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9dfe(void)
{
  IO8(0x3c46e) = IO8(0x3c285);
  IO8(0x3c412) = IO8(0x3c412) | 8;
  update_camera_state_flags();
  return;
}
