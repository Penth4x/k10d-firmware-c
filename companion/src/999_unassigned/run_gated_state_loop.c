/* @k10d run_gated_state_loop @ 0x000efd1e
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Executes a multi-step loop gated by a state flag and a counter, calling a series of
 *   unverified functions.
 * summary:
 *   The function checks a counter and a bit in DAT_0003c038. If active, it sets bit 0 of
 *   DAT_0003c023 and enters a loop that calls a series of unverified functions, waits for
 *   bit 6 of DAT_000000ed, and clears it. It exits the loop if FUN_000efee0 returns non-
 *   zero or the counter reaches zero. Finally, it clears bit 0 of DAT_0003c023 and returns
 *   a status flag.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t run_gated_state_loop(void)

{
  byte bVar1;
  undefined1 uVar2;
  int iVar3;
  undefined4 uVar4;
  short sStack_16;
  
  uVar4 = 0;
  set_flag_from_byte_state(&sStack_16);
  if ((sStack_16 != 0) && ((IO8(0x3c038) & 0x20) == 0)) {
    IO8(0x3c023) = IO8(0x3c023) | 1;
    clear_bit_5_of_0x3c021_000e3aac();
    clear_and_reset_flag_bytes();
    uVar2 = IO8(0x3c447);
    __EI();
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while (sStack_16 != 0) {
      sStack_16 = sStack_16 + -1;
      set_flag_if_conditions_met(&sStack_16);
      FUN_000f0086(sStack_16);
      dispatch_on_flag_bits_000f00ec(sStack_16);
      update_low_address_byte_state();
      configure_timer_channels();
      update_status_flag_bits_000e8302();
      update_two_counter_deltas();
      update_camera_state_flags();
      iVar3 = FUN_000efee0(uVar2);
      if (iVar3 != 0) {
        uVar4 = 1;
        break;
      }
      dispatch_state_transition_000dfe8e();
      update_status_flags_000e5cc2();
      call_four_initialization_routines_000e25aa();
      FUN_000d9e2c();
      process_camera_state_flags_000c4a56();
      dispatch_mode_transition_sequence();
      if ((IO8(0x3f504) & 4) != 0) {
        process_pending_event_flags_000d6bf2();
        poll_keypad_until_release();
      }
      check_state_and_dispatch();
      dispatch_state_transition_000f01dc(0);
      process_state_flags_and_dispatch_000cb0c6();
      dispatch_mode_transition_000dfc72(1,0);
      if (((IO8(0x3c023) & 4) == 0) && ((IO8(0x3f50e) & 1) != 0)) {
        IO8(0x3c054) = 0xff;
        IO8(0x96) = 0xff;
      }
      else {
        update_value_if_flags_set();
      }
      process_pending_state_flags();
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        update_state_flag_and_dispatch_000db35a();
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
      increment_state_counters();
    }
    clear_flag_bits_in_globals_000e5f86();
    check_flag_and_call_sub();
    update_bit7_from_dat_0003c00f();
    iVar3 = set_flag_and_call_helper_000db7a8();
    if (iVar3 != 0) {
      call_d5642_with_100();
    }
    IO8(0x3c023) = IO8(0x3c023) & 0xfe;
  }
  return uVar4;
}
