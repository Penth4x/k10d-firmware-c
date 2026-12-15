/* @k10d process_state_transition_000e3fe0 @ 0x000e3fe0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple status flags and enters a polling loop until a condition is met.
 * summary:
 *   The function manipulates several global status bytes (DAT_0003c020, DAT_0003c066,
 *   DAT_0003c067, etc.) using bitwise operations. It conditionally calls various
 *   subroutines based on these flags and then enters a `while(true)` loop that repeatedly
 *   calls `check_and_run_state_transitions_000e6426` until it returns 1. The loop body
 *   includes calls to `update_low_address_byte_state`, `configure_timer_channels`, and
 *   others, suggesting a wait or state-machine processing step. No specific hardware
 *   registers or known subsystems are directly identifiable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void process_state_transition_000e3fe0(void)

{
  int iVar1;
  
  BITS8(0x3c020).b3 = 1;
  clear_flag_bits_in_globals_000e5f86();
  BITS8(0x3c02b).b1 = 0;
  __EI();
  call_subroutine_with_arg_9();
  IO8(0x3c067) = IO8(0x3c067) & 0xfd;
  update_low_address_byte_state();
  if ((IO8(0x3c066) & 1) == 0) {
    IO8(0x3c067) = IO8(0x3c067) & 0xef;
  }
  else {
    check_state_and_dispatch();
    if (((IO8(0x3c066) & 2) == 0) && ((BITS8(0x3c395).b5 == 0))) {
      if ((BITS8(0x3c330).b7 != 0)) {
        BITS8(0x3c330).b7 = 0;
        IO8(0x3c2ca) = 0;
        FUN_000d611c();
      }
      call_subroutine_with_0x40();
      FUN_000d5fbe();
      call_subroutine_with_arg_0x42();
    }
    update_camera_state_flags();
    clear_bit_and_branch_on_flags();
    dispatch_mode_transition_000dfc72(1,0);
    toggle_status_flags_and_wait();
  }
  if (((BITS8(0x3c030).b2 != 0)) || ((IO8(0x3c067) & 0x10) != 0)) {
    clear_status_flag_bits_000e63c2();
  }
  update_status_flags_000e62f4();
  if ((((((BITS8(0x3c030).b2 == 0)) && ((IO8(0x3c066) & 0x10) != 0)) && ((BITS8(0x3c02f).b0 == 0))) &&
      ((IO8(0x3c066) & 0x40) == 0)) &&
     (((IO8(0x3c072) != '\0' || (IO8(0x3c073) != '\0')) || (IO8(0x3c074) != '\0')))) {
    initialize_status_flags_000e759a();
    IO8(0x3c075) = IO8(0x3c075) & 0xf0 | 1;
  }
  else {
    IO16(0xf6) = 0;
    IO8(0x3c066) = IO8(0x3c066) & 0xdf;
    IO8(0x3c072) = '\0';
    IO8(0x3c073) = '\0';
    IO8(0x3c074) = '\0';
    IO8(0x3c075) = IO8(0x3c075) & 0xf0;
  }
  BITS8(0x3c07f).b1 = 0;
  if (((BITS8(0x3c030).b2 == 0)) && ((IO8(0x3c066) & 0x10) != 0)) {
    BITS8(0x3c07f).b1 = 1;
    IO8(0x3c075) = IO8(0x3c075) & 0xf0 | 1;
  }
  if ((IO8(0x3c066) & 0x40) != 0) {
    IO8(0x3c066) = IO8(0x3c066) & 0xbf;
  }
  IO8(0x3c07e) = IO8(0x3c07e) & 0xcf;
  IO8(0x3c081) = 0;
  clear_status_flag_bits_000e6514();
  BITS8(0x3c1ea).b6 = 0;
  IO8(0x3c05d) = IO8(0x3c05d) & 0xbd;
  IO8(0x48c) = 0;
  while( true ) {
    update_low_address_byte_state();
    configure_timer_channels();
    iVar1 = check_and_run_state_transitions_000e6426();
    if (iVar1 == 1) break;
    if (((BITS8(0x3c030).b2 != 0)) || ((BITS8(0x3c032).b2 != 0))) {
      clear_status_flag_bits_000e63c2();
      IO8(0x3c075) = IO8(0x3c075) & 0xf0;
    }
    poll_keypad_until_release();
    update_two_counter_deltas();
    update_camera_state_flags();
    process_state_flags_and_dispatch_000cb0c6();
    dispatch_mode_transition_000dfc72(1,0);
    initialize_camera_state();
    increment_state_counters();
  }
  clear_status_flag_bits_000e63c2();
  update_low_address_byte_state();
  BITS8(0x3c020).b3 = 0;
  return;
}
