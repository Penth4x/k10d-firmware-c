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
  
  ae_reset_flag_after_call();
  afs_clear_byte_array_if_flag_unset();
  IO8(0x3c58a) = 0;
  IO8(0x3c58b) = 0;
  IO8(0x3c58c) = 0;
  IO8(0x3c580) = 0;
  IO8(0x3c581) = 0;
  IO8(0x3c582) = 0;
  IO8(0x3c5a2) = 0;
  IO16(0x3c57c) = 0;
  IO8(0x3c57e) = IO8(0x3c3a3);
  ae_compute_flag_adjusted_offsets();
  ae_split_and_store_value();
  clamp_value_to_range_000c5594();
  clamp_min_to_28();
  ae_conditional_compute_adjusted_offset();
  if ((BITS8(0x3c580).b0 == 0)) {
    bVar1 = IO8(0x3c4d0) & 0xbf;
    if ((((BITS8(0x3c022).b1 == 0)) && ((IO8(0x3c4d1) & 1) != 0)) && ((IO8(0x3c4d1) & 8) != 0)) {
      IO8(0x3c4d0) = bVar1;
      if ((IO8(0x3c4d3) & 4) != 0) {
        ae_quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
      }
      ae_compute_buffer_size_and_flags();
      if (((BITS8(0x3c127).b3 == 0)) || ((IO8(0x3c4d3) & 4) != 0)) {
        ae_transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
      }
      if (IO8(0x3c440) == '\a') {
        BITS8(0x3c581).b6 = 1;
      }
      ae_compute_shift_parameter(IO8(0x3c471));
      ae_set_flag_if_below_threshold();
      ae_compute_buffer_status_value();
    }
    else if (((((BITS8(0x3c022).b1 == 0)) && ((IO8(0x3c4d1) & 1) == 0)) &&
             (((IO8(0x3c4d1) & 8) == 0 && (((BITS8(0x3c4d0).b7 == 0) && (IO8(0x3c3b2) == '\x01')))
              ))) && (((BITS8(0x3ce06).b5 != 0) &&
                      (((BITS8(0x3ce06).b6 != 0) && ((BITS8(0x3ce08).b3 == 0))))))) {
      if ((BITS8(0x3c4de).b1 == 0)) {
        IO8(0x3c4d0) = bVar1;
        ae_compute_buffer_size_and_flags();
        if ((BITS8(0x3c127).b3 == 0)) {
          ae_transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
        }
        ae_compute_shift_parameter(IO8(0x3c471));
        ae_set_flag_if_below_threshold();
        ae_compute_buffer_status_value();
        BITS8(0x3c4d0).b6 = 1;
      }
      else {
        IO8(0x3c4d1) = IO8(0x3c4d1) & 0xf7;
        if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
          IO8(0x3c4d1) = IO8(0x3c4d1) | 8;
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
        IO8(0x3c4d0) = bVar1;
        ae_quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
        ae_compute_buffer_size_and_flags();
        if ((IO8(0x3c4d3) & 4) != 0) {
          ae_transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
        }
        ae_compute_shift_parameter(IO8(0x3c471));
        ae_set_flag_if_below_threshold();
        ae_compute_buffer_status_value();
        BITS8(0x3c4d0).b6 = 1;
        BITS8(0x3c581).b6 = 1;
      }
    }
    else {
      IO8(0x3c4d0) = bVar1;
      ae_quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
      ae_compute_buffer_size_and_flags();
      ae_transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
      ae_compute_shift_parameter(IO8(0x3c471));
      ae_set_flag_if_below_threshold();
      ae_compute_buffer_status_value();
      bVar1 = IO8(0x3c4d1) & 0xf7;
      IO8(0x3c4d3) = IO8(0x3c4d3) & 0xfb;
      if ((IO8(0x3c4d1) & 1) == 0) {
        IO8(0x3c4d1) = bVar1;
        if (((((IO8(0x3c3b2) == '\x01') && ((BITS8(0x3c4d0).b7 == 0))) &&
             ((BITS8(0x3ce06).b5 != 0))) &&
            (((BITS8(0x3ce06).b6 != 0) && ((BITS8(0x3ce08).b3 == 0))))) &&
           (((IO8(0x3c440) == '\b' && (((BITS8(0x3c4de).b0 == 0) && ((BITS8(0x3c4df).b3 == 0))))) ||
            (IO8(0x3c440) == '\a')))) {
          IO8(0x3c4d1) = bVar1 | 8;
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
      }
      else {
        IO8(0x3c4d1) = bVar1 | 8;
        if ((((IO8(0x3c440) == '\b') && ((BITS8(0x3c4de).b0 == 0))) && ((BITS8(0x3c4df).b3 == 0))) ||
           (IO8(0x3c440) == '\a')) {
          IO8(0x3c4d3) = IO8(0x3c4d3) | 4;
        }
      }
      if ((IO8(0x3c4d3) & 4) == 0) {
        IO16(0x3c58e) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      }
    }
    if ((BITS8(0x3c5a2).b1 != 0)) {
      BITS8(0x3c5a2).b0 = 1;
    }
  }
  ae_update_status_flag_bits_a();
  if ((BITS8(0x3c036).b0 == 0)) {
    ae_check_two_flag_conditions();
  }
  ae_check_and_call_subroutine();
  ae_clear_flag_and_conditional_call();
  ae_compute_buffer_status_value();
  dispatch_state_machine_000c4e5e();
  if (((BITS8(0x3c127).b3 != 0)) && (IO8(0x3c565) <= IO8(0x3c576))) {
    BITS8(0x3c582).b2 = 1;
    IO16(0x3c57c) = ae_quantize_value_to_steps();
    dispatch_state_machine_000c4e5e();
  }
  if (((IO8(0x3c3b6) == '\x01') && ((BITS8(0x3c036).b0 == 0))) && ((BITS8(0x3c198).b0 == 0))) {
    IO8(0x3c58b) = IO8(0x3c58b) & 0xbf | 0x80;
  }
  if ((BITS8(0x3c58b).b6 == 0)) {
    IO8(0x3c493) = -1;
  }
  ae_compute_and_store_offset_value();
  ae_update_flag_based_on_state();
  ae_compute_signed_byte_state();
  ae_update_flag_bits_0x20_and();
  ae_assemble_and_dispatch_status();
  initialize_status_flags_000c8950();
  IO8(0x3c57f) = IO8(0x3c566);
  if (((BITS8(0x3c589).b0 != 0)) &&
     (((IO8(0x3c492) == '\v' || (IO8(0x3c492) == '\f')) ||
      ((IO8(0x3c492) == '\r' || ((IO8(0x3c492) == '\x0f' || (IO8(0x3c492) == '\x16')))))))) {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  if (((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) || (IO8(0x3c493) == '\n')) {
    IO8(0x3c07e) = IO8(0x3c07e) & 0xf9;
  }
  return;
}
