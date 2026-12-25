/* shutter_mirror_ops_4.c - Companion Shutter/Mirror Part 4 (0xcd830..0xce428)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d check_flag_and_clear_bit @ 0x000cd830
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Returns a boolean derived from DAT_0003ce01, conditionally clearing bit 4 of
 *   DAT_0003ce07 and calling compute_clamped_level_and_scaled_byte.
 * summary:
 *   The function checks a combination of conditions involving param_1 and bits 4 and 5 of
 *   DAT_0003ce06. If those conditions are met and bit 4 of DAT_0003ce07 is set, it clears
 *   that bit and calls compute_clamped_level_and_scaled_byte. It then computes the return
 *   value as the inverse of bit 0 of DAT_0003ce01. The roles of the DAT_0003ce0x globals
 *   and compute_clamped_level_and_scaled_byte are not determinable from the provided
 *   context.
 * @end */
byte __attribute__((noinline, noipa)) sm_check_flag_and_clear_bit(int param_1)

{
  byte bVar1;
  
  if (((param_1 != 0) || ((BITS8(0x3ce06).b5 != 0))) || (bVar1 = 0, (BITS8(0x3ce06).b4 != 0))) {
    if ((BITS8(0x3ce07).b4 != 0)) {
      BITS8(0x3ce07).b4 = 0;
      sm_compute_clamped_level_and_scaled_byte();
    }
    bVar1 = (IO8(0x3ce01) & 1 ^ 0xff) & 1;
  }
  return bVar1;
}


/* @k10d FUN_000cd86e @ 0x000cd86e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_flag_and_dispatch_status(uint32_t param_1)

{
  int iVar1;
  
  if ((BITS8(0x3ce00).b6 == 0)) {
    iVar1 = sm_compute_and_dispatch_flag();
    if (iVar1 == 0) {
      IO8(0x3ce00) = IO8(0x3ce00) | 0x80;
      sm_update_ce06_status_flags(1);
      param_1 = 0;
    }
    else if ((BITS8(0x3c4d6).b2 == 0)) {
      param_1 = 0;
    }
  }
  return param_1;
}


/* @k10d decrement_if_positive @ 0x000cd8a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Decments a global counter if it is non-negative and returns the new value.
 * summary:
 *   Checks if the global DAT_0003ce15 is greater than -1. If so, it decrements the value by
 *   1. It then returns the current value of DAT_0003ce15 as an integer. No other side
 *   effects or callees are present.
 * @end */
int __attribute__((noinline, noipa)) sm_decrement_if_positive(void)

{
  if (-1 < IO8(0x3ce15)) {
    IO8(0x3ce15) = IO8(0x3ce15) + -1;
  }
  return (int)IO8(0x3ce15);
}


