/* @k10d FUN_000e6b00 @ 0x000e6b00
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e6b00(void)

{
  byte bVar1;
  int iVar2;
  
  if (((IO8(0x3c440) == '\x11') && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) {
    FUN_000d5642(200);
    clear_and_reset_flag_bytes();
    IO8(0xdb) = 0x1f;
    IO16(0xd8) = 0;
    IO16(0xea) = 0x7a12;
    IO16(0xec) = 1;
    IO8(0xdb) = 0xb;
    while( true ) {
      update_low_address_byte_state();
      configure_timer_channels();
      if (((BITS8(0x3c000).b2 != 0)) && ((BITS8(0x3c038).b1 != 0))) {
        BITS8(0x3c000).b1 = 0;
      }
      update_two_counter_deltas();
      update_camera_state_flags();
      dispatch_state_transition_000dfe8e();
      update_status_flags_000e5cc2();
      call_four_initialization_routines_000e25aa();
      FUN_000d9e2c();
      process_camera_state_flags_000c4a56();
      dispatch_mode_transition_sequence();
      if ((BITS8(0x3f504).b2 != 0)) {
        poll_keypad_until_release();
      }
      process_state_flags_and_dispatch_000cb0c6();
      dispatch_mode_transition_000dfc72(1,0);
      if (((BITS8(0x3c023).b2 == 0)) && ((BITS8(0x3f50e).b0 != 0))) {
        update_value_if_flags_set();
      }
      else {
        update_value_if_flags_set();
      }
      if (((IO8(0x3c440) == '\x11') && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) {
        process_pending_state_flags();
      }
      else {
        clear_three_status_bits();
      }
      iVar2 = check_status_flag_condition();
      if (iVar2 != 0) break;
      bVar1 = IO8(0xed);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0xed);
      }
      bVar1 = IO8(0xed);
      IO8(0xed) = bVar1 & 0xbf;
      increment_state_counters();
    }
    clear_flag_bits_in_globals_000e5f86();
  }
  else {
    clear_three_status_bits();
    do {
      update_low_address_byte_state();
      configure_timer_channels();
      iVar2 = check_status_flag_condition();
    } while (iVar2 == 0);
    process_pending_state_flags();
  }
  return;
}
