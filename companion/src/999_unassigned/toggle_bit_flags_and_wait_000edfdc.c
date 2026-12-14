/* @k10d toggle_bit_flags_and_wait_000edfdc @ 0x000edfdc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets and clears specific bits in global flag variables while polling a status bit with
 *   a delay loop.
 * summary:
 *   The function saves the current state of several global bytes (DAT_00000004-0x0000000b,
 *   DAT_00000401-0x00000427), then modifies them by ORing and ANDing specific bit masks. It
 *   calls clear_bit2_of_dat_00000005, executes a fixed 5-iteration loop calling
 *   increment_counter_and_toggle_flags, and then polls DAT_00000005 bit 2 (value 4) in two
 *   separate while loops, calling increment_counter_and_toggle_flags during the wait.
 *   Finally, it restores the original values of the modified globals and calls
 *   FUN_000ed66c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_bit_flags_and_wait_000edfdc(void)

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
  byte bVar15;
  
  uVar6 = IO8(0x401);
  uVar1 = IO8(0x1);
  uVar7 = IO8(0x402);
  uVar2 = IO8(0x2);
  uVar11 = IO8(0x422);
  uVar8 = IO8(0x404);
  uVar3 = IO8(0x4);
  uVar12 = IO8(0x424);
  uVar9 = IO8(0x406);
  uVar4 = IO8(0x6);
  uVar13 = IO8(0x426);
  uVar10 = IO8(0x407);
  uVar5 = IO8(0x7);
  uVar14 = IO8(0x427);
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 1;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 2;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 8;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 0x10;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 0x20;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 0x40;
  bVar15 = IO8(0x401);
  IO8(0x401) = bVar15 | 0x80;
  bVar15 = IO8(0x402);
  IO8(0x402) = bVar15 | 8;
  bVar15 = IO8(0x402);
  IO8(0x402) = bVar15 | 0x10;
  bVar15 = IO8(0x402);
  IO8(0x402) = bVar15 | 0x20;
  bVar15 = IO8(0x402);
  IO8(0x402) = bVar15 | 0x40;
  bVar15 = IO8(0x6);
  IO8(0x6) = bVar15 | 0x20;
  bVar15 = IO8(0x407);
  IO8(0x407) = bVar15 | 1;
  bVar15 = IO8(0x407);
  IO8(0x407) = bVar15 | 2;
  bVar15 = IO8(0x407);
  IO8(0x407) = bVar15 | 4;
  bVar15 = IO8(0x407);
  IO8(0x407) = bVar15 | 8;
  bVar15 = IO8(0x422);
  IO8(0x422) = bVar15 & 0x97;
  bVar15 = IO8(0x424);
  IO8(0x424) = bVar15 & 0xf7;
  bVar15 = IO8(0x404);
  IO8(0x404) = bVar15 | 8;
  bVar15 = IO8(0xb);
  IO8(0xb) = bVar15 | 1;
  IO16(0x3c1e8) = 0;
  clear_bit2_of_dat_00000005();
  bVar15 = 0;
  do {
    increment_counter_and_toggle_flags();
    bVar15 = bVar15 + 1;
  } while (bVar15 < 5);
  bVar15 = IO8(0xa);
  IO8(0xa) = bVar15 | 0x80;
  bVar15 = IO8(0x5);
  while ((bVar15 & 4) == 0) {
    increment_counter_and_toggle_flags();
    bVar15 = IO8(0x5);
  }
  bVar15 = IO8(0x5);
  while ((bVar15 & 4) != 0) {
    increment_counter_and_toggle_flags();
    bVar15 = IO8(0x5);
  }
  bVar15 = IO8(0xa);
  IO8(0xa) = bVar15 & 0x7f;
  FUN_000ed66c();
  bVar15 = IO8(0xb);
  IO8(0xb) = bVar15 & 0xfe;
  IO8(0x401) = uVar6;
  IO8(0x1) = uVar1;
  IO8(0x402) = uVar7;
  IO8(0x2) = uVar2;
  IO8(0x422) = uVar11;
  IO8(0x404) = uVar8;
  IO8(0x4) = uVar3;
  IO8(0x424) = uVar12;
  IO8(0x406) = uVar9;
  IO8(0x6) = uVar4;
  IO8(0x426) = uVar13;
  IO8(0x407) = uVar10;
  IO8(0x7) = uVar5;
  IO8(0x427) = uVar14;
  return;
}
