/* @k10d toggle_bit_flags_and_wait_000ee246 @ 0x000ee246
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Saves state, toggles specific bits in multiple global variables, calls helper
 *   functions, waits for a condition, and restores state.
 * summary:
 *   The function saves the values of several global variables (DAT_00000004-0000000c,
 *   DAT_00000401-0000042c) to local variables. It then modifies these globals by clearing
 *   or setting specific bits (e.g., DAT_00000401 & 0xbf, DAT_00000403 | 0xfc). It calls
 *   clear_bit_5_of_dat_00000005, then loops calling increment_counter_and_update_registers
 *   five times. It sets a bit in DAT_0000000a, waits in a loop calling
 *   increment_counter_and_update_registers until bit 2 of DAT_00000005 is set, then waits
 *   until it is cleared. Finally, it calls FUN_000ed6c8 and restores all saved global
 *   values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_bit_flags_and_wait_000ee246(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined1 uVar16;
  byte bVar17;
  
  uVar8 = IO8(0x401);
  uVar1 = IO8(0x1);
  uVar9 = IO8(0x403);
  uVar2 = IO8(0x3);
  uVar10 = IO8(0x404);
  uVar3 = IO8(0x4);
  uVar14 = IO8(0x424);
  uVar11 = IO8(0x405);
  uVar4 = IO8(0x5);
  uVar15 = IO8(0x425);
  uVar12 = IO8(0x406);
  uVar5 = IO8(0x6);
  uVar6 = IO8(0x9);
  uVar13 = IO8(0x40c);
  uVar7 = IO8(0xc);
  uVar16 = IO8(0x42c);
  bVar17 = IO8(0x401);
  IO8(0x401) = bVar17 & 0xbf;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 4;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 8;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 0x10;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 0x20;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 0x40;
  bVar17 = IO8(0x403);
  IO8(0x403) = bVar17 | 0x80;
  bVar17 = IO8(0x424);
  IO8(0x424) = bVar17 & 0xfd;
  bVar17 = IO8(0x425);
  IO8(0x425) = bVar17 & 0x5f;
  bVar17 = IO8(0x405);
  IO8(0x405) = bVar17 | 0xa0;
  bVar17 = IO8(0x42c);
  IO8(0x42c) = bVar17 & 0xe7;
  bVar17 = IO8(0x40c);
  IO8(0x40c) = bVar17 | 0x18;
  bVar17 = IO8(0x424);
  IO8(0x424) = bVar17 & 0xf7;
  bVar17 = IO8(0x404);
  IO8(0x404) = bVar17 | 8;
  bVar17 = IO8(0xb);
  IO8(0xb) = bVar17 | 2;
  IO16(0x3c1e8) = 0;
  clear_bit_5_of_dat_00000005();
  bVar17 = 0;
  do {
    increment_counter_and_update_registers();
    bVar17 = bVar17 + 1;
  } while (bVar17 < 5);
  bVar17 = IO8(0xa);
  IO8(0xa) = bVar17 | 0x80;
  bVar17 = IO8(0x5);
  while ((bVar17 & 4) == 0) {
    increment_counter_and_update_registers();
    bVar17 = IO8(0x5);
  }
  bVar17 = IO8(0x5);
  while ((bVar17 & 4) != 0) {
    increment_counter_and_update_registers();
    bVar17 = IO8(0x5);
  }
  bVar17 = IO8(0xa);
  IO8(0xa) = bVar17 & 0x7f;
  FUN_000ed6c8();
  bVar17 = IO8(0xb);
  IO8(0xb) = bVar17 & 0xfd;
  IO8(0x401) = uVar8;
  IO8(0x1) = uVar1;
  IO8(0x403) = uVar9;
  IO8(0x3) = uVar2;
  IO8(0x404) = uVar10;
  IO8(0x4) = uVar3;
  IO8(0x424) = uVar14;
  IO8(0x405) = uVar11;
  IO8(0x5) = uVar4;
  IO8(0x425) = uVar15;
  IO8(0x406) = uVar12;
  IO8(0x6) = uVar5;
  IO8(0x9) = uVar6;
  IO8(0x40c) = uVar13;
  IO8(0xc) = uVar7;
  IO8(0x42c) = uVar16;
  return;
}