/* @k10d FUN_000cd8be @ 0x000cd8be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_accumulate_offsets_and_update_state(void)

{
  short sVar1;
  short sVar2;
  int iVar3;
  
  sVar2 = 0;
  BITS8(0x3ce07).b6 = 0;
  BITS8(0x3ce7e).b0 = 0;
  BITS8(0x3ce08).b1 = 0;
  IO8(0x3ce10) = 1;
  conditional_call_gate();
  if ((IO8(0x3ce00) & 0x40) != 0) {
    sm_update_state_counters();
    af_safox_write_3ce05();
    IO8(0x3ce08) = IO8(0x3ce08) | 0x10;
    IO8(0x3ce06) = IO8(0x3ce06) & 0xef | 0x40;
    IO8(0x3ce10) = 3;
    if ((IO8(0x3c447) == '\x01') && (IO8(0x3ce2f) == 0)) {
      IO8(0x3ce2f) = IO8(0x3cbef) & 0xf;
    }
  }
  if (((IO8(0x3ce00) & 0x40) == 0) || (IO8(0x3c447) != '\x01')) {
    clear_flag_bit_and_counter();
  }
  sVar1 = IO16(0x3ce18);
  iVar3 = 0x12 - (uint)(IO8(0x3c564) >> 3);
  if (-1 < iVar3) {
    sVar2 = 1;
    for (; iVar3 != 0; iVar3 = iVar3 + -1) {
      sVar2 = sVar2 << 1;
    }
  }
  IO16(0x3ce38) = compute_offset_with_flag();
  IO16(0x3ce38) = IO16(0x3ce38) + sVar1;
  IO16(0x3ce18) = (IO8(0x3f4aa) & 0xf) + sVar2 + IO16(0x3c1f2);
  sVar2 = compute_offset_from_flags();
  IO16(0x3ce34) = IO16(0x3ce38);
  sm_accumulate_signed_offsets();
  sm_copy_two_record_blocks();
  IO16(0x3ce50) = IO16(0x3ce52);
  IO16(0x3ce3a) = -sVar2;
  IO16(0x3ce30) = -sVar2;
  return;
}


/* @k10d reset_state_flags_and_call_initializers_000cd9de @ 0x000cd9de
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears multiple state flags and calls a series of initialization functions based on
 *   current flag conditions.
 * summary:
 *   The function checks DAT_0003c022 and if clear, calls four functions and resets
 *   _DAT_0003ce7a. It then zeros several DAT_0003ce6x/7x variables, clears bit 3 of
 *   DAT_0003ce09, and conditionally calls set_dat_0003cd5c_to_0x7f based on DAT_0003ce01.
 *   It calls three more functions, clears bits in DAT_0003c180 and DAT_0003ce01, shifts
 *   DAT_0003f4a4 into DAT_0003ce15, masks DAT_0003ce00 and DAT_0003ce02, calls
 *   FUN_000cdaa4, and conditionally calls set_dat_0003cd5c_to_0x7f again. Finally it clears
 *   _DAT_0003ce76 if DAT_0003c4dd bit 1 is clear, zeros DAT_0003cfc7 and DAT_0003cef3, and
 *   returns 1.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_reset_state_flags_and_call_initializers(void)

{
  if ((BITS8(0x3c022).b0 == 0)) {
    clear_four_word_block();
    clear_four_word_globals();
    sm_poll_four_word_sequence();
    sm_clear_flag_and_call_handler();
    IO16(0x3ce7a) = 0;
  }
  IO16(0x3ce6a) = 0;
  IO16(0x3ce6e) = 0;
  IO16(0x3ce74) = 0;
  BITS8(0x3ce09).b3 = 0;
  if ((IO8(0x3ce01) & 1) != 0) {
    set_dat_0003cd5c_to_0x7f();
  }
  sm_compute_and_dispatch_adjusted_value();
  sm_update_state_counters();
  clear_bit_and_dispatch_state();
  BITS8(0x3c180).b3 = 0;
  IO8(0x3ce01) = IO8(0x3ce01) & 0x7f;
  IO8(0x3ce15) = (IO8(0x3f4a4) & 0xf) << 2;
  IO8(0x3ce00) = IO8(0x3ce00) & 7;
  IO8(0x3ce02) = IO8(0x3ce02) & 0xfc;
  sm_dispatch_transition_and_clear_fields();
  if ((IO8(0x3ce00) & 1) == 0) {
    set_dat_0003cd5c_to_0x7f();
  }
  if ((BITS8(0x3c4dd).b1 == 0)) {
    IO16(0x3ce76) = 0;
  }
  IO8(0x3cfc7) = 0;
  IO8(0x3cef3) = 0;
  return 1;
}


/* @k10d FUN_000cdaa4 @ 0x000cdaa4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_dispatch_transition_and_clear_fields(void)

{
  af_safox_set_3ce62_b2();
  IO8(0x3ce63) = 0;
  BITS8(0x3ce62).b3 = 0;
  IO16(0x3ce2c) = 0;
  sm_process_transition_flags();
  IO8(0x3ce01) = IO8(0x3ce01) & 0x8a;
  IO8(0x3ce02) = IO8(0x3ce02) & 0xb3;
  sm_dispatch_on_bit_flag();
  clear_byte_array_fields();
  af_safox_write_3ce05();
  sm_extract_nibble_from_byte();
  IO8(0x3ce10) = 1;
  return 1;
}


/* @k10d extract_nibble_from_byte @ 0x000cdafa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Extracts the lower or upper 4-bit nibble from a byte based on a flag bit.
 * summary:
 *   Checks bit 3 of DAT_0003ce08. If clear, stores the lower nibble (masked with 0xf) of
 *   DAT_0003f4a5 into DAT_0003ce11. If set, stores the upper nibble (shifted right by 4) of
 *   DAT_0003f4a5 into DAT_0003ce11. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) sm_extract_nibble_from_byte(void)

{
  if ((BITS8(0x3ce08).b3 == 0)) {
    IO8(0x3ce11) = IO8(0x3f4a5) & 0xf;
  }
  else {
    IO8(0x3ce11) = IO8(0x3f4a5) >> 4;
  }
  return;
}


/* @k10d check_and_set_bit4_flag @ 0x000cdb1a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns 2 and sets bit 4 of DAT_0003ce00 if specific bits in DAT_0003f281,
 *   DAT_0003ce06, and DAT_0003ce01 match, otherwise returns 10.
 * summary:
 *   The function evaluates a compound condition on three global variables: bit 4 of
 *   DAT_0003f281 must be set, bit 4 of DAT_0003ce06 must be clear, and bit 6 of
 *   DAT_0003ce01 must be clear. If the condition is true, it sets bit 4 of DAT_0003ce00 and
 *   returns 2. If the condition is false, it returns 10. No other side effects or callees
 *   are present.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_and_set_bit4_flag(void)

{
  undefined4 uVar1;
  
  uVar1 = 10;
  if ((((BITS8(0x3f281).b4 != 0)) && ((BITS8(0x3ce06).b4 == 0))) && ((BITS8(0x3ce01).b6 == 0))
     ) {
    BITS8(0x3ce00).b4 = 1;
    uVar1 = 2;
  }
  return uVar1;
}


/* @k10d FUN_000cdb3e @ 0x000cdb3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_process_status_and_update_flags(void)

{
  short sVar1;
  ushort uVar2;
  byte bVar3;
  int iVar4;
  uint uVar5;
  undefined4 uVar6;
  
  uVar6 = 8;
  iVar4 = process_status_update(1);
  if (iVar4 == 0) {
    sVar1 = IO16(0x5a);
    IO16(0x3ce2c) = (IO16(0x3cc6a) - sVar1) + IO16(0x3ce2c);
    af_safox_write_3cc6a();
    sm_compute_adjusted_parameter();
    IO16(0x3ce1e) = IO16(0x3cc6a);
    uVar2 = IO16(0x5a);
    if ((-1 < (int)((uint)IO16(0x3ce1c) - (uint)uVar2)) && (bVar3 = IO8(0x5f), (bVar3 & 4) == 0))
    {
      uVar5 = (uint)IO16(0x3cc6a) - ((uint)IO16(0x3ce1c) - (uint)uVar2);
      if (((IO8(0x3ce03) & 0x80) != 0) && ((int)uVar5 < 1)) {
        uVar5 = 1;
      }
      if (0 < (int)uVar5) {
        if ((((IO8(0x3ce03) & 0x80) == 0) || (uVar5 < IO8(0x3ce20))) || ((BITS8(0x3f280).b3 == 0))) {
          if ((((BITS8(0x3f285).b5 == 0)) || ((IO8(0x3cf0f) & 0xf) < 2)) ||
             (IO16(0x3cc6a) < IO16(0x3ce1c))) {
            IO16(0x3ce5e) = IO16(0x3cc6a);
            IO16(0x3cc6a) = (ushort)uVar5;
            sm_update_state_flags_and_offset(__frv_reg_unset(4));
            uVar6 = 6;
          }
          else {
            uVar6 = 6;
          }
        }
        else {
          sm_clear_bit1_of_dat_0003ce01();
          uVar6 = 5;
          IO16(0x3cc6a) = (ushort)uVar5;
        }
      }
    }
  }
  else {
    uVar6 = 6;
  }
  return uVar6;
}


/* @k10d compute_state_offset_value @ 0x000cdc12
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a 16-bit offset value into _DAT_0003ce2c based on state flags and a helper
 *   result.
 * summary:
 *   The function checks bit 6 of DAT_0003c128 and bit 3 of DAT_0003ce01 to determine which
 *   calculation path to take. It calls extract_and_pass_nibble and, if the result is 3,
 *   derives _DAT_0003ce2c from DAT_0003f2c0, DAT_0003c107, and _DAT_0003cef4, optionally
 *   passing it through scale_by_fixed_point. If the computed value is non-zero, it sets bit
 *   4 of DAT_0003ce01. The function always clears _DAT_0003cef4 before returning a status
 *   code (5 or 8).
 * @end */
