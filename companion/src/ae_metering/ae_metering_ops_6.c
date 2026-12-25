/* ae_metering_ops_6.c - Consolidated from 20 single-function .c files.
 * VA range: 0x000c5500..0x000c5e7f. Arithmetic/flag-focused names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6b. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d handle_special_char_input @ 0x000c5526
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes specific control characters by clearing a flag and dispatching to a handler
 *   based on a state byte.
 * summary:
 *   Checks if DAT_0003c493 contains a tab, newline, or backspace character. If so, and if
 *   DAT_0003c492 matches a set of control characters, it clears bit 4 of DAT_0003c4de and
 *   sets DAT_0003c493 to -1. It then calls ae_dispatch_on_state_value and branches to
 *   either ae_update_clamped_value_and_flags or ae_compute_clamped_offset_and_update_registers
 *   depending on whether DAT_0003c440 equals 7.
 * @end */
void __attribute__((noinline, noipa)) ae_handle_special_char_input(void)

{
  if (((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\n')) || (IO8(0x3c493) == '\t')) {
    if ((((IO8(0x3c492) == '\v') || (IO8(0x3c492) == '\r')) ||
        ((IO8(0x3c492) == '\x0f' || ((IO8(0x3c492) == '\x16' || (IO8(0x3c492) == '\f')))))) ||
       (IO8(0x3c492) == '\0')) {
      IO8(0x3c493) = -1;
      BITS8(0x3c4de).b4 = 0;
    }
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  return;
}

/* @k10d clamp_value_to_range_000c5594 @ 0x000c5594
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a value stored at DAT_0003c481 to the range defined by DAT_0003c576 and
 *   DAT_0003c577.
 * summary:
 *   The function first computes the minimum of DAT_0003c481 and DAT_0003c577, storing the
 *   result in DAT_0003c480. It then ensures this value is not less than DAT_0003c576 by
 *   replacing it with DAT_0003c576 if it is. This effectively clamps the input value to the
 *   interval [DAT_0003c576, DAT_0003c577]. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_value_to_range_low(void)

{
  if (IO8(0x3c481) < IO8(0x3c577)) {
    IO8(0x3c480) = IO8(0x3c481);
  }
  else {
    IO8(0x3c480) = IO8(0x3c577);
  }
  if (IO8(0x3c480) <= IO8(0x3c576)) {
    IO8(0x3c480) = IO8(0x3c576);
  }
  return;
}

/* @k10d clamp_min_to_28 @ 0x000c55c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes the minimum of two globals and clamps the result to a minimum of 0x1c.
 * summary:
 *   Reads DAT_0003c47e and DAT_0003c578, stores the smaller value into DAT_0003c47d, then
 *   forces DAT_0003c47d to 0x1c if it is below 0x1d. No callees are invoked and no other
 *   memory is touched. The role of the three globals is not determinable from the
 *   pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_min_to_28(void)

{
  if (IO8(0x3c47e) < IO8(0x3c578)) {
    IO8(0x3c47d) = IO8(0x3c47e);
  }
  else {
    IO8(0x3c47d) = IO8(0x3c578);
  }
  if (IO8(0x3c47d) < 0x1d) {
    IO8(0x3c47d) = 0x1c;
  }
  return;
}

/* @k10d classify_value_by_thresholds @ 0x000c566c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns 0, 1, or 2 based on comparing a threshold pair against a value derived from two
 *   adjacent globals.
 * summary:
 *   Selects two threshold constants (uVar4, uVar3) based on param_1 (0, 1, 2, or other).
 *   Computes a value from DAT_0003c52e and DAT_0003c52f. Returns 1 if the first threshold
 *   is >= the computed value, otherwise returns 2 if the second threshold is >= the
 *   computed value, else 0. No callees are invoked.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_classify_value_by_thresholds(int param_1)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = 0x50;
  uVar3 = 0x80;
  if (param_1 == 1) {
    uVar4 = 0x54;
  }
  else if (param_1 == 2) {
    uVar4 = 0x4c;
    uVar3 = 0x84;
  }
  else if (param_1 == 0) {
    uVar3 = 0x7c;
  }
  uVar1 = (uint)IO8(0x3c52e) + (uint)IO8(0x3c52f) >> 1;
  if (uVar4 < uVar1) {
    if (uVar3 < uVar1) {
      uVar2 = 0;
    }
    else {
      uVar2 = 2;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

/* @k10d compute_clamped_byte_value @ 0x000c56ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Computes a byte value from multiple global state variables, applying range clamping
 *   between 0x24 and 0xff.
 * summary:
 *   The function selects a base value from several global variables
 *   (DAT_0003c520-DAT_0003c52b) based on flags in DAT_0003c396, DAT_0003f325, and
 *   DAT_0003ce06. It may call unsigned_divide or divide_two_integers to transform the
 *   value, then clamps the result to the range [0x24, 0xff] before returning it. The
 *   specific meaning of the input globals and the transformation functions is not
 *   determinable from the pseudocode alone.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_clamped_byte_value(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  uint uVar7;
  
  iVar1 = 0;
  if ((BITS8(0x3c396).b1 == 0)) {
    if ((BITS8(0x3f325).b0 == 0)) {
      iVar3 = 0;
      iVar5 = 7;
      iVar6 = 0;
      do {
        iVar1 = iVar1 + (uint)(byte)(&DAT_0003c520)[iVar3];
        iVar6 = iVar6 + (uint)(byte)(&DAT_0003c521)[iVar3];
        iVar3 = iVar3 + 2;
        iVar5 = iVar5 + -1;
      } while (0 < iVar5);
      uVar2 = unsigned_divide(iVar1 + iVar6,0xe);
    }
    else if ((BITS8(0x3ce06).b5 == 0)) {
      switch(IO8(0x3c467)) {
      case 1:
        uVar2 = (uint)IO8(0x3c523);
        break;
      default:
        uVar2 = (uint)IO8(0x3c520) + (uint)IO8(0x3c521) >> 1;
        break;
      case 3:
        uVar2 = (uint)IO8(0x3c522);
        break;
      case 4:
        uVar2 = (uint)IO8(0x3c529);
        break;
      case 5:
        uVar2 = (uint)IO8(0x3c527);
        break;
      case 6:
        uVar2 = (uint)IO8(0x3c520);
        break;
      case 7:
        uVar2 = (uint)IO8(0x3c526);
        break;
      case 8:
        uVar2 = (uint)IO8(0x3c528);
        break;
      case 9:
        uVar2 = (uint)IO8(0x3c52b);
        break;
      case 0xb:
        uVar2 = (uint)IO8(0x3c52a);
      }
    }
    else {
      switch(IO8(0x3cc6e)) {
      case 1:
      case 0xb:
        uVar2 = (uint)IO8(0x3c52b);
        break;
      default:
        uVar2 = (uint)IO8(0x3c520) + (uint)IO8(0x3c521) >> 1;
        break;
      case 3:
      case 0xf:
        uVar2 = (uint)IO8(0x3c52a);
        break;
      case 4:
      case 0x12:
        uVar2 = (uint)IO8(0x3c527);
        break;
      case 5:
      case 0x13:
        uVar2 = (uint)IO8(0x3c520);
        break;
      case 6:
      case 0x14:
        uVar2 = (uint)IO8(0x3c526);
        break;
      case 7:
      case 0xc:
        uVar2 = (uint)IO8(0x3c523);
        break;
      case 9:
      case 0x10:
        uVar2 = (uint)IO8(0x3c522);
        break;
      case 10:
        uVar2 = (uint)IO8(0x3c528);
        break;
      case 0x11:
        uVar2 = (uint)IO8(0x3c529);
      }
    }
    if (uVar2 < 0x24) {
      uVar2 = 0x24;
    }
    if (0xd4 < uVar2) {
      uVar2 = 0xd4;
    }
    if (((IO8(0x3f32c) == 0) && (IO16(0x3f32e) == 0)) && (IO8(0x3f32d) == 0)) {
      uVar4 = 0x5c;
      iVar1 = 0x24;
      uVar7 = 0x80;
    }
    else {
      uVar4 = (uint)IO8(0x3f32c);
      iVar1 = (int)IO16(0x3f32e);
      uVar7 = (uint)IO8(0x3f32d);
    }
    iVar3 = divide_two_integers(uVar2 * uVar4,0x40);
    uVar2 = iVar3 + iVar1;
    if (iVar3 + iVar1 < (int)uVar7) {
      uVar2 = uVar7;
    }
    if (0xff < (int)uVar2) {
      uVar2 = 0xff;
    }
  }
  else {
    uVar2 = (uint)IO8(0x3c054);
  }
  return uVar2 & 0xff;
}

/* @k10d check_two_flag_bits_000c5838 @ 0x000c5838
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 or 0 based on the state of bit 1 in DAT_0003c396 and bit 7 in DAT_0003c4d2.
 * summary:
 *   The function ignores its input argument if DAT_0003c396 has bit 1 set, returning the
 *   original value. If bit 1 is clear, it returns 1 if bit 7 of DAT_0003c4d2 is clear, or 0
 *   if bit 7 is set. No callees are invoked, and the specific roles of the two global
 *   variables are not determinable from the pseudocode alone.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_check_two_flag_bits(uint32_t param_1)

{
  if ((BITS8(0x3c396).b1 == 0)) {
    if ((BITS8(0x3c4d2).b7 == 0)) {
      param_1 = 1;
    }
    else {
      param_1 = 0;
    }
  }
  return param_1;
}

/* @k10d copy_two_byte_value @ 0x000c5986
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies a 16-bit value from DAT_0003f328 into two adjacent bytes at DAT_0003c49e.
 * summary:
 *   The function reads the 16-bit value at DAT_0003f328 and writes it to the two
 *   consecutive byte locations DAT_0003c49e and DAT_0003c49f. It has no callees and
 *   performs no other operations. The specific roles of these data symbols are not
 *   determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_copy_two_byte_value(void)

{
  IO8(0x3c49e) = IO8(0x3f328);
  IO8(0x3c49f) = IO8(0x3f328);
  return;
}

/* @k10d dispatch_state_handler_000c599c @ 0x000c599c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Dispatches to one of several handler functions based on the value of DAT_0003c440 and
 *   sets two bits in DAT_0003c58c.
 * summary:
 *   The function uses a switch statement on the global variable DAT_0003c440 to call one of
 *   nine different sub-functions (ae_compute_and_store_clamped_value through ae_compute_offset_and_update_flags).
 *   After the dispatch, it checks two conditions involving DAT_0003c5a2 and DAT_0003c58c to
 *   set bit 0 and bit 1 of DAT_0003c58c respectively. The specific roles of the callees and
 *   the meaning of the state variables are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_handler(void)

{
  switch(IO8(0x3c440)) {
  case 0:
  case 1:
  case 6:
    ae_compute_and_store_clamped_value();
    break;
  case 2:
    ae_update_counter_and_adjust_value();
    break;
  case 3:
    ae_advance_buffer_pointer_on_event();
    break;
  case 4:
    ae_update_counter_and_adjust_value_b();
    break;
  case 5:
    ae_adjust_buffer_pointer_and_flags();
    break;
  case 7:
    ae_select_and_call_pair();
    break;
  case 8:
    ae_select_and_dispatch_state_pair();
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    ae_compute_offset_and_update_flags();
    break;
  case 0x11:
    ae_branch_on_three_flag_bits();
  }
  if (((IO8(0x3c5a2) & 1) != 0) || ((IO8(0x3c58c) & 0x10) != 0)) {
    IO8(0x3c58c) = IO8(0x3c58c) | 1;
  }
  if (((IO8(0x3c5a2) & 1) != 0) || ((IO8(0x3c58c) & 0x20) != 0)) {
    IO8(0x3c58c) = IO8(0x3c58c) | 2;
  }
  return;
}

/* @k10d select_and_dispatch_state_pair @ 0x000c59fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects a pair of ae_values from DAT_0003c4xx globals based on flag bits and passes them
 *   to ae_update_pair_with_mode_offsets.
 * summary:
 *   The function branches on bits in DAT_0003c4de, DAT_0003c4df, and DAT_0003c4d0. In the
 *   primary path, it calls ae_update_pair_with_mode_offsets with either (DAT_0003c47d,
 *   DAT_0003c480) or (DAT_0003c496, DAT_0003c497) depending on bit 5 of DAT_0003c4d0. If
 *   bit 3 of DAT_0003c4df is set, it sets DAT_0003c564 to 0x80 and calls
 *   ae_update_pair_with_mode_offsets with 0x80 as the first argument. If bit 0 of DAT_0003c4de
 *   is set, it sets DAT_0003c564 to 0x74, copies DAT_0003c480 to DAT_0003c565, and masks
 *   bits in DAT_0003c581 and DAT_0003c5a2. The role of the specific data ae_values and the
 *   callee ae_update_pair_with_mode_offsets is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_select_and_dispatch_state_pair(void)

{
  if ((BITS8(0x3c4de).b0 == 0)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      if ((BITS8(0x3c4d0).b5 == 0)) {
        ae_update_pair_with_mode_offsets(IO8(0x3c47d),IO8(0x3c480));
      }
      else {
        ae_update_pair_with_mode_offsets(IO8(0x3c496),IO8(0x3c497));
      }
    }
    else {
      IO8(0x3c564) = 0x80;
      if ((BITS8(0x3c4d0).b5 == 0)) {
        ae_update_pair_with_mode_offsets(0x80,IO8(0x3c480));
      }
      else {
        ae_update_pair_with_mode_offsets(0x80,IO8(0x3c497));
      }
    }
  }
  else {
    IO8(0x3c564) = 0x74;
    IO8(0x3c565) = IO8(0x3c480);
    IO8(0x3c581) = IO8(0x3c581) & 0xfc;
    BITS8(0x3c5a2).b0 = 0;
  }
  return;
}

/* @k10d branch_on_three_flag_bits @ 0x000c5a74
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Reads three flag bytes and either calls a helper with a selected parameter or
 *   writes/masks three other flag bytes.
 * summary:
 *   Checks bit 0 of DAT_0003c4de, bit 3 of DAT_0003c4df, and bit 5 of DAT_0003c4d0. If the
 *   first two are clear, it calls ae_store_value_and_clear_flag with either DAT_0003c47d or
 *   DAT_0003c496 depending on bit 5 of DAT_0003c4d0. Otherwise, it writes 0x80 or 0x74 to
 *   DAT_0003c564 and masks bits in DAT_0003c581 and DAT_0003c5a2. The role of the DAT
 *   globals is not determinable from the code alone.
 * @end */
void __attribute__((noinline, noipa)) ae_branch_on_three_flag_bits(void)

{
  if ((BITS8(0x3c4de).b0 == 0)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      if ((BITS8(0x3c4d0).b5 == 0)) {
        ae_store_value_and_clear_flag(IO8(0x3c47d));
      }
      else {
        ae_store_value_and_clear_flag(IO8(0x3c496));
      }
    }
    else {
      IO8(0x3c564) = 0x80;
      IO8(0x3c581) = IO8(0x3c581) & 0xfc;
      BITS8(0x3c5a2).b0 = 0;
    }
  }
  else {
    IO8(0x3c564) = 0x74;
    IO8(0x3c581) = IO8(0x3c581) & 0xfc;
    BITS8(0x3c5a2).b0 = 0;
  }
  return;
}

/* @k10d select_and_call_pair @ 0x000c5ad0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects one of two data pairs based on a bit in DAT_0003c4d0 and passes them to
 *   ae_update_pair_with_mode_offsets.
 * summary:
 *   Checks bit 5 (0x20) of the global DAT_0003c4d0. If clear, it calls
 *   ae_update_pair_with_mode_offsets with DAT_0003c47d and DAT_0003c480. If set, it calls
 *   ae_update_pair_with_mode_offsets with DAT_0003c496 and DAT_0003c497. The specific roles of
 *   the data pairs and the callee are unknown.
 * @end */
void __attribute__((noinline, noipa)) ae_select_and_call_pair(void)

{
  if ((BITS8(0x3c4d0).b5 == 0)) {
    ae_update_pair_with_mode_offsets(IO8(0x3c47d),IO8(0x3c480));
  }
  else {
    ae_update_pair_with_mode_offsets(IO8(0x3c496),IO8(0x3c497));
  }
  return;
}

/* @k10d compute_and_store_clamped_value @ 0x000c5afc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calculates a value from global parameters, clamps it against limits, and stores the
 *   result in global variables.
 * summary:
 *   The function retrieves parameters via helper calls and performs arithmetic on
 *   DAT_0003c562 and DAT_0003c576. It clamps the resulting value against limits obtained
 *   from ae_clamp_value_with_flags and ae_call_callee_with_fixed_args, with conditional adjustments based
 *   on DAT_0003c444. The final value is stored in DAT_0003c564 and DAT_0003c565, followed
 *   by calls to ae_compute_and_store_two_byte_result, ae_update_status_flag_bits_c, and
 *   ae_check_counter_delta_and_set_flag.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_store_clamped_value(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined4 uVar8;
  
  iVar1 = ae_map_state_to_index(3);
  iVar2 = ae_compute_value_from_mode_flags(0x2a);
  iVar3 = ae_adjust_param_by_flag(0);
  uVar4 = ae_compute_mode_adjusted_value(IO8(0x3c576));
  uVar5 = ae_clamp_value_to_limit(IO8(0x3c576),uVar4);
  iVar6 = ae_compute_mode_scaled_value(0x1c);
  iVar1 = ae_clamp_value_to_range_high((((uint)IO16(0x3c562) * iVar1 >> 3) + iVar2) - iVar3,iVar6);
  uVar7 = ae_clamp_value_with_flags(iVar1);
  if (((((int)uVar7 <= (int)uVar4) && (iVar1 = ae_call_callee_with_fixed_args(uVar4), uVar7 = uVar4, iVar1 <= iVar6))
      && (uVar7 = ae_clamp_value_with_flags(iVar6), iVar1 = iVar6, (int)uVar7 <= (int)uVar5)) &&
     (iVar1 = ae_call_callee_with_fixed_args(uVar5), uVar7 = uVar5, iVar1 < 0x1d)) {
    iVar1 = 0x1c;
    uVar7 = ae_clamp_value_with_flags(0x1c);
  }
  if (IO8(0x3c444) == '\0') {
    uVar4 = (((int)(uint)IO16(0x3c562) >> 2) + (uint)(IO8(0x3c577) >> 1)) - 0x12;
    if ((int)uVar4 < (int)(uint)IO8(0x3c576)) {
      uVar4 = (uint)IO8(0x3c576);
    }
    if (((int)uVar4 < (int)uVar7) && (iVar1 = ae_call_callee_with_fixed_args(uVar4), uVar7 = uVar4, iVar1 < 0x1d)) {
      iVar1 = 0x1c;
      uVar7 = ae_clamp_value_with_flags(0x1c);
    }
  }
  uVar8 = ae_conditional_override_param2(iVar1,uVar7);
  IO8(0x3c564) = ae_conditional_param_override(uVar8,iVar1);
  IO8(0x3c565) = (undefined1)uVar8;
  if (((IO8(0x3c440) == '\x06') && ((IO8(0x3c3be) == '\x01' || (IO8(0x3c3be) == '\x02')))) ||
     ((IO8(0x3c440) == '\0' && ((IO8(0x3c3bd) == '\x01' || (IO8(0x3c3bd) == '\x02')))))) {
    ae_compute_and_store_two_byte_result();
  }
  ae_update_status_flag_bits_c();
  ae_check_counter_delta_and_set_flag(0);
  return;
}

/* @k10d map_state_to_index @ 0x000c5c60
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Returns a small integer index derived from the value of global DAT_0003c444.
 * summary:
 *   Reads the byte at DAT_0003c444 and maps it to one of three ae_values: 3 if zero, 1 if 0x01
 *   or 0x03, 2 if 0x02, otherwise returns the input argument unchanged. No memory writes or
 *   callees are involved. The role of DAT_0003c444 is not determinable from this code
 *   alone.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_map_state_to_index(uint32_t param_1)

{
  if (IO8(0x3c444) == '\0') {
    param_1 = 3;
  }
  else if ((IO8(0x3c444) == '\x01') || (IO8(0x3c444) == '\x03')) {
    param_1 = 1;
  }
  else if (IO8(0x3c444) == '\x02') {
    param_1 = 2;
  }
  return param_1;
}

/* @k10d compute_value_from_mode_flags @ 0x000c5c8a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns a computed or constant value based on the state of DAT_0003c444 and
 *   DAT_0003c127.
 * summary:
 *   The function branches on the value of DAT_0003c444 (0, 1, 2, or 3) and the bit 2 of
 *   DAT_0003c127. For specific combinations, it calls ae_compute_and_write_scaled_value and
 *   divide_two_integers to calculate the result; otherwise, it returns hardcoded constants
 *   like 0x2a, 0x7e, or 0x38. The input parameter is overwritten and used as the return
 *   value.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_value_from_mode_flags(uint param_1)

{
  int iVar1;
  
  if (IO8(0x3c444) == '\0') {
    if ((BITS8(0x3c127).b2 == 0)) {
      iVar1 = ae_compute_and_write_scaled_value();
      param_1 = (uint)(iVar1 * 5) >> 3;
    }
    else {
      param_1 = 0x2a;
    }
  }
  else if ((IO8(0x3c444) == '\x01') || (IO8(0x3c444) == '\x03')) {
    param_1 = 0x7e;
  }
  else if (IO8(0x3c444) == '\x02') {
    if ((BITS8(0x3c127).b2 == 0)) {
      iVar1 = ae_compute_and_write_scaled_value();
      param_1 = divide_two_integers(iVar1 * 3,4);
    }
    else {
      param_1 = 0x38;
    }
  }
  return param_1;
}

/* @k10d adjust_param_by_flag @ 0x000c5cee
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally modifies the input parameter based on two global flag bytes before
 *   returning it.
 * summary:
 *   The function checks DAT_0003c444 and bit 3 of DAT_0003c127. If DAT_0003c444 is 0 and
 *   bit 3 is set, it returns a value derived from DAT_0003c576. If DAT_0003c444 is 2 and
 *   bit 3 is set, it calls ae_compute_centered_offset and passes the result to
 *   divide_two_integers with argument 4. Otherwise, it returns the original param_1
 *   unchanged. The specific meaning of the global variables and the callees is not
 *   determinable from the provided context.
 * @end */
uint __attribute__((noinline, noipa)) ae_adjust_param_by_flag(uint param_1)

{
  undefined4 uVar1;
  
  if (IO8(0x3c444) == '\0') {
    if ((BITS8(0x3c127).b3 != 0)) {
      param_1 = (IO8(0x3c576) + 8) * 3 >> 3;
    }
  }
  else if ((IO8(0x3c444) == '\x02') && ((BITS8(0x3c127).b3 != 0))) {
    uVar1 = ae_compute_centered_offset();
    param_1 = divide_two_integers(uVar1,4);
  }
  return param_1;
}

/* @k10d compute_mode_adjusted_value @ 0x000c5d36
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Returns a value derived from a mode selector and several global state variables.
 * summary:
 *   The function branches on the value of DAT_0003c444 (0, 1, or 3) to determine a return
 *   value. It reads from globals like DAT_0003c576, DAT_0003c577, and DAT_0003c127,
 *   performing arithmetic that suggests calculating a position or size. The result is
 *   clamped or adjusted based on the specific mode and state flags.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_mode_adjusted_value(uint param_1)

{
  int iVar1;
  
  if (IO8(0x3c444) == '\0') {
    if (IO8(0x3c575) < 0x55) {
      param_1 = IO8(0x3c576) + 8;
    }
  }
  else if (IO8(0x3c444) == '\x01') {
    if ((BITS8(0x3c127).b3 != 0)) {
      param_1 = IO8(0x3c576) + 8;
    }
  }
  else if (IO8(0x3c444) == '\x03') {
    if (((BITS8(0x3c127).b5 == 0)) && ((BITS8(0x3c127).b4 == 0))) {
      if (IO8(0x3c576) < 0x6d) {
        iVar1 = 0x6c - (uint)IO8(0x3c576);
      }
      else {
        iVar1 = 0;
      }
      param_1 = (uint)IO8(0x3c576) + iVar1 / 2 + 8;
    }
    else {
      param_1 = ((IO8(0x3c119) & 0xf0) >> 2) + 0x4c;
    }
    if ((int)(uint)IO8(0x3c577) < (int)param_1) {
      param_1 = (uint)IO8(0x3c577);
    }
  }
  return param_1;
}

/* @k10d clamp_value_to_limit @ 0x000c5dba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns the minimum of param_2 and a computed limit, or param_1 if conditions are not
 *   met.
 * summary:
 *   The function checks if DAT_0003c444 equals 3 and if either bit 5 or bit 4 of
 *   DAT_0003c127 is set. If these conditions are met and param_2 is less than (DAT_0003c576
 *   + 8), it returns param_2; otherwise, it returns param_1. This acts as a conditional
 *   clamping or min-selection operation based on global state flags.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_value_to_limit(int param_1,int param_2)

{
  if ((IO8(0x3c444) == '\x03') &&
     (((param_1 = IO8(0x3c576) + 8, (BITS8(0x3c127).b5 != 0) || ((BITS8(0x3c127).b4 != 0))) &&
      (param_2 < param_1)))) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d FUN_000c5de0 @ 0x000c5de0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline, noipa)) ae_compute_mode_scaled_value(int param_1)

{
  if (IO8(0x3c444) == '\0') {
    if ((BITS8(0x3c127).b3 == 0)) {
      param_1 = 100;
    }
    else {
      param_1 = ae_compute_and_write_scaled_value();
      param_1 = param_1 + -0x10;
    }
  }
  else if (IO8(0x3c444) == '\x01') {
    if ((BITS8(0x3c127).b3 != 0)) {
      param_1 = ae_compute_and_write_scaled_value();
    }
  }
  else if (IO8(0x3c444) == '\x03') {
    param_1 = ae_compute_and_write_scaled_value();
  }
  else if (IO8(0x3c444) == '\x02') {
    if ((BITS8(0x3c127).b3 != 0)) {
      param_1 = ae_compute_and_write_scaled_value();
      param_1 = param_1 + -8;
    }
  }
  else if ((BITS8(0x3c127).b3 == 0)) {
    param_1 = 100;
  }
  else {
    param_1 = ae_compute_and_write_scaled_value();
    param_1 = param_1 + -0x10;
  }
  return param_1;
}

/* @k10d clamp_value_to_range_000c5e50 @ 0x000c5e50
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a value to a minimum of 0x1c and maximum of 0xa4, then ensures it is at least
 *   param_2.
 * summary:
 *   The function takes two integer parameters. It first clamps param_1 to the range [0x1c,
 *   0xa4]. It then compares the clamped value with param_2 and returns the larger of the
 *   two. This effectively returns max(clamp(param_1, 0x1c, 0xa4), param_2). No memory
 *   accesses or external calls are made.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_value_to_range_high(int param_1,int param_2)

{
  if (param_1 < 0) {
    param_1 = 0x1c;
  }
  if (0xa4 < param_1) {
    param_1 = 0xa4;
  }
  if (param_1 < param_2) {
    param_1 = param_2;
  }
  return param_1;
}

/* @k10d conditional_override_param2 @ 0x000c5e66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns param_2, or the result of ae_clamp_value_with_flags if bits 6 or 7 of DAT_0003c58a are set.
 * summary:
 *   Checks bits 0x40 and 0x80 of the global DAT_0003c58a. If either is set, it calls
 *   ae_clamp_value_with_flags and returns that value, ignoring param_2. Otherwise it returns param_2
 *   unchanged. The role of DAT_0003c58a and ae_clamp_value_with_flags is not determinable from the given
 *   information.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_conditional_override_param2(uint32_t param_1,uint32_t param_2)

{
  if (((BITS8(0x3c58a).b6 != 0)) || ((BITS8(0x3c58a).b7 != 0))) {
    param_2 = ae_clamp_value_with_flags(param_1);
  }
  return param_2;
}
