/* @k10d increment_counter_and_toggle_flags @ 0x000ee14c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Increments a global counter, calls specific functions at thresholds 5, 10, 15, and 20,
 *   and toggles bits in several global variables.
 * summary:
 *   The function increments _DAT_0003c1e8 and invokes clear_bit1_of_dat_00000005,
 *   FUN_000ed66c, or clear_bit2_of_dat_00000005 when the counter reaches 5, 10, or 15
 *   respectively. At 20, it resets the counter to 0 and calls FUN_000ed66c. It then
 *   manipulates bits in bRam00000000 and several DAT_0000000x globals, calling
 *   busy_wait_on_mode_flag(0x1ef) twice during the process.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void increment_counter_and_toggle_flags(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
  if (IO16(0x3c1e8) == 5) {
    clear_bit1_of_dat_00000005();
  }
  if (IO16(0x3c1e8) == 10) {
    FUN_000ed66c();
  }
  if (IO16(0x3c1e8) == 0xf) {
    clear_bit2_of_dat_00000005();
  }
  if (IO16(0x3c1e8) == 0x14) {
    IO16(0x3c1e8) = 0;
    FUN_000ed66c();
  }
  BITS8(0x0).b7 = 0;
  IO8(0x1) = 0;
  IO8(0x1) = 0x51;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0x84;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 0x51;
  BITS8(0x4).b3 = 1;
  BITS8(0x6).b4 = 1;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 & 0xf0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 | 5;
  busy_wait_on_mode_flag(0x1ef);
  BITS8(0x0).b7 = 1;
  IO8(0x1) = 0;
  IO8(0x1) = 0xaa;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0x84;
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 | 0x2a;
  BITS8(0x4).b3 = 0;
  BITS8(0x6).b4 = 0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 & 0xf0;
  bVar1 = IO8(0x7);
  IO8(0x7) = bVar1 | 10;
  busy_wait_on_mode_flag(0x1ef);
  return;
}
