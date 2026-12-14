/* @k10d toggle_bit_in_global_flags @ 0x000df72e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Temporarily sets and clears specific bits in global flag registers while calling helper
 *   functions.
 * summary:
 *   The function saves the state of several global variables (DAT_0003f3xx, DAT_00000401,
 *   _DAT_00000001), modifies bits in DAT_00000400, DAT_0000040a, DAT_00000401, and
 *   _DAT_00000001, and sets values in DAT_0003f3xx. It calls
 *   call_three_times_with_constants, FUN_000ddc7e, clear_bit7_and_notify, and loops calling
 *   accumulate_and_flag_five_values while waiting on bits in DAT_00000005. Finally, it
 *   restores the saved state of the modified globals.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_bit_in_global_flags(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  undefined2 uVar4;
  undefined2 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  byte bVar14;
  
  uVar13 = IO8(0x3f38d);
  uVar12 = IO8(0x3f38c);
  uVar11 = IO8(0x3f38b);
  uVar10 = IO8(0x3f38a);
  uVar9 = IO8(0x3f389);
  uVar8 = IO8(0x3f388);
  uVar7 = IO16(0x3f37c);
  uVar6 = IO16(0x3f37a);
  uVar5 = IO16(0x3f378);
  uVar4 = IO16(0x3f372);
  uVar3 = IO16(0x3f370);
  uVar2 = IO8(0x401);
  uVar1 = IO8(0x1);
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 1;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 2;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 4;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 8;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 0x10;
  bVar14 = IO8(0x400);
  IO8(0x400) = bVar14 & 0xfe;
  bVar14 = IO8(0x40a);
  IO8(0x40a) = bVar14 | 1;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 0x40;
  bVar14 = IO8(0x401);
  IO8(0x401) = bVar14 | 0x80;
  IO16(0x3f378) = 0x200;
  IO16(0x3f37a) = 0x200;
  IO16(0x3f37c) = 0x200;
  IO16(0x3f370) = 0x200;
  IO16(0x3f372) = 0x200;
  IO8(0x3f389) = 0x80;
  IO8(0x3f38b) = 0x80;
  IO8(0x3f38d) = 0x80;
  IO8(0x3f388) = 0x15;
  IO8(0x3f38a) = 0x15;
  IO8(0x3f38c) = 0x15;
  call_three_times_with_constants();
  FUN_000ddc7e();
  clear_bit7_and_notify();
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xf7;
  bVar14 = IO8(0x1);
  IO8(0x1) = bVar14 & 0xef;
  bVar14 = 0;
  do {
    accumulate_and_flag_five_values();
    bVar14 = bVar14 + 1;
  } while (bVar14 < 5);
  bVar14 = IO8(0xa);
  IO8(0xa) = bVar14 | 0x80;
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) == 0) {
    accumulate_and_flag_five_values();
    bVar14 = IO8(0x5);
  }
  bVar14 = IO8(0x5);
  while ((bVar14 & 4) != 0) {
    accumulate_and_flag_five_values();
    bVar14 = IO8(0x5);
  }
  IO16(0x3f370) = uVar3;
  IO16(0x3f372) = uVar4;
  IO16(0x3f378) = uVar5;
  IO16(0x3f37a) = uVar6;
  IO16(0x3f37c) = uVar7;
  IO8(0x3f388) = uVar8;
  IO8(0x3f389) = uVar9;
  IO8(0x3f38a) = uVar10;
  IO8(0x3f38b) = uVar11;
  IO8(0x3f38c) = uVar12;
  IO8(0x3f38d) = uVar13;
  call_three_times_with_constants();
  FUN_000ddc7e();
  IO8(0x401) = uVar2;
  IO8(0x1) = uVar1;
  bVar14 = IO8(0xa);
  IO8(0xa) = bVar14 & 0x7f;
  return;
}
