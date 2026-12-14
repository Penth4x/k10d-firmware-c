/* @k10d increment_counter_and_update_registers @ 0x000ee3e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Increments a global counter, conditionally calls three sub-functions at specific
 *   values, and writes a sequence of values to a block of globals.
 * summary:
 *   The function increments _DAT_0003c1e8 and checks for values 5, 10, 15, and 20 to
 *   trigger calls to clear_bit3_of_dat_00000005, FUN_000ed6c8, and
 *   clear_bit_5_of_dat_00000005. It then performs two sets of bitwise OR and AND operations
 *   on globals DAT_00000003 through DAT_0000000c, calling busy_wait_on_mode_flag(0x1ef)
 *   after each set. The specific roles of the globals and callees are not determinable from
 *   the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void increment_counter_and_update_registers(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
  if (IO16(0x3c1e8) == 5) {
    clear_bit3_of_dat_00000005();
  }
  if (IO16(0x3c1e8) == 10) {
    FUN_000ed6c8();
  }
  if (IO16(0x3c1e8) == 0xf) {
    clear_bit_5_of_dat_00000005();
  }
  if (IO16(0x3c1e8) == 0x14) {
    IO16(0x3c1e8) = 0;
    FUN_000ed6c8();
  }
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 3;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 | 0x54;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x80;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 | 0x54;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0x5b;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 4;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x1f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x50;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xf;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x50;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x20;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 & 0xe7;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 | 0x10;
  busy_wait_on_mode_flag(0x1ef);
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 3;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 | 0xa8;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 & 0x80;
  bVar1 = IO8(0x4);
  IO8(0x4) = bVar1 | 0x2a;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0x5b;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0xa0;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x1f;
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0xb0;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 & 0xf;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0xa0;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0xdf;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 & 0xe7;
  bVar1 = IO8(0xc);
  IO8(0xc) = bVar1 | 8;
  busy_wait_on_mode_flag(0x1ef);
  return;
}
