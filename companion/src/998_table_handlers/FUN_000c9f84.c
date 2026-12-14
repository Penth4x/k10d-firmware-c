/* @k10d FUN_000c9f84 @ 0x000c9f84
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9f84(void)
{
  IO8(0x3c3ad) = IO8(0x3c285);
  IO8(0x3c414) = IO8(0x3c414) | 1;
  if (IO8(0x3c486) == 0xff) {
    IO8(0x3c485) = IO8(0x3c285);
    IO8(0x3c410) = IO8(0x3c410) | 0x40;
    IO8(0x3c4db) = IO8(0x3c4db) | 0x10;
  }
  update_camera_state_flags();
  return;
}