int __attribute__((noinline, noipa)) sm_compute_state_offset_value(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 5;
  if ((BITS8(0x3c128).b6 == 0)) {
    if ((BITS8(0x3ce01).b3 != 0)) {
      iVar1 = sm_extract_and_pass_nibble();
      if (iVar1 == 3) {
        IO16(0x3ce2c) = (ushort)IO8(0x3f2c0);
        if ((BITS8(0x3f280).b6 == 0)) {
          if (IO16(0x3cef4) == 0) {
            IO16(0x3ce2c) = (IO8(0x3c107) & 0xf) * 4 + IO16(0x3ce2c);
          }
          else {
            IO16(0x3ce2c) = (short)((int)(uint)IO16(0x3cef4) >> 1) + IO16(0x3ce2c);
          }
        }
        if (IO16(0x3f2c8) != 0) {
          IO16(0x3ce2c) = sm_scale_by_fixed_point(IO16(0x3ce2c));
        }
        if (IO16(0x3ce2c) != 0) {
          IO8(0x3ce01) = IO8(0x3ce01) | 0x10;
        }
      }
      else if (iVar1 != 0) {
        iVar2 = 8;
      }
    }
    if (((IO16(0x3cef4) != 0) && (iVar2 == 5)) && ((IO8(0x3ce01) & 0x10) == 0)) {
      IO16(0x3ce2c) = (ushort)((int)(uint)IO16(0x3cef4) >> 1);
      if (IO16(0x3f2c8) != 0) {
        IO16(0x3ce2c) = sm_scale_by_fixed_point((int)(uint)IO16(0x3cef4) >> 1);
      }
      if (IO16(0x3ce2c) != 0) {
        IO8(0x3ce01) = IO8(0x3ce01) | 0x10;
      }
    }
  }
  else {
    BITS8(0x3ce01).b3 = 0;
    iVar2 = 5;
  }
  IO16(0x3cef4) = 0;
  return iVar2;
}


/* @k10d extract_and_pass_nibble @ 0x000cdcd4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Extracts the upper nibble of a byte and passes it to a helper function.
 * summary:
 *   The function reads the global variable DAT_0003ce02, masks it with 0x3f, and shifts it
 *   right by 4 bits to isolate bits 4-5. This 2-bit value is then passed as an argument to
 *   the callee xor_with_low_nibble_shifted. The role of DAT_0003ce02 and
 *   xor_with_low_nibble_shifted is unknown.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_extract_and_pass_nibble(void)

{
  undefined4 uVar1;
  
  uVar1 = sm_xor_with_low_nibble_shifted((IO8(0x3ce02) & 0x3f) >> 4);
  return uVar1;
}


/* @k10d xor_with_low_nibble_shifted @ 0x000cdce6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns param_1 XORed with the low nibble of DAT_0003ce02 shifted right by 2 bits.
 * summary:
 *   A one-line arithmetic helper that combines its input with a 2-bit value derived from
 *   the low nibble of the global DAT_0003ce02. No memory writes, no branches, no callees.
 *   The role of DAT_0003ce02 is not revealed by this function alone.
 * @end */
uint __attribute__((noinline, noipa)) sm_xor_with_low_nibble_shifted(uint param_1)

{
  return param_1 ^ (IO8(0x3ce02) & 0xf) >> 2;
}


