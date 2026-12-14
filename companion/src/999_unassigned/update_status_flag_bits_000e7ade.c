/* @k10d update_status_flag_bits_000e7ade @ 0x000e7ade
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally clears and sets specific bits in several status byte globals based on
 *   other flag states.
 * summary:
 *   The function checks a combination of bits in DAT_0003c030 and DAT_0003c081. If the
 *   condition is met, it calls several subroutines and modifies bits in DAT_0003c32c,
 *   DAT_0003c060, DAT_0000040d, and DAT_0000000d. It then branches based on bit 4 of
 *   DAT_0003c003 to call different subroutines and modify DAT_0003c05d. Finally, it
 *   unconditionally updates bit 7 of DAT_0003c066 and bit 3 of DAT_0003c067 based on bits
 *   in DAT_0003c003 and DAT_0003c000.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000e7ade(void)

{
  byte bVar1;
  
  if (((IO8(0x3c030) & 4) == 0) || (IO8(0x3c081) == '\x01')) {
    clear_flags_and_update_state();
    IO8(0x3c32c) = IO8(0x3c32c) & 0xfd;
    IO8(0x3c060) = 1;
    bVar1 = IO8(0x40d);
    IO8(0x40d) = bVar1 | 1;
    bVar1 = IO8(0xd);
    IO8(0xd) = bVar1 | 1;
    configure_timer_channels();
    if ((IO8(0x3c003) & 0x10) == 0) {
      IO8(0x3c060) = 4;
      set_flag_and_notify();
    }
    else {
      FUN_000e7c0a();
      if ((IO8(0x3c02f) & 1) == 0) {
        set_multiple_status_flags();
        IO8(0x3c05d) = IO8(0x3c05d) | 4;
        FUN_000e7c0a();
        IO8(0x3c05d) = IO8(0x3c05d) & 0xfb;
        if ((IO8(0x3c02f) & 1) != 0) {
          clear_status_bits_and_dispatch();
        }
      }
    }
  }
  if ((IO8(0x3c003) & 0x10) == 0) {
    IO8(0x3c066) = IO8(0x3c066) & 0x7f;
  }
  else {
    IO8(0x3c066) = IO8(0x3c066) | 0x80;
  }
  if ((IO8(0x3c000) & 0x40) == 0) {
    IO8(0x3c067) = IO8(0x3c067) & 0xf7;
  }
  else {
    IO8(0x3c067) = IO8(0x3c067) | 8;
  }
  return;
}
