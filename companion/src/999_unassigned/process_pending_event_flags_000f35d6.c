/* @k10d process_pending_event_flags_000f35d6 @ 0x000f35d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a multi-byte flag structure and executes corresponding handler functions or
 *   state updates for each set bit.
 * summary:
 *   The function branches on DAT_0003c4d6; if bit 0 is clear, it calls a fixed sequence of
 *   initialization functions. Otherwise, it iterates through bits in DAT_0003c412 through
 *   DAT_0003c41b, calling specific handlers (e.g., map_key_state_to_flag,
 *   copy_dat_0003c46c_to_0003c46b) or copying values between adjacent globals for each set
 *   bit. It clears the flag bytes and sets bit 4 of DAT_0003c4d6 upon completion. Finally,
 *   it compares DAT_0003c447 and DAT_0003c448, resetting _DAT_0003c024 if they differ.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_pending_event_flags_000f35d6(void)

{
  if ((IO8(0x3c4d6) & 1) == 0) {
    compute_state_flag_from_bits();
    check_timer_state_flags();
    copy_dat_values_by_mode();
    update_status_flags_000f3880();
    map_key_state_to_flag();
    copy_dat_0003c46c_to_0003c46b();
    update_flag_bit_from_byte();
    update_flag_byte_bits();
    clear_flag_bits_if_condition_met_000f4184();
  }
  else {
    if ((IO8(0x3c412) & 4) != 0) {
      IO8(0x3c483) = IO8(0x3c485);
      IO8(0x3c041) = 0;
    }
    if ((IO8(0x3c412) & 8) != 0) {
      map_key_state_to_flag();
    }
    if ((IO8(0x3c412) & 0x10) != 0) {
      IO8(0x3c48e) = IO8(0x3c48f);
      IO8(0x3c48d) = IO8(0x3c48f);
    }
    if ((IO8(0x3c412) & 0x20) != 0) {
      copy_dat_0003c46c_to_0003c46b();
    }
    if ((IO8(0x3c415) & 0x80) != 0) {
      IO8(0x3c444) = IO8(0x3c3bc);
    }
    if ((IO8(0x3c417) & 1) != 0) {
      update_flag_byte_bits();
      IO8(0x3c041) = 0;
    }
    if ((IO8(0x3c417) & 2) != 0) {
      update_flag_bit_from_byte();
    }
    if ((((IO8(0x3c417) & 4) != 0) || ((IO8(0x3c417) & 8) != 0)) || ((IO8(0x3c417) & 0x10) != 0)) {
      update_status_flag_bits_000f3996();
    }
    if ((IO8(0x3c417) & 0x20) != 0) {
      update_state_flags_and_counters_000f3cc6();
    }
    if ((IO8(0x3c417) & 0x40) != 0) {
      IO8(0x3c041) = 0;
      IO8(0x3c453) = IO8(0x3c454);
      IO8(0x3c452) = IO8(0x3c454);
      quantize_state_value();
      map_index_to_level(IO8(0x3c454));
      IO8(0x3c44e) = IO8(0x3c450);
      map_index_to_dat_0003c453(IO8(0x3c450));
      IO8(0x3c452) = IO8(0x3c453);
    }
    if ((IO8(0x3c417) & 0x80) != 0) {
      IO8(0x3c041) = 0;
      IO8(0x3c457) = IO8(0x3c458);
      IO8(0x3c455) = IO8(0x3c458);
      update_state_flags_000f37ec();
      IO8(0x3c44c) = IO8(0x3c44a);
    }
    if ((IO8(0x3c418) & 1) != 0) {
      toggle_flag_bit_3();
    }
    if ((IO8(0x3c418) & 2) != 0) {
      IO8(0x3c45d) = IO8(0x3c460);
    }
    if ((IO8(0x3c418) & 4) != 0) {
      copy_word_to_two_bytes();
    }
    if ((IO8(0x3c418) & 8) != 0) {
      copy_byte_to_two_globals_000f3d86();
    }
    if ((IO8(0x3c418) & 0x10) != 0) {
      copy_byte_to_two_globals_000f3d9c();
    }
    if ((IO8(0x3c418) & 0x20) != 0) {
      select_and_store_value_000f3df0();
    }
    if ((IO8(0x3c418) & 0x40) != 0) {
      select_and_store_result();
    }
    if ((IO8(0x3c41a) & 4) != 0) {
      FUN_000f3e40();
    }
    if ((IO8(0x3c41a) & 8) != 0) {
      FUN_000f3fa0();
    }
    if ((IO8(0x3c41b) & 0x40) != 0) {
      IO8(0x3c468) = IO8(0x3c469);
      compute_state_flag_from_bits();
    }
    IO8(0x3c412) = 0;
    IO8(0x3c413) = 0;
    IO8(0x3c414) = 0;
    IO8(0x3c415) = 0;
    IO8(0x3c416) = 0;
    IO8(0x3c417) = 0;
    IO8(0x3c418) = 0;
    IO8(0x3c419) = 0;
    IO8(0x3c41a) = 0;
    IO8(0x3c41b) = 0;
    IO8(0x3c41c) = 0;
    IO8(0x3c4d6) = IO8(0x3c4d6) | 0x10;
    clear_flag_bits_if_condition_met_000f4184();
  }
  if (IO8(0x3c447) != IO8(0x3c448)) {
    IO16(0x3c024) = 0;
  }
  return;
}
