/* @k10d dispatch_state_machine_000c4e5e @ 0x000c4e5e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Routes execution to different handler functions based on multiple flag bits in global
 *   state variables.
 * summary:
 *   The function reads several flag bits from DAT_0003c58b, DAT_0003c582, and DAT_0003c127
 *   to determine which branch to take. It calls different pairs of functions (e.g.,
 *   adjust_clamped_value_and_notify/adjust_clamped_offset_value_000c22d2 or
 *   update_clamped_value_and_flags/compute_clamped_offset_and_update_registers) depending
 *   on the value of DAT_0003c440 and the flag states. It also updates several global
 *   variables (DAT_0003c492, DAT_0003c493, DAT_0003c4de) and calls
 *   dispatch_state_handler_000c599c or decrement_state_counters at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_state_machine_000c4e5e(void)

{
  update_status_flags_from_byte();
  dispatch_state_machine_000c4020();
  if ((IO8(0x3c58b) & 1) == 0) {
    if ((IO8(0x3c582) & 4) != 0) {
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
    }
    dispatch_state_handler_000c599c();
    if (IO8(0x3c440) == '\a') {
      adjust_clamped_value_and_notify();
    }
    else {
      adjust_clamped_offset_value_000c22d2();
    }
  }
  else {
    if ((IO8(0x3c582) & 4) == 0) {
      compute_shift_parameter(IO8(0x3c471));
      FUN_000c145c();
    }
    else {
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
    }
    if ((((IO8(0x3c127) & 4) == 0) && ((IO8(0x3c127) & 8) == 0)) || ((IO8(0x3c129) & 1) != 0)) {
      IO8(0x3c492) = 0;
      if ((((IO8(0x3c193) & 1) == 0) && ((IO8(0x3c004) & 2) == 0)) || ((IO8(0x3c58b) & 2) == 0)) {
        IO8(0x3c493) = 0;
      }
      else {
        if (((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) || (IO8(0x3c46e) == '\a')) {
          IO8(0x3c493) = 0;
        }
        else {
          IO8(0x3c493) = 0xff;
        }
        IO8(0x3c588) = IO8(0x3c588) & 0xdf;
      }
      IO8(0x3c4de) = IO8(0x3c4de) & 0xe7;
      dispatch_on_state_value_000c3740();
      if (IO8(0x3c440) == '\a') {
        update_clamped_value_and_flags();
      }
      else {
        compute_clamped_offset_and_update_registers();
      }
    }
    else {
      dispatch_state_transition_000c4fc0();
    }
    if ((IO8(0x3c395) & 0x40) != 0) {
      IO8(0x3c493) = 0xff;
      IO8(0x3c492) = 0xff;
      IO8(0x3c4de) = IO8(0x3c4de) & 0xe7;
      IO8(0x3c588) = IO8(0x3c588) & 0x9f;
      IO8(0x3c58b) = IO8(0x3c58b) & 0xbe;
      dispatch_state_handler_000c599c();
      if (IO8(0x3c440) == '\a') {
        adjust_clamped_value_and_notify();
      }
      else {
        adjust_clamped_offset_value_000c22d2();
      }
    }
  }
  if ((IO8(0x3c58b) & 8) != 0) {
    decrement_state_counters();
  }
  return;
}
