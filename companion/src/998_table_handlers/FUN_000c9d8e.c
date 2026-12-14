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
  
  if ((IO8(0x3f324) & 0x80) == 0) {
    bVar1 = 0x40;
  }
  else {
    bVar1 = 0x48;
  }
  IO8(0x3c486) = IO8(0x3c285);
  if (IO8(0x3c285) == 0xff) {
    IO8(0x3c485) = IO8(0x3c3ad);
    IO8(0x3c410) = IO8(0x3c410) | 0x40;
    IO8(0x3c4db) = IO8(0x3c4db) | 0x10;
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
    IO8(0x3c410) = IO8(0x3c410) & 0xbf;
    IO8(0x3c4db) = IO8(0x3c4db) & 0xef;
  }
  IO8(0x3c412) = IO8(0x3c412) | 4;
  update_camera_state_flags();
  return;
}
