/* @k10d FUN_000c9d8e @ 0x000c9d8e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9d8e(void)
{
  byte bVar1;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    bVar1 = 0x40;
  }
  else {
    bVar1 = 0x48;
  }
  IO8(0x3c486) = IO8(0x3c285);
  if (IO8(0x3c285) == 0xff) {
    IO8(0x3c485) = IO8(0x3c3ad);
    BITS8(0x3c410).b6 = 1;
    BITS8(0x3c4db).b4 = 1;
  }
  else {
    if (IO8(0x3c285) < 0x20) {
      IO8(0x3c485) = 0x20;
    }
    else {
      IO8(0x3c485) = IO8(0x3c285);
    }
    if (bVar1 < IO8(0x3c485)) {
      IO8(0x3c485) = bVar1;
    }
    BITS8(0x3c410).b6 = 0;
    BITS8(0x3c4db).b4 = 0;
  }
  BITS8(0x3c412).b2 = 1;
  update_camera_state_flags();
  return;
}
