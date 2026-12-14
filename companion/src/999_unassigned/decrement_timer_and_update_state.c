/* @k10d decrement_timer_and_update_state @ 0x000efa8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decrements a counter and adjusts a secondary value based on comparisons with stored
 *   limits, transitioning state flags when the counter reaches zero.
 * summary:
 *   The function decrements _DAT_0003c1fc. If specific conditions are met (DAT_0003c1fe ==
 *   4), it compares DAT_0003f3e2 against _DAT_0003c1fc and DAT_0003f3c4 to increment or
 *   decrement DAT_0003c1ff, storing results in _DAT_0000014a and _DAT_0000014c. When
 *   _DAT_0003c1fc reaches 0, it branches on DAT_0003c1fe (2, 4, or 5) to call helper
 *   functions and update state flags like DAT_0003c1fe and DAT_0003c1eb.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void decrement_timer_and_update_state(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if ((IO8(0x3f3e2) != 0) && (IO8(0x3c1fe) == '\x04')) {
    if ((uint)IO8(0x3f3e2) * 2 < (uint)IO8(0x3f3c4)) {
      if (IO8(0x3f3e2) < IO16(0x3c1fc)) {
        if (1 < IO8(0x3c1ff)) {
          IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
          IO16(0x14a) = (ushort)IO8(0x3f3e2);
          IO16(0x14c) = (ushort)IO8(0x3c1ff);
        }
      }
      else if (IO16(0x3c1fc) < IO8(0x3f3e2)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
        IO16(0x14a) = (ushort)IO8(0x3f3e2);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if ((uint)((int)(uint)IO8(0x3f3c4) >> 1) < (uint)IO16(0x3c1fc)) {
      if (1 < IO8(0x3c1ff)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
        IO16(0x14a) = (ushort)IO8(0x3f3e2);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if ((uint)IO16(0x3c1fc) < (uint)((int)(uint)IO8(0x3f3c4) >> 1)) {
      IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
      IO16(0x14a) = (ushort)IO8(0x3f3e2);
      IO16(0x14c) = (ushort)IO8(0x3c1ff);
    }
  }
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      if (IO8(0x3f3da) == '\0') {
        clear_bit2_of_dat_00000005();
      }
      else {
        FUN_000ed66c();
        copy_two_globals_and_set_flag();
        IO16(0x3c1fc) = 0;
      }
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      bVar1 = IO8(0x425);
      IO8(0x425) = bVar1 & 0xe7;
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3c5);
      IO8(0x3c1fe) = '\x05';
      __EI();
    }
    else if (IO8(0x3c1fe) == '\x05') {
      IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfb;
      IO8(0x3c1e7) = IO8(0x3c1e7) & 0xcf | 4;
      IO8(0x3c1fe) = '\x06';
    }
  }
  return;
}
