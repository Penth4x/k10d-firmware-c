/* @k10d poll_status_flag_with_timeout @ 0x000eff50
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Polls a status flag in a loop with a timeout, calling helper functions each iteration.
 * summary:
 *   Checks a mode byte and flag bit to determine if a polling sequence should run. If
 *   active, it sets a local flag, initializes several global state variables, and enters a
 *   loop that decrements a counter (0x10 or 0x18 iterations). Each iteration calls
 *   FUN_000f0086 and dispatch_on_flag_bits_000f00ec, then checks FUN_000f002a. If that
 *   returns non-zero, it calls update_camera_state_flags and exits with success. Otherwise,
 *   it waits for a bit in DAT_000000ed to be set, with a timeout mechanism involving
 *   update_status_flags_and_counters_000de274. Finally, it calls cleanup functions and
 *   clears the local flag.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t poll_status_flag_with_timeout(void)

{
  byte bVar1;
  int iVar2;
  short sVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  if ((IO8(0x3c447) == '\x03') || ((IO8(0x3c447) == '\x05' && ((IO8(0x3c022) & 0x40) != 0)))) {
    IO8(0x3c023) = IO8(0x3c023) | 1;
    clear_bit_5_of_0x3c021_000e3aac();
    bVar1 = IO8(0x401);
    IO8(0x401) = bVar1 & 0xfb;
    sVar3 = 0x10;
    if ((IO8(0x3c447) == '\x05') && ((IO8(0x3c022) & 0x40) != 0)) {
      sVar3 = 0x18;
    }
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while (sVar3 != 0) {
      sVar3 = sVar3 + -1;
      FUN_000f0086(sVar3);
      dispatch_on_flag_bits_000f00ec(sVar3);
      iVar2 = FUN_000f002a();
      if (iVar2 != 0) {
        update_camera_state_flags();
        uVar4 = 1;
        break;
      }
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        if ((((IO8(0x3f3e1) & 1) == 0) && ((IO8(0x3c396) & 0x10) == 0)) &&
           (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          update_status_flags_and_counters_000de274(1000);
        }
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
    }
    check_flag_and_call_sub();
    update_bit7_from_dat_0003c00f();
    IO8(0x3c023) = IO8(0x3c023) & 0xfe;
  }
  return uVar4;
}