/* @k10d update_status_flags_and_counters_000cdcf4 @ 0x000cdcf4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state flags and counters based on current status bits and calls helper
 *   functions.
 * summary:
 *   The function manipulates several global status bytes (DAT_0003ce07, DAT_0003ce02,
 *   DAT_0003ce04, DAT_0003ce08) using bitwise operations. It calls
 *   reset_state_and_dispatch, update_indexed_counter_state, and accumulate_signed_offsets
 *   unconditionally, and conditionally calls adjust_counter_by_flag based on specific flag
 *   combinations. It also updates counter-like ae_values in DAT_0003cc30 and DAT_0003ce60
 *   under certain conditions.
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flags_and_counters(void)

{
  ushort uVar1;
  undefined2 uVar2;
  short sVar3;
  bool bVar4;
  signed char cVar5;
  
  sVar3 = IO16(0x3ce60);
  uVar2 = IO16(0x3ce18);
  uVar1 = IO16(0x3cc30);
  BITS8(0x3ce07).b0 = 1;
  reset_state_and_dispatch();
  IO8(0x3ce14) = (signed char)IO16(0x3ce18) - (signed char)uVar2;
  IO8(0x3ce07) = IO8(0x3ce07) & 0xfe;
  sm_update_indexed_counter_state();
  sm_accumulate_signed_offsets();
  cVar5 = '\x01';
  if ((BITS8(0x3cb80).b0 == 0)) {
    IO8(0x3ce07) = IO8(0x3ce07) & 0xf7;
    if ((((BITS8(0x3ce01).b5 != 0)) || ((BITS8(0x3ce62).b3 != 0))) || ((BITS8(0x3ce02).b3 != 0))) {
      cVar5 = '\x02';
    }
  }
  else {
    BITS8(0x3ce04).b3 = 0;
    if ((IO16(0x3ce60) < 0) && ((BITS8(0x3c127).b3 != 0))) {
      bVar4 = false;
      if ((IO8(0x3cc6e) != '\x11') && (IO8(0x3cc6e) != '\n')) {
        bVar4 = true;
      }
      if (((!bVar4) && ((IO8(0x3c102) & 7) == 3)) &&
         ((((BITS8(0x3ce00).b6 != 0) && ((BITS8(0x3ce02).b1 != 0))) ||
          (((BITS8(0x3ce00).b6 == 0) && ((BITS8(0x3f286).b6 != 0))))))) {
        sm_adjust_counter_by_flag();
      }
    }
    if (((IO8(0x3ce07) & 8) != 0) && (uVar1 < IO16(0x3cc30))) {
      IO16(0x3cc30) = uVar1;
      IO16(0x3ce60) = sVar3;
    }
    if (IO16(0x3ce60) < 0) {
      cVar5 = '\x02';
    }
  }
  IO8(0x3ce02) = IO8(0x3ce02) & 0xf3 | cVar5 << 2;
  BITS8(0x3ce08).b6 = 0;
  sm_update_state_flag_bits();
  return;
}


/* @k10d update_state_flag_bits @ 0x000cde04
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates specific bit flags in DAT_0003ce08 and DAT_0003ce07 based on conditions from
 *   other DAT globals.
 * summary:
 *   The function checks a series of bit conditions across multiple DAT globals (0x0003f283,
 *   0x0003ce08, 0x0003cb80, 0x0003cbbc, 0x0003ce07, 0x0003ce01, 0x0003ce62). Depending on
 *   these conditions, it sets or clears bit 7 of DAT_0003ce08, sets bit 2 of DAT_0003ce07,
 *   or sets DAT_0003ce10 to 1. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) sm_update_state_flag_bits(void)

{
  bool bVar1;
  
  if ((BITS8(0x3f283).b7 != 0)) {
    if ((BITS8(0x3ce08).b7 == 0)) {
      if (((((BITS8(0x3cb80).b0 == 0)) && ((IO8(0x3cbbc) & 0x30) == 0x30)) &&
          ((BITS8(0x3cbbc).b7 == 0))) && (((BITS8(0x3ce07).b2 == 0) && ((BITS8(0x3ce01).b0 == 0)))))
      {
        bVar1 = false;
        if (((BITS8(0x3ce01).b5 != 0)) || ((BITS8(0x3ce62).b3 != 0))) {
          bVar1 = true;
        }
        if (!bVar1) {
          BITS8(0x3ce08).b7 = 1;
          IO8(0x3ce10) = 1;
        }
      }
    }
    else {
      if (((BITS8(0x3cb80).b0 != 0)) && ((BITS8(0x3cb80).b3 == 0))) {
        BITS8(0x3ce07).b2 = 1;
      }
      BITS8(0x3ce08).b7 = 0;
    }
  }
  return;
}


/* @k10d compute_and_store_offset_delta @ 0x000cde6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a clamped 16-bit difference between two globals and passes it to a helper.
 * summary:
 *   Reads _DAT_000000d8 and _DAT_000000e8, extracts the high byte of the former, subtracts
 *   the latter, and adds 32000 if the result is negative. It then sets DAT_000000ec to
 *   0x61, masks _DAT_000000e8 to 24 bits, sets bit 1 of DAT_000000ed, and calls
 *   accumulate_and_flush_counters with the computed value.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_compute_and_store_offset_delta(void)

{
  ushort uVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  
  uVar1 = IO16(0xd8);
  uVar3 = uVar1 + 0x180 & 0xff00;
  uVar1 = IO16(0xe8);
  iVar5 = uVar3 - uVar1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 32000;
  }
  IO16(0xec) = 0x61;
  if (32000 < uVar3) {
    uVar3 = uVar3 - 32000;
  }
  IO16(0xe8) = (short)uVar3;
  bVar2 = IO8(0xed);
  IO8(0xed) = bVar2 | 2;
  uVar4 = sm_accumulate_and_flush_counters(iVar5);
  return uVar4;
}


/* @k10d FUN_000cdeb8 @ 0x000cdeb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_adjust_and_call_subroutine_wrapper(void)

{
  sm_adjust_and_call_subroutine();
  return;
}


/* @k10d accumulate_and_flush_counters @ 0x000cdec0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Accumulates a 16-bit input into several byte/short counters, conditionally flushes one
 *   via a callee, and returns the high byte.
 * summary:
 *   Adds the low byte of param_1 to _DAT_0003ce7a; if two flag bits are clear, calls
 *   update_state_flags_and_status_byte with the accumulated value shifted left by 2 and
 *   resets it. Adds the high byte (param_1 >> 8) to _DAT_0003ce7c (gated by DAT_0003f55e
 *   bit 5) and unconditionally to _DAT_0003ce18. Depending on bits in DAT_0003ce01, either
 *   decrements DAT_0003ce21 (clamped to 0, possibly calling FUN_000cc6d6) or increments
 *   _DAT_0003ce22. Also decrements DAT_0003ce17 if DAT_0003ce08 bit 1 is set. Returns the
 *   high byte of param_1.
 * @end */
