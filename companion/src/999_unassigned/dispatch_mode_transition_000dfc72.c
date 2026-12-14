/* @k10d dispatch_mode_transition_000dfc72 @ 0x000dfc72
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets state flags and dispatches to one of three handlers based on param_1.
 * summary:
 *   The function saves and restores state in DAT_00000400 and DAT_00000420. It sets several
 *   control bytes (DAT_00000060-67) and then branches on param_1: 0 calls FUN_000dfd2c, 1
 *   calls sync_16_byte_table, and 2 calls set_bit3_of_dat_0003c4bf. It also updates bit 6
 *   of DAT_00000009 based on DAT_0003c4da for modes 1 and 2.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_mode_transition_000dfc72(int param_1,uint32_t param_2)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  if (param_1 == 0) {
    bVar1 = IO8(0x409);
    IO8(0x409) = bVar1 | 0x40;
    bVar1 = IO8(0x9);
    IO8(0x9) = bVar1 & 0xbf;
    bVar1 = IO8(0x409);
    IO8(0x409) = bVar1 | 0x20;
    bVar1 = IO8(0x9);
    IO8(0x9) = bVar1 | 0x20;
  }
  uVar2 = IO8(0x400);
  uVar3 = IO8(0x420);
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x11;
  IO8(0x60) = 4;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 2;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x1f;
  }
  else {
    IO16(0x64) = 1;
  }
  IO8(0x420) = 6;
  bVar1 = IO8(0x67);
  IO8(0x67) = bVar1 | 2;
  if (param_1 == 0) {
    FUN_000dfd2c();
  }
  else if (param_1 == 1) {
    sync_16_byte_table(param_2);
    if ((IO8(0x3c4da) & 0x80) == 0) {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 & 0xbf;
    }
    else {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 | 0x40;
    }
  }
  else if (param_1 == 2) {
    set_bit3_of_dat_0003c4bf(param_2);
    if ((IO8(0x3c4da) & 0x80) == 0) {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 & 0xbf;
    }
    else {
      bVar1 = IO8(0x9);
      IO8(0x9) = bVar1 | 0x40;
    }
  }
  IO8(0x67) = 0;
  IO8(0x400) = uVar2;
  IO8(0x420) = uVar3;
  return;
}
