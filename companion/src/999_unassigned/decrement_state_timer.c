/* @k10d decrement_state_timer @ 0x000eb572
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decments a 16-bit counter and updates a secondary counter based on a state machine
 *   mode.
 * summary:
 *   The function decrements the global variable _DAT_0003c1fc. If the state variable
 *   DAT_0003c1fe is 4, it adjusts DAT_0003c1ff based on the relationship between
 *   _DAT_0003c1fc and DAT_0003f3dc. When _DAT_0003c1fc reaches 0, it triggers state
 *   transitions: calling clear_bit2_of_dat_00000005 for state 2, or clearing a bit in
 *   DAT_00000425 and calling clear_bit_23_after_call for state 4, while setting state to 6
 *   and setting bit 2 of DAT_0003c1e7.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void decrement_state_timer(void)

{
  byte bVar1;
  
  IO16(0x3c1fc) = IO16(0x3c1fc) - 1;
  if ((IO8(0x3f3dc) != 0) && (IO8(0x3c1fe) == '\x04')) {
    if (IO8(0x3f3dc) < IO16(0x3c1fc)) {
      if (1 < IO8(0x3c1ff)) {
        IO8(0x3c1ff) = IO8(0x3c1ff) - 1;
        IO16(0x14a) = (ushort)IO8(0x3f3dc);
        IO16(0x14c) = (ushort)IO8(0x3c1ff);
      }
    }
    else if (IO16(0x3c1fc) < IO8(0x3f3dc)) {
      IO8(0x3c1ff) = IO8(0x3c1ff) + 1;
      IO16(0x14a) = (ushort)IO8(0x3f3dc);
      IO16(0x14c) = (ushort)IO8(0x3c1ff);
    }
  }
  if (IO16(0x3c1fc) == 0) {
    if (IO8(0x3c1fe) == '\x02') {
      clear_bit2_of_dat_00000005();
      IO8(0x3c1fe) = '\x03';
    }
    else if (IO8(0x3c1fe) == '\x04') {
      bVar1 = IO8(0x425);
      IO8(0x425) = bVar1 & 0xef;
      clear_bit_23_after_call();
      IO16(0x3c1fc) = (ushort)IO8(0x3f3c2);
      IO8(0x3c1fe) = '\x06';
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
    else if (IO8(0x3c1fe) == '\x05') {
      IO8(0x3c1fe) = '\x06';
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
  }
  return;
}