uint __attribute__((noinline, noipa)) sm_accumulate_and_flush_counters(uint param_1)

{
  short sVar1;
  int iVar2;
  
  IO16(0x3ce7a) = IO16(0x3ce7a) + (short)param_1;
  if (((BITS8(0x3ce7e).b0 == 0)) && ((BITS8(0x3ce09).b6 == 0))) {
    afs_update_state_flags_and_status_byte((uint)IO16(0x3ce7a) << 2);
    IO16(0x3ce7a) = 0;
  }
  sVar1 = (short)(param_1 >> 8);
  if ((BITS8(0x3f55e).b5 == 0)) {
    IO16(0x3ce7c) = 0;
  }
  else {
    IO16(0x3ce7c) = IO16(0x3ce7c) + sVar1;
  }
  param_1 = param_1 >> 8;
  IO16(0x3ce18) = IO16(0x3ce18) + sVar1;
  if ((IO8(0x3ce01) & 1) == 0) {
    if ((IO8(0x3ce01) & 2) != 0) {
      iVar2 = IO8(0x3ce21) - param_1;
      if ((((iVar2 < 1) && (iVar2 = 0, (BITS8(0x3ce06).b0 == 0))) && ((BITS8(0x3ce05).b0 == 0))) &&
         ((BITS8(0x3ce07).b3 == 0))) {
        sm_update_state_counters();
      }
      IO8(0x3ce21) = (byte)iVar2;
    }
  }
  else {
    IO16(0x3ce22) = IO16(0x3ce22) + sVar1;
  }
  if ((BITS8(0x3ce08).b1 != 0)) {
    iVar2 = IO8(0x3ce17) - param_1;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    IO8(0x3ce17) = (byte)iVar2;
  }
  return param_1;
}


