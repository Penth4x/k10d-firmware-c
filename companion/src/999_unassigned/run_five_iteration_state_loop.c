/* @k10d run_five_iteration_state_loop @ 0x000e66b6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Executes a five-iteration loop that updates state flags and calls a sequence of
 *   subsystem functions.
 * summary:
 *   The function initializes several global variables and enters a do-while loop that runs
 *   exactly five times (controlled by sVar1). Inside the loop, it branches based on bits in
 *   DAT_0003c02f and DAT_0003c003 to call different state transition functions
 *   (pa_write_6_2, pa_write_6_3,
 *   pa_write_3c021_1). It also waits for a specific bit in DAT_0000004f to
 *   be set before clearing it and calling a delay function
 *   (update_status_flags_and_counters_000de274). The loop increments counters in
 *   DAT_0003c024, DAT_0003c026, and DAT_0003c028 on each iteration.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_five_iteration_state_loop(void)

{
  byte bVar1;
  short sVar2;
  
  sVar2 = 5;
  IO8(0x3c028) = 0;
  IO16(0x3c024) = 0;
  pa_write_6_3();
  clear_three_status_bits();
  pa_write_3c021_1();
  clear_status_bits_and_dispatch();
  IO8(0xdb) = 0x1f;
  IO16(0xd8) = 0;
  IO16(0xea) = 0x7a12;
  IO16(0xec) = 1;
  IO8(0xdb) = 0xb;
  me_write_4e_2();
  do {
    if (((BITS8(0x3c02f).b3 == 0)) && ((BITS8(0x3c003).b4 != 0))) {
      pa_read_3c008((IO8(0x3c028) & 1) << 1);
      if ((IO8(0x3c028) & 3 | 2) == 3) {
        pa_write_6_2();
      }
      else {
        pa_write_6_3();
      }
    }
    else {
      pa_write_3c021_1();
      if ((IO8(0x3c028) & 7) == 7) {
        pa_write_6_2();
      }
      else {
        pa_write_6_3();
      }
    }
    update_low_address_byte_state();
    configure_timer_channels();
    if ((BITS8(0x3c030).b2 == 0)) {
      sVar2 = 5;
    }
    else if (sVar2 != 0) {
      sVar2 = sVar2 + -1;
    }
    if ((IO8(0x3c025) & 0x3f) == 0x3f) {
      update_state_flags_and_dispatch();
    }
    update_status_flag_bits_000e8302();
    poll_keypad_until_release();
    clear_three_status_bits();
    update_byte_flags_from_condition_bits();
    dispatch_mode_transition_000dfc72(1,0);
    bVar1 = IO8(0xed);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      update_status_flags_and_counters_000de274(1000);
      bVar1 = IO8(0xed);
    }
    bVar1 = IO8(0xed);
    IO8(0xed) = bVar1 & 0xbf;
    IO16(0x3c024) = IO16(0x3c024) + 1;
    IO16(0x3c026) = IO16(0x3c026) + 1;
    IO8(0x3c028) = IO8(0x3c028) + 1;
  } while (sVar2 != 0);
  IO16(0x4e) = 0;
  check_flag_and_call_sub();
  pa_write_6_3();
  return;
}
