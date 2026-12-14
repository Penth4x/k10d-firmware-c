/* @k10d run_timed_polling_loop @ 0x000eb184
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Runs a bounded polling loop with periodic delays and a post-loop delay based on the
 *   final counter value.
 * summary:
 *   The function initializes several state flags and enters a while loop that calls
 *   FUN_000ebf80 and dispatch_state_machine_000eb4de, decrementing a counter and
 *   incrementing _DAT_0003c1e8. Every 5 iterations it triggers a delay via
 *   update_status_flags_and_counters_000de274. After the loop exits, it calls
 *   busy_wait_on_mode_flag with a delay value (800, 600, 400, or 200) selected by the final
 *   value of _DAT_0003c1e8, followed by a series of cleanup calls including FUN_000c4e4c,
 *   dispatch_mode_transition_000da2c4, and set_flag_from_state_bits.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_timed_polling_loop(void)

{
  byte bVar1;
  ushort uVar2;
  
  if ((IO8(0x3c1ed) & 0x80) == 0) {
    FUN_000ed7b6();
  }
  IO16(0x3c1e8) = 0;
  if ((((IO8(0x3c066) & 0x40) != 0) || ((IO8(0x3c05d) & 0x10) != 0)) || ((IO8(0x3c214) & 1) != 0)) {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 1;
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 2;
  }
  IO16(0x3c202) = 0;
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xe7;
  process_state_flags_and_dispatch_000cb0c6();
  dispatch_mode_transition_000dfc72(1,0);
  FUN_000ecd00();
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfd;
  IO8(0x3c588) = IO8(0x3c588) & 0xfd | 4;
  initialize_timer_state_block();
  IO16(0x56) = 0xd00;
  if ((IO8(0x3c579) != 0) && (IO8(0x3c579) != 0xff)) {
    IO16(0x56) = 0xd08;
    IO16(0x50) = IO8(0x3c579) - 1;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 2;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
    __EI();
  }
  IO8(0x3c1f4) = 0;
  IO8(0x3c1f5) = 4;
  IO8(0x3c1f6) = 0;
  IO8(0x3c1f7) = 4;
  while ((IO8(0x3c1e7) & 4) == 0) {
    FUN_000ebf80();
    IO16(0x3c1f8) = IO16(0x3c1f8) + -1;
    if (IO16(0x3c1f8) == 0) {
      IO8(0x3c1e7) = IO8(0x3c1e7) | 0x10;
      FUN_000ed66c();
      IO8(0x3c1e7) = IO8(0x3c1e7) | 4;
    }
    dispatch_state_machine_000eb4de();
    IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    if ((IO16(0x3c1e8) == 5) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO16(0x3c1e8) = 0;
      if ((IO8(0x3c1ea) & 8) == 0) {
        update_status_flags_and_counters_000de274(1000);
      }
      else {
        IO8(0xd7) = 0x13;
        uVar2 = IO16(0xd4);
        IO32(0x3c268) = (uint)uVar2 << 2;
        update_status_flags_and_counters_000de274((int)((uint)uVar2 << 2));   /* stock: r4 = the value just stored */
        set_two_byte_state_pair_000ecd6c();
        IO8(0x3c1ea) = IO8(0x3c1ea) & 0xf7;
      }
    }
    bVar1 = IO8(0x4f);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x4f);
    }
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    count_flag_10_to_25();
  }
  if ((IO8(0x3c1ed) & 0x80) == 0) {
    copy_and_send_two_values();
  }
  if (IO16(0x3c1e8) == 0) {
    busy_wait_on_mode_flag(800);
  }
  if (IO16(0x3c1e8) == 1) {
    busy_wait_on_mode_flag(600);
  }
  if (IO16(0x3c1e8) == 2) {
    busy_wait_on_mode_flag(400);
  }
  if (IO16(0x3c1e8) == 3) {
    busy_wait_on_mode_flag(200);
  }
  bVar1 = IO8(0x4f);
  IO8(0x4f) = bVar1 & 0xfb;
  if (((IO8(0x3c1e7) & 0x10) == 0) && ((IO8(0x3c066) & 0x40) == 0)) {
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO16(0x56) = 0;
      IO16(0x50) = 2000;
      IO16(0x56) = 0x418;
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 | 2;
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 | 1;
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
    FUN_000c4e4c();
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO16(0x56) = 0;
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      set_two_byte_state_flags();
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(1000);
    }
    dispatch_mode_transition_000da2c4();
    set_flag_from_state_bits();
    if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      IO8(0xdb) = 0x11;
      IO16(0x3c262) = IO16(0xd8);
      set_three_byte_flags_000ecde4();
      update_status_flags_and_counters_000de274(IO16(0x3c262));
    }
    IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfb;
    if (((IO8(0x3c1ed) & 0x10) == 0) &&
       (((((IO8(0x3c181) & 0x40) == 0 || ((IO8(0x3c589) & 1) == 0)) || (IO8(0x3c492) == '\0')) ||
        (((IO8(0x3c181) & 0x40) != 0 && ((IO8(0x3c588) & 0x40) != 0)))))) {
      dispatch_event_by_code_000da3b8();
      IO8(0x3c1ec) = IO8(0x3c1ec) | 4;
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        bVar1 = IO8(0x4f);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x4f);
        }
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        set_three_byte_flags_000ecde4();
        update_status_flags_and_counters_000de274(1000);
      }
    }
    IO16(0x56) = 0x1000;
    clear_bit_3_of_global_a();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xef;
    return;
  }
  IO16(0x56) = 0x1000;
  return;
}