/* @k10d adjust_and_call_subroutine @ 0x000cdf92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a signed difference between two globals, adjusts it if negative, and passes
 *   it to a callee.
 * summary:
 *   The function reads two 32-bit globals, _DAT_000000d8 and _DAT_000000e8. It computes a
 *   value based on the upper 16 bits of the first and the second, checking if it is a non-
 *   zero negative value. If so, it adds 32000 to the value, clears the upper byte of the
 *   second global, and calls accumulate_and_flush_counters with the adjusted value. The
 *   specific meaning of the globals and the callee is unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_adjust_and_call_subroutine(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = IO16(0xd8);
  uVar3 = uVar1 & 0xff00;
  uVar1 = IO16(0xe8);
  uVar2 = uVar3 - uVar1;
  if ((uVar2 < 0xffffff00) && (uVar2 != 0)) {
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 32000;
    }
    if (32000 < uVar3) {
      uVar3 = uVar3 - 32000;
    }
    IO16(0xe8) = (short)uVar3;
    sm_accumulate_and_flush_counters(uVar2);
  }
  return;
}


/* @k10d set_two_globals_to_constants @ 0x000cdfd6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the constant 3 to DAT_000000ec and 0 to DAT_0000048c.
 * summary:
 *   The function performs two simple global memory writes and returns. It sets DAT_000000ec
 *   to 3 and DAT_0000048c to 0. No other operations, branches, or function calls are
 *   present in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) sm_set_two_globals_to_constants(void)

{
  __set_il(0x11);
  IO16(0xec) = 3;
  IO8(0x48c) = 0;
  return;
}


/* @k10d FUN_000cdfe8 @ 0x000cdfe8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_evaluate_flags_and_dispatch_status(void)

{
  int iVar1;
  
  iVar1 = sm_evaluate_state_flag_condition();
  if (-1 < iVar1) {
    if ((BITS8(0x3ce00).b6 == 0)) {
      iVar1 = sm_read_bits_4_to_6_of_dat_0003c037();
      if (iVar1 == 0) {
        BITS8(0x3ce06).b7 = 0;
      }
    }
    else {
      iVar1 = sm_compute_and_dispatch_flag();
      if (iVar1 == 0) {
        iVar1 = sm_read_bits_4_to_6_of_dat_0003c037();
        if (iVar1 != 0) {
          sm_dispatch_transition_and_clear_fields();
          sm_set_flag_bits_in_dat_0003ce00();
          if ((BITS8(0x3ce02).b7 == 0)) {
            BITS8(0x3ce08).b4 = 0;
          }
          else {
            BITS8(0x3ce08).b4 = 1;
          }
          IO8(0x3cbef) = IO8(0x3cbef) & 0xf0 | IO8(0x3ce2f) & 0xf;
        }
        sm_update_ce06_status_flags(0);
      }
    }
  }
  return;
}


/* @k10d FUN_000ce05a @ 0x000ce05a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_reset_flags_and_process_transition(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3f2d9).b6 != 0)) && ((IO8(0x3ce00) & 0xe0) != 0)) &&
     (bVar1 = IO8(0xed), (bVar1 & 0x20) == 0)) {
    sm_process_state_transition_flags();
    sm_update_status_flags_and_dispatch();
    if ((BITS8(0x3ce07).b7 != 0)) {
      sm_reset_state_flags_and_call_initializers();
    }
  }
  return;
}


/* @k10d update_ce06_status_flags @ 0x000ce08e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates the byte at DAT_0003ce06 and related flag bytes based on the return value of
 *   read_bits_4_to_6_of_dat_0003c037 and param_1.
 * summary:
 *   The function branches on the result of read_bits_4_to_6_of_dat_0003c037. If zero, it
 *   sets bit 6 of DAT_0003ce05 and potentially clears bits in DAT_0003ce08 and DAT_0003ce06
 *   before calling extract_nibble_from_byte. If non-zero, it clears bits in DAT_0003c180
 *   and DAT_0003ce01, and may set bit 3 of DAT_0003ce08 and call extract_nibble_from_byte.
 *   It also conditionally sets bit 7 of DAT_0003ce06 based on param_1 or the result of
 *   check_two_flag_bits_000ce7a6. The final value is written to DAT_0003ce06.
 * @end */
void __attribute__((noinline, noipa)) sm_update_ce06_status_flags(int param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  
  iVar3 = sm_read_bits_4_to_6_of_dat_0003c037();
  if (iVar3 == 0) {
    BITS8(0x3ce05).b6 = 1;
    bVar2 = IO8(0x3ce06);
    if ((IO8(0x3ce08) & 8) != 0) {
      IO8(0x3ce08) = IO8(0x3ce08) & 0xf7;
      IO8(0x3ce06) = IO8(0x3ce06) & 0x7f;
      sm_extract_nibble_from_byte();
      bVar2 = IO8(0x3ce06);
    }
  }
  else {
    BITS8(0x3c180).b3 = 0;
    BITS8(0x3ce01).b7 = 0;
    if (((IO8(0x3ce00) & 0x40) != 0) && ((IO8(0x3ce08) & 8) == 0)) {
      IO8(0x3ce08) = IO8(0x3ce08) | 8;
      sm_extract_nibble_from_byte();
    }
    bVar2 = IO8(0x3ce06);
    if ((((BITS8(0x3f282).b3 == 0)) && (bVar1 = IO8(0x5), (bVar1 & 4) == 0)) &&
       ((param_1 != 0 || (iVar3 = sm_check_two_flag_bits(), bVar2 = IO8(0x3ce06), iVar3 == 1)))) {
      IO8(0x3ce08) = IO8(0x3ce08) & 0xef;
      bVar2 = IO8(0x3ce06) | 0x80;
      if ((IO8(0x3ce00) & 8) == 0) {
        bVar2 = IO8(0x3ce06) & 0xbf | 0x80;
      }
    }
  }
  IO8(0x3ce06) = bVar2;
  return;
}


/* @k10d set_flag_bits_in_dat_0003ce00 @ 0x000ce106
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 4 of DAT_0003ce00 and bit 1 of DAT_0003ce07, conditionally clearing bit 3 of
 *   DAT_0003ce00 first.
 * summary:
 *   The function checks if bit 4 of DAT_0003ce06 is clear. If so, it clears bit 3 of
 *   DAT_0003ce00. It then unconditionally sets bit 4 of DAT_0003ce00 and bit 1 of
 *   DAT_0003ce07. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_set_flag_bits_in_dat_0003ce00(void)

{
  if ((BITS8(0x3ce06).b4 == 0)) {
    BITS8(0x3ce00).b3 = 0;
  }
  BITS8(0x3ce00).b4 = 1;
  BITS8(0x3ce07).b1 = 1;
  return;
}


/* @k10d update_status_flags_000ce11e @ 0x000ce11e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies specific bits in global status variables based on input parameter and current
 *   flag states.
 * summary:
 *   The function branches on param_1. If zero, it clears and sets bits in DAT_000000d1 and
 *   DAT_000000f6 while calling check_and_run_gated_sequence, gated by checks on
 *   DAT_0003ce00, DAT_0003c4d6, and DAT_00000001. If non-zero, it manipulates DAT_0003c022
 *   and DAT_0003ce06 based on DAT_0003c3b4. It returns the potentially modified param_1.
 * @end */
int sm_update_status_flags_1(int param_1)

