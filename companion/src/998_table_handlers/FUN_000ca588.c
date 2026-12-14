/* @k10d FUN_000ca588 @ 0x000ca588
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca588(void)
{
  ushort uVar1;
  
  uVar1 = CONCAT11(IO8(0x3c285),IO8(0x3c286));
  if (uVar1 == 0x20) {
    IO8(0x3c469) = 6;
    goto LAB_000ca642;
  }
  if (uVar1 < 0x21) {
    if (uVar1 == 4) {
      IO8(0x3c469) = 3;
      goto LAB_000ca642;
    }
    if (uVar1 < 5) {
      if (uVar1 == 1) {
        IO8(0x3c469) = 1;
        goto LAB_000ca642;
      }
      if (uVar1 == 2) {
        IO8(0x3c469) = 2;
        goto LAB_000ca642;
      }
    }
    else {
      if (uVar1 == 8) {
        IO8(0x3c469) = 4;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x10) {
        IO8(0x3c469) = 5;
        goto LAB_000ca642;
      }
    }
  }
  else {
    if (uVar1 == 0x100) {
      IO8(0x3c469) = 9;
      goto LAB_000ca642;
    }
    if (uVar1 < 0x101) {
      if (uVar1 == 0x40) {
        IO8(0x3c469) = 7;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x80) {
        IO8(0x3c469) = 8;
        goto LAB_000ca642;
      }
    }
    else {
      if (uVar1 == 0x200) {
        IO8(0x3c469) = 10;
        goto LAB_000ca642;
      }
      if (uVar1 == 0x400) {
        IO8(0x3c469) = 0xb;
        goto LAB_000ca642;
      }
    }
  }
  IO8(0x3c469) = 6;
LAB_000ca642:
  IO8(0x3c41b) = IO8(0x3c41b) | 0x40;
  update_camera_state_flags();
  return;
}
