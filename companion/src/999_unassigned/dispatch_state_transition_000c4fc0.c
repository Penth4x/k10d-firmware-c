/* @k10d dispatch_state_transition_000c4fc0 @ 0x000c4fc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to specific handler functions based on the values of several global
 *   state variables.
 * summary:
 *   The function reads multiple global variables (DAT_0003c440, DAT_0003c492, DAT_0003c493,
 *   DAT_0003c589) to determine a state or event type. It then calls one of several
 *   unverified handler functions (e.g., decrement_state_counters,
 *   handle_special_char_input, dispatch_on_state_value_000c3740) corresponding to that
 *   state. It also modifies DAT_0003c58c and conditionally calls additional handlers based
 *   on further state checks.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_state_transition_000c4fc0(void)

{
  if ((((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x01')) || (IO8(0x3c440) == '\x06')) ||
     (IO8(0x3c440) == '\a')) {
    decrement_state_counters();
  }
  if ((((BITS8(0x3c589).b0 == 0)) ||
      (((IO8(0x3c492) != '\x06' && (IO8(0x3c492) != '\r')) && (IO8(0x3c492) != '\x16')))) &&
     ((IO8(0x3c493) != '\n' && ((IO8(0x3c493) != '\x12' || (IO8(0x3c46d) != '\a')))))) {
    if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) {
      handle_special_char_input();
    }
    else {
      dispatch_on_state_value_000c3740();
      if (IO8(0x3c440) == '\a') {
        update_clamped_value_and_flags();
      }
      else {
        compute_clamped_offset_and_update_registers();
      }
    }
  }
  else {
    dispatch_state_handler_000c599c();
    if (IO8(0x3c440) == '\a') {
      adjust_clamped_value_and_notify();
    }
    else {
      compute_clamped_offset_and_update_registers();
    }
    IO8(0x3c58c) = IO8(0x3c58c) & 0xfc;
    if (IO8(0x3c564) < 0x81) {
      advance_state_machine_on_code();
    }
    if (IO8(0x3c492) == '\x06') {
      handle_key_event_000c51dc();
    }
    else if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
      clear_four_status_flags_000c52f2();
    }
    else if (IO8(0x3c493) == '\n') {
      handle_key_event_flags();
    }
    else if (IO8(0x3c493) == '\b') {
      handle_key_event_000c53f2();
    }
    else if (IO8(0x3c493) == '\x12') {
      clear_flag_if_state_in_set();
    }
    else {
      dispatch_on_state_value_000c3740();
      if (IO8(0x3c440) == '\a') {
        update_clamped_value_and_flags();
      }
      else {
        compute_clamped_offset_and_update_registers();
      }
    }
  }
  return;
}
