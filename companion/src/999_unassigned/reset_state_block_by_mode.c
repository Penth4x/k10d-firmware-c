/* @k10d reset_state_block_by_mode @ 0x000e098a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears a block of state variables based on the value of param_1.
 * summary:
 *   The function branches on param_1 (0, 1, 2, or other) to selectively zero out or modify
 *   a series of global variables in the 0x0003c1xx range. It performs bitwise operations on
 *   _DAT_0003c122 and _DAT_0003c126 and sets _DAT_0003c12a, _DAT_0003c12c, and others to
 *   zero. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void reset_state_block_by_mode(int param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = IO16(0x3c126);
  if (param_1 == 1) {
    IO16(0x3c122) = 0;
  }
  else {
    IO16(0x3c124) = IO16(0x3c126);
    IO16(0x3c126) = 0;
    if (param_1 == 0) {
      IO16(0x3c122) = IO16(0x3c122) & 0xff01;
      if ((uVar1 & 0x11ff) != 8) {
        IO16(0x3c12a) = 0;
      }
    }
    else {
      if (param_1 == 2) {
        IO16(0x3c122) = 0;
      }
      else {
        IO16(0x3c126) = 4;
        if ((uVar1 & 0x80) == 0) {
          uVar2 = 2;
        }
        else {
          uVar2 = 4;
        }
        IO16(0x3c122) = CONCAT11(IO16(0x3c122),uVar2);
      }
      IO16(0x3c12a) = 0;
    }
    if ((IO16(0x3c142) & 0x40) == 0) {
      IO8(0x3c128) = 0;
    }
    IO16(0x3c12c) = 0;
    IO16(0x3c12e) = 0;
    IO16(0x3c130) = 0;
    IO16(0x3c132) = 0;
  }
  if (param_1 != 0) {
    IO8(0x3c107) = 0;
    IO8(0x3c110) = 0xff;
    IO8(0x3c113) = 0;
    IO8(0x3c114) = 0;
    if ((IO16(0x3c124) & 0x11ff) != 8) {
      IO8(0x3c115) = 0;
      IO16(0x3c116) = 0;
    }
    IO16(0x3c118) = 0;
    IO16(0x3c11a) = 0;
    IO16(0x3c11c) = 0;
    IO16(0x3c11e) = 0;
    IO16(0x3c142) = 0;
  }
  return;
}