{
  byte bVar1;
  
  if (param_1 == 0) {
    if ((((IO8(0x3ce00) & 0xe0) == 0) && ((BITS8(0x3c4d6).b2 != 0))) &&
       (bVar1 = IO8(0x1), (bVar1 & 0x10) == 0)) {
      __set_il(0x14);
      BITS8(0xd1).b0 = 0;
      BITS8(0xf6).b7 = 0;
      check_and_run_gated_sequence();
      __set_il(0x15);
      BITS8(0xd1).b0 = 1;
      bVar1 = IO8(0xf6);
      IO8(0xf6) = bVar1 | 0x80;
    }
  }
  else if ((IO8(0x3c022) & 0x40) != 0) {
    if (IO8(0x3c3b4) == '\x01') {
      if ((IO8(0x3ce06) & 0x10) == 0) {
        param_1 = 0;
      }
      else {
        IO8(0x3c022) = IO8(0x3c022) & 0xbf;
        param_1 = 1;
      }
    }
    else {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
    }
  }
  return param_1;
}


/* @k10d adjust_gain_parameter @ 0x000ce196
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a gain-like parameter based on a comparison of computed ae_values, clamping the
 *   result between 0x40 and 0xc0.
 * summary:
 *   The function checks if DAT_0003f49e and DAT_0003ce0b are non-zero. It calls
 *   divide_two_integers and clamp_product_to_16bit_000ce692 to compute ae_values, then
 *   compares them. If a condition is met, it calls unsigned_divide, clamps the result to
 *   the range [0x40, 0xc0], and updates _DAT_0003cc6a. Finally, it stores the clamped value
 *   in DAT_0003ce0b and copies _DAT_0003cc6a to _DAT_0003ce1a. The specific hardware or
 *   subsystem context is not determinable from the provided code and callees.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_adjusted_parameter(void)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  
  if (IO8(0x3f49e) != 0) {
    uVar4 = 0x80;
    if (IO8(0x3ce0b) != 0) {
      uVar1 = divide_two_integers((uint)IO16(0x3cc6a) * (uint)IO16(0x3ce0c),IO16(0x3ce0e));
      iVar2 = sm_clamp_product_to_16bit_1(uVar1,(uint)IO8(0x3ce0b) << 1);
      uVar5 = iVar2 - (uint)IO16(0x3ce1c);
      if ((int)uVar5 < 0) {
        uVar5 = -uVar5;
      }
      uVar3 = sm_clamp_product_to_16bit_1(IO8(0x3ce12),IO16(0x3ce0e));
      if (uVar3 < uVar5) {
        if ((0 < (int)((uint)IO16(0x3ce1a) - iVar2)) &&
           (0 < (int)((uint)IO16(0x3ce1a) - (uint)IO16(0x3ce1c)))) {
          iVar2 = unsigned_divide((uint)IO8(0x3f49e) * ((uint)IO16(0x3ce1a) - (uint)IO16(0x3ce1c)), __frv_reg_unset(5));
          uVar4 = (iVar2 - (uint)IO8(0x3f49e)) + 0x80;
          if (0xc0 < uVar4) {
            uVar4 = 0xc0;
          }
          if (uVar4 < 0x40) {
            uVar4 = 0x40;
          }
          IO16(0x3cc6a) = sm_clamp_product_to_16bit_1(IO16(0x3cc6a),uVar4 << 1);
        }
      }
    }
    IO8(0x3ce0b) = (byte)uVar4;
    IO16(0x3ce1a) = IO16(0x3cc6a);
    IO16(0x3ce0c) = IO16(0x3ce0e);
  }
  return;
}


/* @k10d adjust_counter_by_flag @ 0x000ce27a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decrements a global counter by 4 times the low nibble of a flag byte, clamping at zero.
 * summary:
 *   Reads a flag byte from DAT_0003c118 or DAT_0003f404 based on bits in DAT_0003c127.
 *   Subtracts 4 times the low 4 bits of the selected byte from the global counter at
 *   DAT_0003cc30. Clamps the result to zero if it goes negative. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_adjust_counter_by_flag(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c127).b4 != 0)) || ((BITS8(0x3c127).b6 != 0))) ||
     (bVar1 = IO8(0x3f404), (BITS8(0x3c127).b7 != 0))) {
    bVar1 = IO8(0x3c118);
  }
  IO16(0x3cc30) = IO16(0x3cc30) + (bVar1 & 0xf) * -4;
  if (IO16(0x3cc30) < 0) {
    IO16(0x3cc30) = 0;
  }
  return;
}


/* @k10d accumulate_signed_offsets @ 0x000ce2b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sums two conditionally-signed offset ae_values into a signed accumulator and stores the
 *   result and its absolute value.
 * summary:
 *   Reads a base value from DAT_0003cc30 and applies two gated corrections. The first
 *   correction, enabled by bit 5 of DAT_0003ce05, calls clamp_shifted_value_to_16_bits and
 *   negates the result if bit 5 of DAT_0003ce02 is set. The second correction, enabled by
 *   bit 6 of DAT_0003f282, calls clamp_product_to_16bit_000ce692, updates DAT_0003ce54 with
 *   a clamped value, and adds another clamp_shifted_value_to_16_bits result minus
 *   DAT_0003f2d6 (with a zero-to-one guard) to the accumulator. The final signed sum is
 *   written to DAT_0003ce60 and its absolute value to DAT_0003cc30.
 * @end */
void __attribute__((noinline, noipa)) sm_accumulate_signed_offsets(void)

