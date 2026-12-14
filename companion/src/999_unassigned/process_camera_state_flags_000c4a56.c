/* @k10d process_camera_state_flags_000c4a56 @ 0x000c4a56
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state flags and calls a sequence of subsystem handlers based on
 *   complex conditional logic.
 * summary:
 *   The function initializes several global state variables to zero and then evaluates a
 *   large decision tree involving multiple flag registers (DAT_0003c4d0, DAT_0003c4d1,
 *   etc.). Depending on the state, it calls various unverified helper functions and
 *   modifies specific bits in the state registers. It concludes by calling a final set of
 *   handlers and updating additional status flags.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_camera_state_flags_000c4a56(void)

{
  byte bVar1;
  
  reset_flag_after_call();
  clear_byte_array_if_flag_unset();
  IO8(0x3c58a) = 0;
  IO8(0x3c58b) = 0;
  IO8(0x3c58c) = 0;
  IO8(0x3c580) = 0;
  IO8(0x3c581) = 0;
  IO8(0x3c582) = 0;
  IO8(0x3c5a2) = 0;
  IO16(0x3c57c) = 0;
  IO8(0x3c57e) = IO8(0x3c3a3);
  compute_flag_adjusted_offsets();
  split_and_store_value();
  clamp_value_to_range_000c5594();
  clamp_min_to_28();
  FUN_000c1954();
  if ((IO8(0x3c580) & 1) == 0) {
    bVar1 = IO8(0x3c4d0) & 0xbf;
    if ((((IO8(0x3c022) & 2) == 0) && ((IO8(0x3c4d1) & 1) != 0)) && ((IO8(0x3c4d1) & 8) != 0)) {
      IO8(0x3c4d0) = bVar1;
      if ((IO8(0x3c4d3) & 4) != 0) {
        quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
      }
      compute_buffer_size_and_flags();
      if (((IO8(0x3c127) & 8) == 0) || ((IO8(0x3c4d3) & 4) != 0)) {
        transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
      }
      if (IO8(0x3c440) == '\a') {
        IO8(0x3c581) = IO8(0x3c581) | 0x40;
      }
      compute_shift_parameter(IO8(0x3c471));
      set_flag_if_below_threshold();
      FUN_000c145c();
    }
    else if (((((IO8(0x3c022) & 2) == 0) && ((IO8(0x3c4d1) & 1) == 0)) &&
             (((IO8(0x3c4d1) & 8) == 0 && (((IO8(0x3c4d0) & 0x80) == 0 && (IO8(0x3c3b2) == '\x01')))
              ))) && (((IO8(0x3ce06) & 0x20) != 0 &&
                      (((IO8(0x3ce06) & 0x40) != 0 && ((IO8(0x3ce08) & 8) == 0)))))) {
      if ((IO8(0x3c4de) & 2) == 0) {
        IO8(0x3c4d0) = bVar1;
        compute_buffer_size_and_flags();
        if ((IO8(0x3c127) & 8) == 0) {
          transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
        }
        compute_shift_parameter(IO8(0x3c471));
        set_flag_if_below_threshold();
        FUN_000c145c();
        IO8(0x3c4d0) = IO8(0x3c4d0) | 0x40;
      }
      else {
        IO8(0x3c4d1) = IO8(0x3c4d1) & 0xf7;
        if (((IO8(0x3c4de) & 1) == 0) && ((IO8(0x3c4df) & 8) == 0)) {
          IO8(0x3c4d1) = IO8(0x3c4d1) | 8;
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
        IO8(0x3c4d0) = bVar1;
        quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
        compute_buffer_size_and_flags();
        if ((IO8(0x3c4d3) & 4) != 0) {
          transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
        }
        compute_shift_parameter(IO8(0x3c471));
        set_flag_if_below_threshold();
        FUN_000c145c();
        IO8(0x3c4d0) = IO8(0x3c4d0) | 0x40;
        IO8(0x3c581) = IO8(0x3c581) | 0x40;
      }
    }
    else {
      IO8(0x3c4d0) = bVar1;
      quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
      compute_buffer_size_and_flags();
      transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
      compute_shift_parameter(IO8(0x3c471));
      set_flag_if_below_threshold();
      FUN_000c145c();
      bVar1 = IO8(0x3c4d1) & 0xf7;
      IO8(0x3c4d3) = IO8(0x3c4d3) & 0xfb;
      if ((IO8(0x3c4d1) & 1) == 0) {
        IO8(0x3c4d1) = bVar1;
        if (((((IO8(0x3c3b2) == '\x01') && ((IO8(0x3c4d0) & 0x80) == 0)) &&
             ((IO8(0x3ce06) & 0x20) != 0)) &&
            (((IO8(0x3ce06) & 0x40) != 0 && ((IO8(0x3ce08) & 8) == 0)))) &&
           (((IO8(0x3c440) == '\b' && (((IO8(0x3c4de) & 1) == 0 && ((IO8(0x3c4df) & 8) == 0)))) ||
            (IO8(0x3c440) == '\a')))) {
          IO8(0x3c4d1) = bVar1 | 8;
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
      }
      else {
        IO8(0x3c4d1) = bVar1 | 8;
        if ((((IO8(0x3c440) == '\b') && ((IO8(0x3c4de) & 1) == 0)) && ((IO8(0x3c4df) & 8) == 0)) ||
           (IO8(0x3c440) == '\a')) {
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
      }
      if ((IO8(0x3c4d3) & 4) == 0) {
        IO16(0x3c58e) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      }
    }
    if ((IO8(0x3c5a2) & 2) != 0) {
      IO8(0x3c5a2) = IO8(0x3c5a2) | 1;
    }
  }
  update_status_flag_bits_000c35c2();
  if ((IO8(0x3c036) & 1) == 0) {
    check_two_flag_conditions_000c366e();
  }
  check_and_call_subroutine();
  clear_flag_and_conditional_call();
  FUN_000c145c();
  dispatch_state_machine_000c4e5e();
  if (((IO8(0x3c127) & 8) != 0) && (IO8(0x3c565) <= IO8(0x3c576))) {
    IO8(0x3c582) = IO8(0x3c582) | 4;
    IO16(0x3c57c) = quantize_value_to_steps();
    dispatch_state_machine_000c4e5e();
  }
  if (((IO8(0x3c3b6) == '\x01') && ((IO8(0x3c036) & 1) == 0)) && ((IO8(0x3c198) & 1) == 0)) {
    IO8(0x3c58b) = IO8(0x3c58b) & 0xbf | 0x80;
  }
  if ((IO8(0x3c58b) & 0x40) == 0) {
    IO8(0x3c493) = -1;
  }
  compute_and_store_offset_value();
  update_flag_based_on_state_000c1ee4();
  compute_signed_byte_state();
  update_flag_bits_0x20_and_0x20();
  FUN_000c209e();
  initialize_status_flags_000c8950();
  IO8(0x3c57f) = IO8(0x3c566);
  if (((IO8(0x3c589) & 1) != 0) &&
     (((IO8(0x3c492) == '\v' || (IO8(0x3c492) == '\f')) ||
      ((IO8(0x3c492) == '\r' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))))) {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  if (((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) || (IO8(0x3c493) == '\n')) {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  return;
}
