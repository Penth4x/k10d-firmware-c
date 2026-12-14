/* @k10d run_camera_state_loop_000e4eaa @ 0x000e4eaa
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Executes a continuous state machine loop that updates camera status flags and calls
 *   subsystem handlers based on current conditions.
 * summary:
 *   The function initializes several global state variables and enters an infinite loop.
 *   Each iteration calls a sequence of handler functions, checks status flags in
 *   DAT_0003c023 and DAT_0003f50e, and conditionally invokes further processing or exits
 *   the loop. It manipulates bit flags in DAT_0003c020, DAT_0003c066, and DAT_0003c07e to
 *   track state transitions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_camera_state_loop_000e4eaa(void)

{
  byte bVar1;
  short sVar2;
  int iVar3;
  
  IO8(0x3c020) = IO8(0x3c020) | 0x40;
  handle_15bit_event_code(*(undefined2 *)(((uint8_t *)&DAT_000fc5e0) + (uint)IO8(0x3c467) * 2));
  bVar1 = IO8(0x403);
  if ((bVar1 & 0x6c) != 0) {
    clear_and_reset_flag_bytes();
  }
  IO8(0x3c066) = IO8(0x3c066) & 0xcf;
  IO8(0x3c07e) = IO8(0x3c07e) & 0xef | 0x20;
  __EI();
  IO16(0x3ce7a) = 0;
  update_state_flags_and_status_byte(0);
  update_state_word_from_flags();
  IO8(0xdb) = 0x1f;
  IO16(0xd8) = 0;
  IO16(0xea) = 32000;
  IO16(0xe8) = 0x100;
  IO16(0xec) = 3;
  IO8(0xdb) = 0xb;
  do {
    update_low_address_byte_state();
    configure_timer_channels();
    update_status_flag_bits_000e8302();
    dispatch_on_flag_bit2();
    update_status_flags_000e62f4();
    update_two_counter_deltas();
    update_camera_state_flags();
    iVar3 = FUN_000e62be();
    if ((iVar3 != 0) || (iVar3 = check_two_flag_bits_clear(), iVar3 != 0)) {
      if ((IO8(0x3f55e) & 0x10) != 0) {
        FUN_000ddea0();
      }
LAB_000e51c8:
      IO8(0x3c020) = IO8(0x3c020) & 0xbf;
      return;
    }
    FUN_000e8966();
    branch_on_two_flag_states();
    check_and_run_gated_sequence();
    dispatch_state_transition_000dfe8e();
    update_status_flags_000e5cc2();
    if ((((IO8(0x3ce01) & 1) == 0) || ((IO8(0x3ce05) & 1) != 0)) && ((IO8(0x3ce06) & 1) == 0)) {
      if (((IO8(0x3c023) & 4) != 0) && ((IO8(0x3f50e) & 0x20) == 0)) {
        if ((IO8(0x3c023) & 4) != 0) {
          bVar1 = IO8(0x147);
          while (((bVar1 & 0x10) == 0 && (adjust_and_call_subroutine(), (IO8(0x3c023) & 4) != 0))) {
            bVar1 = IO8(0x147);
          }
        }
        clear_state_flags_and_notify();
        sVar2 = IO16(0x3ce18);
        do {
          adjust_and_call_subroutine();
        } while ((IO16(0x3ce18) - sVar2 & 0xffU) < (ushort)IO8(0x3f51c));
      }
      FUN_000cdeb8();
      empty_stub_000e25c8();
      enter_infinite_loop_000e25ca();
      enter_infinite_loop_000e2622();
      check_and_run_gated_sequence();
      iVar3 = check_unknown_flag_condition();
      if (iVar3 == 0) {
        IO8(0x3c07f) = IO8(0x3c07f) & 0xf7;
      }
      if ((IO8(0x3c07f) & 8) == 0) {
        if ((((IO8(0x3f55e) & 0x10) == 0) && ((IO8(0x3c02b) & 8) == 0)) &&
           ((IO8(0x3c07e) & 0x40) == 0)) {
          sample_eight_channel_min_max_000e267a();
        }
        else {
          sample_eight_channel_min_max_000e2a42(0);
        }
        check_and_run_gated_sequence();
      }
      else {
        IO8(0x3c02b) = IO8(0x3c02b) & 0xf7;
      }
      FUN_000cdeb8();
      FUN_000d9e2c();
      process_camera_state_flags_000c4a56();
      dispatch_mode_transition_sequence();
      if (((IO8(0x3c392) == '\x02') && ((IO8(0x3c066) & 1) != 0)) &&
         ((IO16(0x3c024) & 0x1ff) == 0x1ff)) {
        update_state_flags_and_dispatch();
      }
      if ((IO8(0x3f504) & 1) != 0) {
        process_pending_event_flags_000d6bf2();
        poll_keypad_until_release();
      }
    }
    else {
      process_camera_state_flags_000c4a56();
    }
    check_state_and_dispatch();
    if ((((IO8(0x3c038) & 0x80) == 0) || ((IO8(0x3f3e1) & 0x80) != 0)) || ((IO8(0x3c066) & 1) == 0))
    {
      dispatch_state_transition_000f01dc(1);
    }
    else if (IO16(0x3c024) == 0) {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        iVar3 = check_two_flag_conditions_000e6c7e();
        if (iVar3 == 1) {
          bVar1 = IO8(0xa);
          IO8(0xa) = bVar1 & 0x7f;
          break;
        }
        bVar1 = IO8(0x1);
        if ((bVar1 & 4) != 0) break;
        FUN_000cdeb8();
        bVar1 = IO8(0x5);
      }
      store_param_and_call_sequence(1);
    }
    else {
      IO8(0x3c038) = IO8(0x3c038) & 0x7f;
    }
    process_mode_transition_request();
    clear_flag_and_run_cleanup();
    process_state_flags_and_dispatch_000cb0c6();
    dispatch_mode_transition_000dfc72(1,0);
    if (((IO8(0x3c023) & 4) == 0) && ((IO8(0x3f50e) & 1) != 0)) {
      update_value_if_flags_set();
    }
    else {
      update_value_if_flags_set();
    }
    process_pending_state_flags();
    call_if_flag_0x12_set();
    FUN_000e68ca();
    iVar3 = poll_status_until_clear();
    if (iVar3 == 0) {
      run_event_dispatch_loop();
    }
    IO8(0x3c022) = IO8(0x3c022) & 0xfd;
    iVar3 = decrement_and_check_counter();
    if (iVar3 == 0) {
      if ((IO8(0x3f55e) & 0x10) != 0) {
        FUN_000ddea0();
      }
      goto LAB_000e51c8;
    }
    increment_state_counters();
  } while( true );
}
