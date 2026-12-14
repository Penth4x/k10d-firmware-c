/* @k10d wait_for_status_flag @ 0x000ef872
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status flag in DAT_0003c1e7 while managing a countdown timer and calling
 *   periodic maintenance routines.
 * summary:
 *   The function clears bit 3 of DAT_0003c1ea and conditionally sets bit 5. It then enters
 *   a loop that waits for bit 2 of DAT_0003c1e7 to be set. During the wait, it decrements a
 *   counter (DAT_0003c1f8), increments other counters, and calls process_state_machine.
 *   Every 5 iterations, it calls update_global_state_flags with a 1000 argument. The loop
 *   also includes a busy-wait on bit 2 of DAT_0000004f. Finally, it calls
 *   copy_and_send_two_values and adjust_value_by_flag_bits.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void wait_for_status_flag(void)

{
  byte bVar1;
  ushort uVar2;
  signed char cVar3;
  
  cVar3 = '\0';
  IO8(0x3c1ea) = IO8(0x3c1ea) & 0xdf;
  if ((IO8(0x3c1eb) & 4) != 0) {
    IO8(0x3c1ea) = IO8(0x3c1ea) | 0x20;
    run_timed_polling_loop();
  }
  initialize_state_flags_and_counters();
  if (((IO8(0x3c02f) & 1) == 0) || ((IO8(0x3c1ea) & 1) != 0)) {
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO8(0xdb) = 0x13;
      uVar2 = IO16(0xd8);
      IO32(0x3c26c) = (uint)uVar2 << 2;
      update_global_state_flags((int)((uint)uVar2 << 2));   /* stock: r4 = the value just stored at 0x3c26c */
      busy_wait_on_mode_flag(200);
    }
    while ((IO8(0x3c1e7) & 4) == 0) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      if (IO8(0x3c1fe) < 4) {
        IO16(0x3c1fa) = IO16(0x3c1fa) + 1;
      }
      if ((IO8(0x3c1fe) == 2) || (IO8(0x3c1fe) == 3)) {
        IO8(0x3c200) = IO8(0x3c200) + '\x01';
      }
      IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
      if (IO16(0x3c1f8) == 0) {
        FUN_000ed66c();
        IO8(0x3c1e7) = IO8(0x3c1e7) | 0x24;
        __EI();
      }
      process_state_machine();
      if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
         (cVar3 = cVar3 + '\x01', cVar3 == '\x05')) {
        cVar3 = '\0';
        update_global_state_flags(1000);
      }
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
    }
    if ((IO8(0x3c1ed) & 0x80) == 0) {
      copy_and_send_two_values();
    }
    adjust_value_by_flag_bits();
  }
  return;
}