{
  uint uVar1;
  short sVar3;
  int iVar2;
  uint uVar4;
  
  uVar4 = (uint)IO16(0x3cc30);
  if (IO16(0x3cbf0) < 0) {
    uVar4 = -uVar4;
  }
  if ((BITS8(0x3ce05).b5 != 0)) {
    uVar1 = sm_clamp_shifted_value_to_16_bits((uint)IO16(0x3ce2c));
    if ((BITS8(0x3ce02).b5 != 0)) {
      uVar1 = -uVar1;
    }
    uVar4 = uVar4 + uVar1;
  }
  if ((BITS8(0x3f282).b6 != 0)) {
    sVar3 = sm_clamp_product_to_16bit_1(IO16(0x3ce34),IO16(0x3ce56) & 0x7fff);
    if ((short)IO16(0x3ce56) < 0) {
      sVar3 = -sVar3;
    }
    IO16(0x3ce54) = IO16(0x3ce54) - sVar3;
    if ((int)((uint)IO16(0x3ce54) + (uint)IO16(0x3cd5a) * -2) < (int)(uint)IO16(0x3cd5a)) {
      IO16(0x3ce54) = IO16(0x3cd5a);
    }
    uVar1 = sm_clamp_shifted_value_to_16_bits((uint)IO16(0x3f2d4));
    iVar2 = uVar1 - IO16(0x3f2d6);
    if (iVar2 == 0) {
      iVar2 = 1;
    }
    IO16(0x3ce52) = (undefined2)iVar2;
    uVar4 = uVar4 + iVar2;
  }
  IO16(0x3ce60) = (short)uVar4;
  if ((int)uVar4 < 0) {
    uVar4 = -uVar4;
  }
  IO16(0x3cc30) = (short)uVar4;
  return;
}


/* @k10d check_and_set_flag_bit6 @ 0x000ce396
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 6 of DAT_0003ce08, then conditionally sets it and returns 9 if four other
 *   globals satisfy specific bit/value tests.
 * summary:
 *   The function first clears bit 6 (0x40) of DAT_0003ce08. It then evaluates a compound
 *   condition involving bit 6 of DAT_0003f283, the lower nibbles of DAT_0003cf0f and
 *   DAT_0003f285, bit 1 of DAT_0003ce06, and a comparison between DAT_0003ce0e and
 *   DAT_0003ce32. If all conditions are met, it sets bit 6 of DAT_0003ce08 and returns 9;
 *   otherwise it returns 0. No MMIO or known subsystem globals are accessed.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_and_set_flag_bit6(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  BITS8(0x3ce08).b6 = 0;
  if (((((BITS8(0x3f283).b6 != 0)) && ((IO8(0x3cf0f) & 0xf) == (IO8(0x3f285) & 0xf))) &&
      ((BITS8(0x3ce06).b1 != 0))) && (IO16(0x3ce0e) <= IO16(0x3ce32))) {
    BITS8(0x3ce08).b6 = 1;
    uVar1 = 9;
  }
  return uVar1;
}


/* @k10d dispatch_table_entry @ 0x000ce3dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies a 48-byte table from rodata to the stack and invokes a function pointer selected
 *   by an index.
 * summary:
 *   The function performs a backward loop to copy 48 bytes (12 words) from the read-only
 *   data section (starting at 0xfae7c) into a local stack buffer. It then checks if the
 *   global variable DAT_0003c21f is within the range [0x20, 0x2f]. If valid, it treats the
 *   stack buffer as an array of function pointers and calls the entry at the index
 *   specified by DAT_0003c21f. No other callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_table_entry(void)

{
  bool bVar1;
  int iVar2;
  undefined4 auStack_cc [48];
  int iVar3;
  
  iVar3 = 0x40;
  do {
    iVar2 = iVar3 + -4;
    bVar1 = 3 < iVar3;
    *(undefined4 *)((int)auStack_cc + iVar3 + 0x7c) = *(undefined4 *)(iVar3 + 0xfae7c);
    iVar3 = iVar2;
  } while (bVar1 && iVar2 != 0);
  __EI();
  if ((0x1f < IO8(0x3c21f)) && ((int)(IO8(0x3c21f) - 0x20) < 0x10)) {
    (*(code *)auStack_cc[IO8(0x3c21f)])();
  }
  __DI();
  return;
}


/* @k10d toggle_bit7_of_dat_ce09 @ 0x000ce428
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets or clears bit 7 of DAT_0003ce09 based on bit 0 of DAT_0003c21f, calls
 *   run_state_machine_loop, then clears bit 7.
 * summary:
 *   Reads bit 0 of DAT_0003c21f (inverted) to decide whether to clear or set bit 7 of
 *   DAT_0003ce09. Calls run_state_machine_loop unconditionally. After the call,
 *   unconditionally clears bit 7 of DAT_0003ce09. The net effect is that bit 7 is only set
 *   transiently before the call if the condition is met, and is always cleared afterward.
 * @end */
void __attribute__((noinline, noipa)) sm_toggle_bit7_of_dat_ce09(void)

{
  if (((IO8(0x3c21f) ^ 0xff) & 1) == 0) {
    BITS8(0x3ce09).b7 = 0;
  }
  else {
    BITS8(0x3ce09).b7 = 1;
  }
  sm_run_state_machine_loop();
  BITS8(0x3ce09).b7 = 0;
  return;
}

