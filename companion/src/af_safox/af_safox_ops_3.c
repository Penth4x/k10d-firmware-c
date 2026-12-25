/* af_safox_ops_3.c - Companion SAFOX VIII AF Operations Part 3 (0xd1cb8..0xd27e8)
 * Consolidated from 27 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000d1cb8 @ 0x000d1cb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int af_safox_read_5a(uint32_t param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = IO16(0x5a);
  uVar4 = (uint)uVar1;
  if ((BITS8(0x3c128).b6 != 0)) {
    uVar4 = poll_input_and_return_value();
  }
  uVar2 = compute_clamped_delta_value(param_1,IO16(0x3ce18));
  iVar3 = af_safox_clamp_product_to_16bit((uint)IO16(0x3ce18),param_1,uVar2);
  return iVar3 - (IO16(0x3ce1c) - uVar4);
}

/* @k10d FUN_000d1cf8 @ 0x000d1cf8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t af_safox_clamp_product_to_16bit(uint32_t param_1,uint32_t param_2,uint32_t param_3)

{
  int iVar1;
  int iVar2;
  undefined4 uVar3;
  
  iVar1 = unsigned_divide(0x8000, param_2);
  iVar2 = unsigned_divide(0x8000,param_3);
  uVar3 = sm_clamp_product_to_16bit_1(param_1,iVar1 + iVar2);
  return uVar3;
}

/* @k10d clear_flag_and_call_two_routines_000d1d30 @ 0x000d1d30
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   If a global flag bit is set and another bit is clear, clears two flag bits and calls
 *   two helper functions.
 * summary:
 *   Checks bit 0 of DAT_0003ce05 and bit 6 of DAT_0003c128. When the first is set and the
 *   second is clear, it clears bit 4 of DAT_0003ce05, calls clear_status_flag_bits_000cca22
 *   and clear_flag_if_check_zero, and clears bit 0 of DAT_0003ce01. In all cases where the
 *   initial flag is set, it overwrites the return value with 0xd. The roles of the DAT
 *   globals and the two callees are not known from the provided information.
 * @end */
uint32_t af_safox_set_3ce05_b4(uint32_t param_1)

{
  if ((BITS8(0x3ce05).b0 != 0)) {
    if ((BITS8(0x3c128).b6 == 0)) {
      BITS8(0x3ce05).b4 = 0;
      sm_clear_status_flag_bits();
      sm_clear_flag_if_check_zero();
      BITS8(0x3ce01).b0 = 0;
    }
    param_1 = 0xd;
  }
  return param_1;
}

/* @k10d compute_offset_from_flags @ 0x000d1d60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calculates a value by adding 0x100 to a flag-dependent offset and optionally clamping
 *   it against a callee result.
 * summary:
 *   The function reads DAT_0003ce02 and DAT_0003f4ae to determine a base offset. If bit 4
 *   of DAT_0003ce02 is clear, it uses the upper nibble of DAT_0003f4ae as a negative
 *   offset; otherwise, it uses the lower nibble multiplied by 8. It adds 0x100 to this
 *   value. If bit 7 of DAT_0003ce02 is set, it calls clamp_shifted_value_to_16_bits and
 *   clamp_product_to_16bit_000ce692 to get a comparison value, then clamps the result based
 *   on bits 4 and 5 of DAT_0003ce02. The final value is returned in r4.
 * @end */
uint compute_offset_from_flags(void)

{
  uint uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  if ((BITS8(0x3ce02).b4 == 0)) {
    iVar3 = -((IO8(0x3f4ae) & 0xf0) >> 1);
  }
  else {
    iVar3 = (IO8(0x3f4ae) & 0xf) * 8;
  }
  uVar4 = iVar3 + 0x100;
  if ((BITS8(0x3ce02).b7 != 0)) {
    uVar1 = sm_clamp_shifted_value_to_16_bits((uint)IO16(0x3ce3a));
    uVar2 = sm_clamp_product_to_16bit_1(uVar1, __frv_reg_unset(5));
    uVar1 = sm_clamp_product_to_16bit_1(uVar2,uVar4);
    if ((((BITS8(0x3ce02).b4 != 0)) && (uVar4 < uVar1)) ||
       (((IO8(0x3ce02) & 0x20) != 0 && (uVar1 < uVar4)))) {
      uVar4 = uVar1;
    }
  }
  return uVar4;
}

/* @k10d clamp_dat_0003ce30_non_negative @ 0x000d1dd2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets the global at 0x0003ce30 to zero if it is negative.
 * summary:
 *   Checks the sign bit of the 32-bit global _DAT_0003ce30 and writes 0 to it when the
 *   value is negative. No other side effects or callees are present. The role of
 *   _DAT_0003ce30 is not determinable from this code alone.
 * @end */
void clamp_dat_0003ce30_non_negative(void)

{
  if (IO16(0x3ce30) < 0) {
    IO16(0x3ce30) = 0;
  }
  return;
}

/* @k10d compute_signed_product_with_offset @ 0x000d1e3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a signed 16-bit result by multiplying an absolute value with a coefficient
 *   and adjusting by a signed offset.
 * summary:
 *   The function takes the absolute value of a 16-bit input (_DAT_0003cbf0), multiplies it
 *   by a coefficient (_DAT_0003cd44) with 8-bit scaling, and stores the result in
 *   _DAT_0003cc66. It then computes a secondary adjustment value based on a signed offset
 *   derived from _DAT_0003c105/_DAT_0003c106 and _DAT_0003cd46, clamps it to 0xffff, and
 *   adds or subtracts it from the primary product based on sign bits to produce a final
 *   16-bit value in _DAT_0003cc30. No external functions are called.
 * @end */
void compute_signed_product_with_offset(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  IO16(0x3cc26) = IO16(0x3cbf0);
  if ((short)IO16(0x3cbf0) < 0) {
    IO16(0x3cc26) = -IO16(0x3cbf0);
  }
  uVar3 = (uint)IO16(0x3cc26) * (uint)IO16(0x3cd44) >> 8;
  IO16(0x3cc66) = (short)((uint)IO16(0x3cc26) * (uint)IO16(0x3cd44) >> 8);
  IO16(0x3cc68) = 0;
  uVar1 = 0;
  if (((BITS8(0x3ce00).b0 != 0)) && (uVar1 = (uint)(IO8(0x3c105) >> 5), (BITS8(0x3c106).b7 != 0)))
  {
    uVar1 = -uVar1;
  }
  BITS8(0x3cbd3).b7 = 0;
  iVar2 = IO8(0x3cd46) + uVar1 + -7;
  if ((int)(IO8(0x3cd46) + uVar1) < 7) {
    iVar2 = -iVar2;
    BITS8(0x3cbd3).b7 = 1;
  }
  if (iVar2 != 0) {
    uVar1 = uVar3 * uVar3 * iVar2 >> 0xf;
    if (0xffff < uVar1) {
      uVar1 = 0xffff;
    }
    IO16(0x3cc68) = (undefined2)uVar1;
    if ((uint)(int)(short)IO16(0x3cbf0) >> 0x1f == (uint)(-1 < (signed char)IO8(0x3cbd3))) {
      uVar3 = uVar3 - uVar1;
    }
    else {
      uVar3 = uVar3 + uVar1;
    }
  }
  IO16(0x3cc30) = (short)uVar3;
  return;
}

/* @k10d clamp_product_to_16bit_000d1ef8 @ 0x000d1ef8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Multiplies two 16-bit ae_values, shifts right by 8, clamps to 0xffff, and stores the
 *   result.
 * summary:
 *   Reads two 16-bit ae_values from DAT_0003cc30 and DAT_0003ce0e, computes their product
 *   shifted right by 8 bits. If the result exceeds 0xffff, it is clamped to 0xffff. The
 *   final 16-bit value is written to DAT_0003cc6a. No callees are invoked.
 * @end */
void af_safox_write_3cc6a(void)

{
  uint uVar1;
  
  uVar1 = (uint)IO16(0x3cc30) * (uint)IO16(0x3ce0e) >> 8;
  if (0xffff < uVar1) {
    uVar1 = 0xffff;
  }
  IO16(0x3cc6a) = (short)uVar1;
  return;
}

/* @k10d shift_and_store_value @ 0x000d1f1e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads a byte, shifts a result from clamp_and_scale_value_000d21a6 by its low nibble,
 *   stores it, and calls clamp_product_to_16bit_000d1ef8.
 * summary:
 *   The function reads DAT_0003cd56. It calls clamp_and_scale_value_000d21a6 with 0xa or
 *   0xc depending on whether DAT_0003cd56 is zero. The result is left-shifted by the low 4
 *   bits of DAT_0003cd56 and stored in _DAT_0003cc30. It then copies _DAT_0003c134 to
 *   _DAT_0003ce0e and calls clamp_product_to_16bit_000d1ef8. The original value of
 *   DAT_0003cd56 is restored before returning.
 * @end */
void shift_and_store_value(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = IO8(0x3cd56);
  if (IO8(0x3cd56) == 0) {
    uVar2 = 10;
  }
  else {
    uVar2 = 0xc;
  }
  IO16(0x3cc30) = af_safox_write_3cd56(uVar2);
  IO16(0x3cc30) = IO16(0x3cc30) << (IO8(0x3cd56) & 0xf);
  IO16(0x3ce0e) = IO16(0x3c134);
  af_safox_write_3cc6a();
  IO8(0x3cd56) = bVar1;
  return;
}

/* @k10d clamp_signed_value @ 0x000d1f5a
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Clamps a signed integer to a bounded range using a helper and a sign flag in a global.
 * summary:
 *   The function clears bit 3 of global DAT_0003cbd3, then if param_1 is negative it sets
 *   bit 5 of that global and negates the input. It calls divide_two_integers with the
 *   magnitude shifted left by 8 and a pointer to DAT_0003cd44, clamps the result to 0x7fff,
 *   and re-applies the sign if bit 5 was set. The role of divide_two_integers and the DAT
 *   globals is not known from the given information.
 * @end */
int clamp_signed_value(int param_1)

{
  int iVar1;
  
  BITS8(0x3cbd3).b5 = 0;
  if (param_1 < 0) {
    BITS8(0x3cbd3).b5 = 1;
    param_1 = -param_1;
  }
  iVar1 = divide_two_integers(param_1 << 8,IO16(0x3cd44));
  if (0x7fff < iVar1) {
    iVar1 = 0x7fff;
  }
  if ((IO8(0x3cbd3) & 0x20) != 0) {
    iVar1 = -iVar1;
  }
  return iVar1;
}

/* @k10d compute_clamped_scaled_value @ 0x000d1fa2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a value from a global source, optionally scales it via a lookup table, clamps
 *   it to 0xff, and stores the result in two globals.
 * summary:
 *   The function branches on bit 6 of DAT_0003c128. If clear, it derives a base value from
 *   DAT_0003c103 and passes it to clamp_product_to_16bit_000ce692 if DAT_0003f2c8 is non-
 *   zero. If set, it calls check_flag_and_call_helper_1 and
 *   check_flag_and_copy_word. It then conditionally scales the value using a lookup table
 *   at DAT_000fb094 and a factor from DAT_0003f477, clamping the result to 0xff before
 *   storing it in _DAT_0003c134 and DAT_0003cd5f.
 * @end */
void compute_clamped_scaled_value(void)

{
  byte bVar1;
  uint uVar2;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    IO16(0x3c134) = (ushort)(IO8(0x3c103) >> 2) << ((IO8(0x3c103) & 3) << 1);
    if (IO16(0x3f2c8) != 0) {
      IO16(0x3c134) = sm_clamp_product_to_16bit_1(IO16(0x3c134),IO16(0x3f2c8));
    }
  }
  else {
    check_flag_and_call_helper_1();
    check_flag_and_copy_word();
  }
  IO8(0x3cd5f) = 0xff;
  if ((BITS8(0x3c128).b6 == 0)) {
    bVar1 = IO8(0x3c110) & 4;
  }
  else {
    bVar1 = 4;
  }
  if (((IO8(0x3f477) != 0) && ((BITS8(0x3c126).b3 != 0))) && (bVar1 != 0)) {
    uVar2 = (uint)(byte)((uint8_t *)&DAT_000fb094)[(IO8(0x3c111) & 0x1f) + 2 >> 2] * (uint)IO8(0x3f477) >> 5;
    if (0xff < uVar2) {
      uVar2 = 0xff;
    }
    IO16(0x3c134) = sm_clamp_product_to_16bit_1(IO16(0x3c134),uVar2);
    IO8(0x3cd5f) = (undefined1)uVar2;
  }
  return;
}

/* @k10d update_scroll_position_state @ 0x000d2058
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calculates and updates scroll offset and limit ae_values based on current index and size
 *   parameters.
 * summary:
 *   The function reads ae_values from ae_update_mode_indexed_state and
 *   ae_compute_signed_fixed_point_value, performs arithmetic to determine a new offset (stored
 *   in DAT_0003cd57) and a limit (stored in DAT_0003cd5c). It uses a lookup table at
 *   DAT_000fb304 indexed by DAT_0003c102 to adjust the calculation. If the state changes
 *   significantly, it calls clamp_and_scale_value_000d21a6 to update related pointers and
 *   potentially calls unsigned_divide. The logic resembles a scroll or pagination update
 *   mechanism.
 * @end */
void update_scroll_position_state(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  
  iVar2 = ae_update_mode_indexed_state();
  iVar2 = iVar2 >> 1;
  iVar6 = (IO8(0x3c102) >> 2 & 0xfe) - 0x14;
  uVar1 = (uint)IO16(0x3cd5a);
  uVar3 = ae_compute_signed_fixed_point_value();
  IO16(0x3cd5a) = (ushort)(uVar3 >> 3);
  uVar5 = (uint)(byte)((uint8_t *)&DAT_000fb304)[IO8(0x3c102) & 7] * 4;
  IO8(0x3cd59) = (signed char)iVar2 + (signed char)uVar5;
  uVar4 = IO8(0x3cd59) - iVar6;
  if ((byte)((uint8_t *)&DAT_000fb304)[IO8(0x3c102) & 7] == 7) {
    uVar5 = uVar4 + 0x1c >> 1;
    if ((int)IO8(0x3cd5c) < (int)uVar5) {
      uVar5 = 0x1c;
      iVar2 = (uVar4 - 0x1c) + iVar6;
    }
    else {
      iVar2 = (uVar4 - uVar5) + iVar6;
      uVar4 = uVar5;
    }
  }
  IO8(0x3cd5d) = (signed char)uVar5 - IO8(0x3cd5c);
  if (((uVar1 != (uVar3 >> 3 & 0xffff)) || (iVar6 != IO8(0x3cd58))) ||
     (((BITS8(0x3ce01).b0 == 0) &&
      ((('\x02' < IO8(0x3cd5d) || ((signed char)(signed char)IO8(0x3cd5d) < -2)) || (uVar5 == uVar4)))))) {
    IO16(0x3cd50) = af_safox_write_3cd56(iVar2);
    if (IO8(0x3cd5c) == '\x7f') {
      IO16(0x3ce5c) =
           unsigned_divide((uint)IO16(0x3cd50) * (uint)IO16(0x3ce0e),0x100 >> (IO8(0x3cd56) & 0x1f));
    }
    IO8(0x3cd5c) = (signed char)uVar5;
    IO16(0x3cd54) = af_safox_write_3cd56((int)IO8(0x3cd59));
    IO16(0x3ce5a) = 0xf000;
    IO16(0x3ce58) = 0xf000;
  }
  IO8(0x3cd57) = (signed char)iVar2;
  IO8(0x3cd58) = (signed char)iVar6;
  return;
}

/* @k10d clamp_and_scale_value_000d21a6 @ 0x000d21a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clamps an input to a 0-63 range, applies a lookup-table-based scaling, and returns a
 *   result capped at 0x7fff.
 * summary:
 *   The function takes param_1, adds 0x10, and clamps the result between 0 and 0x40 (64).
 *   It uses this clamped value to index into a lookup table at DAT_000fb09c and performs a
 *   shift operation. The result is combined with a global value at _DAT_0003cd5a, clamped
 *   to be at least that global value, and then passed to unsigned_divide along with a
 *   shifted version of the global value. The final result is clamped to a maximum of
 *   0x7fff. The function also sets DAT_0003cd56 to 0 or 4 based on whether _DAT_0003cd5a is
 *   less than 0x80.
 * @end */
uint af_safox_write_3cd56(int param_1)

{
  uint uVar1;
  
  uVar1 = param_1 + 0x10;
  if ((int)uVar1 < 0) {
    uVar1 = 0;
  }
  if (0x3e < (int)uVar1) {
    uVar1 = 0x40;
  }
  uVar1 = ((&DAT_000fb09c)[uVar1 >> 1 & 3] << ((byte)(uVar1 >> 3) & 0xf)) + (uint)IO16(0x3cd5a) * -2
  ;
  if ((int)uVar1 < (int)(uint)IO16(0x3cd5a)) {
    uVar1 = (uint)IO16(0x3cd5a);
  }
  if (IO16(0x3cd5a) < 0x80) {
    IO8(0x3cd56) = '\0';
  }
  else {
    IO8(0x3cd56) = '\x04';
  }
  uVar1 = unsigned_divide((uint)IO16(0x3cd5a) * (uint)IO16(0x3cd5a) << (8U - IO8(0x3cd56) & 0xf),uVar1)
  ;
  if (0x7fff < uVar1) {
    uVar1 = 0x7fff;
  }
  return uVar1;
}

/* @k10d update_timer_state_flags_000d2222 @ 0x000d2222
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates internal state variables based on flag bits and a counter value.
 * summary:
 *   Checks bit 4 of DAT_0003ce02 and the value of DAT_0003cd5c. If bit 4 is clear or the
 *   counter is below 26, it may reset a timer-like structure (DAT_0003cd50, DAT_0003cd5c,
 *   DAT_0003ce5a, DAT_0003ce5c, DAT_0003ce58) if bit 5 is set and the counter is below 4.
 *   Otherwise, it calls clamp_and_scale_value_000d21a6 with DAT_0003cd58 and updates
 *   DAT_0003ce5a if the result is less than DAT_0003cd50.
 * @end */
void af_safox_write_3cd50(void)

{
  uint uVar1;
  
  if (((BITS8(0x3ce02).b4 == 0)) || (IO8(0x3cd5c) < '\x1a')) {
    if (((IO8(0x3ce02) & 0x20) != 0) && (IO8(0x3cd5c) < '\x04')) {
      IO16(0x3cd50) = IO16(0x3cd54);
      IO8(0x3cd5c) = '\0';
      if (0 < IO16(0x3ce5a)) {
        IO16(0x3ce5a) = IO16(0x3ce5a) - IO16(0x3ce5c);
      }
      IO16(0x3ce5c) = 0;
      IO16(0x3ce58) = 0;
    }
  }
  else {
    uVar1 = af_safox_write_3cd56((int)IO8(0x3cd58));
    if (uVar1 >> 1 < (uint)IO16(0x3cd50)) {
      IO16(0x3ce5a) = IO16(0x3ce5c);
    }
  }
  return;
}

/* @k10d adjust_clamped_value @ 0x000d229a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Adjusts a clamped 16-bit value by a delta and returns a shifted result.
 * summary:
 *   Reads a delta from compute_position_delta and adds or subtracts it from DAT_0003cd50
 *   based on flags in DAT_0003ce01/02. The accumulator is clamped between DAT_0003cd54 and
 *   0x7fff. If the delta is non-zero, it calls compute_scaled_bit_position with the new
 *   value. Returns a value derived from DAT_0003cc30 shifted by DAT_0003cd56, adjusted by
 *   the accumulator.
 * @end */
int adjust_clamped_value(uint32_t param_x0)

{
  int iVar1;
  int iVar2;
  
  iVar1 = sm_compute_position_delta(param_x0);
  if ((BITS8(0x3cb80).b0 == 0)) {
    iVar2 = 0;
  }
  else {
    iVar2 = (int)(uint)IO16(0x3cc30) >> (IO8(0x3cd56) & 0x1f);
  }
  if ((((IO8(0x3ce01) & 1) == 0) && ((BITS8(0x3ce02).b2 != 0))) ||
     (((IO8(0x3ce01) & 1) != 0 && ((BITS8(0x3ce02).b4 != 0))))) {
    IO16(0x3cd50) = IO16(0x3cd50) + (short)iVar1;
    if (0x7fff < IO16(0x3cd50)) {
      IO16(0x3cd50) = 0x7fff;
    }
    iVar2 = iVar2 + (uint)IO16(0x3cd50);
  }
  else {
    IO16(0x3cd50) = IO16(0x3cd50) - (short)iVar1;
    if ((short)IO16(0x3cd50) < (short)IO16(0x3cd54)) {
      IO16(0x3cd50) = IO16(0x3cd54);
    }
    iVar2 = (uint)IO16(0x3cd50) - iVar2;
  }
  if (iVar1 != 0) {
    IO8(0x3cd5c) = compute_scaled_bit_position(IO16(0x3cd50));
  }
  return iVar2;
}

/* @k10d compute_clamped_parameter_value @ 0x000d2338
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Calculates a value based on status flags and stores it in DAT_0003cd60 and
 *   DAT_0003ce0e.
 * summary:
 *   The function retrieves a base value via adjust_clamped_value and adjusts DAT_0003cd50
 *   if the result is negative. It branches on status bits in DAT_0003f258, DAT_0003c101,
 *   DAT_0003c128, and DAT_0003c114. In one branch, it sets DAT_0003ce0e to the minimum of
 *   DAT_0003cd60 and DAT_0003c134. In the other, it computes a value using
 *   compute_scaled_bit_position, clamp_and_store_offset, and a lookup table, clamps it
 *   between 0x80 and 0x200, stores it in DAT_0003cd60, and sets DAT_0003ce0e via
 *   clamp_product_to_16bit_000ce692.
 * @end */
void compute_clamped_parameter_value(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar2 = adjust_clamped_value(IO16(0x3ce1c));
  if (iVar2 < 0) {
    IO16(0x3cd50) = IO16(0x3cd50) - (short)iVar2;
    iVar2 = 0;
    IO8(0x3cd5c) = compute_scaled_bit_position(IO16(0x3cd50));
  }
  IO16(0x3cd52) = (undefined2)iVar2;
  if (((((BITS8(0x3f258).b6 == 0)) || ((BITS8(0x3c101).b2 == 0))) || ((BITS8(0x3c128).b6 != 0)))
     || (((BITS8(0x3c114).b2 == 0) && (IO8(0x3c11f) == 0)))) {
    if (IO16(0x3cd60) < IO16(0x3c134)) {
      IO16(0x3ce0e) = IO16(0x3cd60);
    }
    else {
      IO16(0x3ce0e) = IO16(0x3c134);
    }
  }
  else {
    iVar3 = compute_scaled_bit_position(iVar2);
    iVar1 = (int)IO8(0x3cd5c);
    iVar2 = clamp_and_store_offset(__frv_reg_unset(4));
    iVar2 = iVar2 + ((uint)(iVar1 + iVar3) >> 1);
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    if ((int)IO8(0x3cd59) - (int)IO8(0x3cd58) < iVar2) {
      iVar2 = (int)IO8(0x3cd59) - (int)IO8(0x3cd58);
    }
    iVar2 = ((IO8(0x3c11f) & 0x7f) >> 3) *
            (iVar2 + (uint)(byte)((uint8_t *)&DAT_000fb304)[IO8(0x3c11f) & 7] * -4);
    if ((BITS8(0x3c11f).b7 != 0)) {
      iVar2 = -iVar2;
    }
    uVar4 = iVar2 + 0x100;
    if (0x200 < uVar4) {
      uVar4 = 0x200;
    }
    if (uVar4 < 0x80) {
      uVar4 = 0x80;
    }
    IO16(0x3cd60) = (ushort)uVar4;
    IO16(0x3ce0e) = sm_clamp_product_to_16bit_1(IO16(0x3c134), __frv_reg_unset(5));
  }
  return;
}

/* @k10d compute_scaled_bit_position @ 0x000d2456
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a clamped bit offset by scaling an input value and determining its most
 *   significant bit position.
 * summary:
 *   The function clamps the input parameter against a global value, then calls
 *   unsigned_divide with a scaled multiplier and the clamped value. It calculates the bit
 *   length of the result by finding the most significant set bit, adjusts this by a
 *   fractional component, and clamps the final value between two global bounds. The
 *   function returns the difference between an upper bound global and the computed clamped
 *   value.
 * @end */
int compute_scaled_bit_position(int param_1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = param_1 - (uint)IO16(0x3cd54);
  if ((int)uVar2 < (int)(uint)IO16(0x3cd54)) {
    uVar2 = (uint)IO16(0x3cd54);
  }
  iVar1 = unsigned_divide((uint)IO16(0x3cd5a) * (uint)IO16(0x3cd5a) << (8U - IO8(0x3cd56) & 0xf),uVar2)
  ;
  iVar3 = -4;
  for (uVar2 = iVar1 + (uint)IO16(0x3cd5a) * 2; 0x7f < uVar2; uVar2 = uVar2 >> 1) {
    iVar3 = iVar3 + 1;
  }
  iVar3 = iVar3 * 8 + (uVar2 >> 3 & 7);
  if (IO8(0x3cd59) < iVar3) {
    iVar3 = (int)IO8(0x3cd59);
  }
  if (iVar3 < IO8(0x3cd58)) {
    iVar3 = (int)IO8(0x3cd58);
  }
  return IO8(0x3cd59) - iVar3;
}

/* @k10d clamp_and_store_offset @ 0x000d24e8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps an input value against a stored limit and stores the result in a global byte.
 * summary:
 *   The function reads a limit from DAT_0003f478 and checks flags in DAT_0003ce01 and
 *   DAT_0003ce06. If enabled, it computes the difference between param_1 and DAT_0003cd5e,
 *   clamps it to the range [-limit, limit], and returns the clamped value. It then stores
 *   param_1 (truncated to a byte) into DAT_0003cd5e. No callees are invoked.
 * @end */
uint clamp_and_store_offset(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)IO8(0x3f478);
  if (((BITS8(0x3ce01).b0 != 0)) ||
     ((uVar1 = 0, (BITS8(0x3ce06).b1 != 0) && ((BITS8(0x3ce06).b5 == 0))))) {
    uVar1 = param_1 - IO8(0x3cd5e);
    if ((int)uVar2 < param_1 - IO8(0x3cd5e)) {
      uVar1 = uVar2;
    }
    if ((int)uVar1 < (int)-uVar2) {
      uVar1 = -uVar2;
    }
  }
  IO8(0x3cd5e) = (signed char)param_1;
  return uVar1;
}

/* @k10d set_dat_0003cd5c_to_0x7f @ 0x000d252a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the constant 0x7f to the global variable DAT_0003cd5c.
 * summary:
 *   The function performs a single store operation, setting DAT_0003cd5c to 0x7f. It has no
 *   other side effects, no callees, and no conditional logic. The role of DAT_0003cd5c is
 *   not determinable from the provided pseudocode.
 * @end */
void set_dat_0003cd5c_to_0x7f(void)

{
  IO8(0x3cd5c) = 0x7f;
  return;
}

/* @k10d sum_abs_short_differences @ 0x000d2534
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the sum of absolute differences between consecutive 16-bit ae_values in an array.
 * summary:
 *   Iterates over a count (from DAT_0003cd4d) of 16-bit elements in param_1, accumulating
 *   the absolute difference between each element and the next. The running sum is clamped
 *   to 0xffff before being returned. No callees are invoked.
 * @end */
uint sum_abs_short_differences(ushort *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = (uint)IO8(0x3cd4d);
  uVar3 = 0;
  do {
    iVar1 = (uint)*param_1 - (uint)param_1[1];
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    uVar3 = uVar3 + iVar1;
    uVar2 = uVar2 - 1;
    param_1 = param_1 + 1;
  } while (uVar2 != 0);
  if (0xffff < uVar3) {
    uVar3 = 0xffff;
  }
  return uVar3 & 0xffff;
}

/* @k10d update_two_pointer_pairs @ 0x000d256c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads two ae_values from memory locations derived from base pointers and stores them into
 *   four global variables.
 * summary:
 *   The function takes two base pointers (_DAT_0003cc88 and _DAT_0003cc8c), adds 8 to each,
 *   and calls sum_abs_short_differences twice per base. The first call uses the adjusted
 *   base directly, while the second adds an offset calculated from DAT_0003cd4e * 2. The
 *   results are stored in _DAT_0003ccc8, _DAT_0003ccca, _DAT_0003cccc, and _DAT_0003ccce
 *   respectively. The role of sum_abs_short_differences and the specific data structures
 *   involved are not determinable from the provided context.
 * @end */
void update_two_pointer_pairs(void)

{
  int iVar1;
  
  iVar1 = IO32(0x3cc88) + 8;
  IO16(0x3ccc8) = sum_abs_short_differences((ushort *)(iVar1));
  IO16(0x3ccca) = sum_abs_short_differences((ushort *)(iVar1 + (uint)IO8(0x3cd4e) * 2));
  iVar1 = IO32(0x3cc8c) + 8;
  IO16(0x3cccc) = sum_abs_short_differences((ushort *)(iVar1));
  IO16(0x3ccce) = sum_abs_short_differences((ushort *)(iVar1 + (uint)IO8(0x3cd4e) * 2));
  return;
}

/* @k10d update_status_bits_from_flags @ 0x000d25be
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads a 16-bit flag array and updates specific bits in a status byte based on their
 *   ae_values.
 * summary:
 *   Iterates through 16 unsigned short ae_values starting at DAT_0003ccc8, comparing each
 *   against a threshold at DAT_0003ccc4. It constructs a bitmask (uVar2) where bit i is set
 *   if the i-th flag exceeds the threshold. The resulting mask is masked with 0x2f or 0x1f
 *   depending on lower bits, and the result is written to the lower 7 bits of DAT_0003cb9b,
 *   preserving the upper 2 bits.
 * @end */
void update_status_bits_from_flags(void)

{
  ushort uVar1;
  ushort uVar2;
  byte bVar3;
  volatile ushort *puVar4;
  
  uVar1 = 0x801;
  uVar2 = 0xf0;
  puVar4 = (volatile ushort *)&DAT_0003ccc8;
  do {
    if (IO16(0x3ccc4) < *puVar4) {
      uVar2 = uVar2 | uVar1;
    }
    uVar1 = uVar1 << 1;
    puVar4 = puVar4 + 1;
  } while (-1 < (short)uVar1);
  if (((uVar2 & 3) == 0) || ((uVar2 & 0xc) == 0)) {
    bVar3 = (byte)uVar2 & 0x2f;
  }
  else {
    bVar3 = (byte)uVar2 & 0x1f;
  }
  IO8(0x3cb9b) = IO8(0x3cb9b) & 0xc0 | bVar3;
  return;
}

/* @k10d compute_max_pair_diff @ 0x000d260e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Iterates a ushort array to find the maximum absolute difference between adjacent
 *   elements and stores the result.
 * summary:
 *   The function reads a count from DAT_0003cd47 and iterates through a ushort array
 *   starting at _DAT_0003cc88 + 0xc. It calculates the absolute difference between each
 *   element and the element four bytes ahead (puVar4[4]), tracking the maximum value found.
 *   It stores the maximum difference in _DAT_0003ccd8 and the index of the maximum in
 *   DAT_0003ccd6. It also sets or clears bit 2 of DAT_0003cb80 based on whether the maximum
 *   exceeds a threshold in DAT_0003f405.
 * @end */
void compute_max_pair_diff(void)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  ushort *puVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  
  uVar1 = 0;
  if ((IO8(0x3cb9b) & 0x1f) == 0x15) {
    uVar2 = -(uint)IO8(0x3f473);
  }
  else if ((IO8(0x3cb9b) & 0x1f) == 0x1a) {
    uVar2 = (uint)IO8(0x3f473);
  }
  else {
    uVar2 = 0;
  }
  puVar4 = (ushort *)(IO32(0x3cc88) + 0xc);
  iVar7 = 0;
  iVar6 = IO8(0x3cd47) - 0x10;
  iVar5 = (int)puVar4 - IO32(0x3cc88);
  do {
    uVar3 = (uint)*puVar4 - (uint)puVar4[4];
    if ((int)uVar3 < 0) {
      uVar3 = -uVar3;
    }
    if ((int)(uVar1 + uVar2) < (int)uVar3) {
      iVar7 = iVar5 / 2;
      uVar1 = uVar3;
    }
    puVar4 = puVar4 + 1;
    iVar5 = iVar5 + 2;
    iVar6 = iVar6 + -1;
  } while (iVar6 != 0);
  if (IO8(0x3f405) < uVar1) {
    BITS8(0x3cb80).b2 = 1;
  }
  else {
    BITS8(0x3cb80).b2 = 0;
  }
  IO8(0x3ccd6) = (signed char)iVar7;
  IO16(0x3ccd8) = (short)uVar1;
  return;
}

/* @k10d find_max_pairwise_diff_index @ 0x000d26ac
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Scans a fixed 11-entry array of 16-bit ae_values to find the index with the largest
 *   absolute difference from the element four positions ahead.
 * summary:
 *   Iterates over 11 consecutive ushort elements starting at a computed offset within the
 *   DAT_0003cc88 buffer. For each element, it computes the absolute difference between the
 *   current value and the value four slots later, tracking the maximum difference and its
 *   index. Stores the winning index (as a char) into DAT_0003ccd7 and the maximum
 *   difference (as a short) into _DAT_0003ccda. The starting offset is derived from
 *   DAT_0003cc92 and clamped to ensure the 4-slot lookahead stays within bounds defined by
 *   DAT_0003cd47.
 * @end */
void find_max_pairwise_diff_index(void)

{
  uint uVar1;
  int iVar2;
  ushort *puVar3;
  uint uVar4;
  ushort *puVar5;
  ushort *puVar6;
  int iVar7;
  
  iVar2 = IO8(0x3cc92) - 3;
  if (iVar2 < 0) {
    iVar2 = 0;
  }
  puVar3 = (ushort *)(IO32(0x3cc88) + iVar2 * 2);
  puVar5 = (ushort *)(IO32(0x3cc88) + 0xc);
  if ((puVar5 < puVar3) &&
     (puVar6 = (ushort *)(IO32(0x3cc88) + (uint)IO8(0x3cd47) * 2 + -0x2a), puVar5 = puVar3,
     puVar6 <= puVar3)) {
    puVar5 = puVar6;
  }
  uVar1 = 0;
  iVar7 = 0xb;
  iVar2 = (int)puVar5 - IO32(0x3cc88);
  puVar3 = puVar5;
  do {
    uVar4 = (uint)*puVar3 - (uint)puVar3[4];
    if ((int)uVar4 < 0) {
      uVar4 = -uVar4;
    }
    if (uVar1 < uVar4) {
      puVar5 = (ushort *)(iVar2 / 2);
      uVar1 = uVar4;
    }
    puVar3 = puVar3 + 1;
    iVar2 = iVar2 + 2;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  IO8(0x3ccd7) = (signed char)(uint32_t)puVar5;
  IO16(0x3ccda) = (short)uVar1;
  return;
}

/* @k10d clamp_and_store_byte_000d2730 @ 0x000d2730
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a value between 10 and DAT_0003cd47-0x10, subtracts 2, and stores the result in
 *   DAT_0003cc92.
 * summary:
 *   Reads DAT_0003ccd6 and clamps it to the range [10, DAT_0003cd47 - 0x10]. The clamped
 *   value is decremented by 2 and stored as a signed char in DAT_0003cc92. No callees are
 *   invoked; the function only performs arithmetic and a single global write.
 * @end */
void af_safox_write_3cc92(void)

{
  uint uVar1;
  
  uVar1 = 10;
  if ((10 < IO8(0x3ccd6)) && (uVar1 = IO8(0x3cd47) - 0x10, IO8(0x3ccd6) < uVar1)) {
    uVar1 = (uint)IO8(0x3ccd6);
  }
  IO8(0x3cc92) = (signed char)uVar1 + -2;
  return;
}

/* @k10d compute_four_derived_values @ 0x000d2756
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Calls compute_mean_deviation four times on two base pointers and their offset variants,
 *   storing results in four consecutive globals.
 * summary:
 *   Reads two 16-bit ae_values from DAT_0003cc88 and DAT_0003cc8c, and their counterparts
 *   offset by DAT_0003cd4f*2. Passes each to compute_mean_deviation and stores the four
 *   return ae_values into DAT_0003ccc8, DAT_0003ccca, DAT_0003cccc, and DAT_0003ccce. No other
 *   side effects are visible.
 * @end */
void compute_four_derived_values(void)

{
  IO16(0x3ccc8) = compute_mean_deviation((ushort *)(IO32(0x3cc88)));
  IO16(0x3ccca) = compute_mean_deviation((ushort *)(IO32(0x3cc88) + (uint)IO8(0x3cd4f) * 2));
  IO16(0x3cccc) = compute_mean_deviation((ushort *)(IO32(0x3cc8c)));
  IO16(0x3ccce) = compute_mean_deviation((ushort *)(IO32(0x3cc8c) + (uint)IO8(0x3cd4f) * 2));
  return;
}

/* @k10d compute_mean_deviation @ 0x000d27a0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the mean absolute deviation of a series of ae_values from their local midpoints.
 * summary:
 *   Iterates over a count (DAT_0003cd4d) of 3-element records in param_1. For each record,
 *   it calculates the absolute difference between the second element and the average of the
 *   first and third elements, accumulating the sum. The final sum is right-shifted by 1 and
 *   clamped to a maximum of 0xffff before being returned.
 * @end */
uint compute_mean_deviation(ushort *param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  uVar3 = (uint)IO8(0x3cd4d);
  uVar2 = 0;
  do {
    iVar1 = (uint)param_1[4] - ((uint)*param_1 + (uint)param_1[8]) / 2;
    if (iVar1 < 0) {
      iVar1 = -iVar1;
    }
    uVar2 = uVar2 + iVar1;
    param_1 = param_1 + 1;
    uVar3 = uVar3 - 1;
  } while (uVar3 != 0);
  uVar2 = uVar2 >> 1;
  if (0xffff < uVar2) {
    uVar2 = 0xffff;
  }
  return uVar2 & 0xffff;
}

/* @k10d shift_and_average_ushort_array @ 0x000d27e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Performs a left-shift and 3-tap averaging operation on an array of unsigned short
 *   ae_values.
 * summary:
 *   The function processes an array of param_1 unsigned short ae_values pointed to by param_2.
 *   It conditionally left-shifts the input ae_values by 1 bit based on the state of
 *   DAT_0003cd2c. It then computes a new value for each element as the average of the
 *   current element and its two neighbors (offset by param_1), effectively applying a
 *   simple smoothing or interpolation filter. It also counts how many elements exceed a
 *   threshold stored in _DAT_0003f252 and sets bit 7 of DAT_0003cb9b if this count meets a
 *   condition derived from DAT_0003cd47 and DAT_0003f19c.
 * @end */
void shift_and_average_ushort_array(int param_1,ushort *param_2)

{
  bool bVar1;
  uint uVar2;
  ushort *puVar3;
  ushort *puVar4;
  int iVar5;
  ushort *puVar6;
  int iVar7;
  ushort *puVar8;
  int iVar9;
  uint16_t uStack_1a[13];   /* stock frame fp-0x1a reaches up to the frame pointer */
  
  iVar7 = 8;
  do {
    iVar9 = iVar7 + -1;
    bVar1 = 0 < iVar7;
    *(uint8_t *)((int)uStack_1a + iVar7 + 1) = *(uint8_t *)(iVar7 + 0xfb0ab);
    iVar7 = iVar9;
  } while (bVar1 && iVar9 != 0);
  if ((DAT_0003cd2c & 1) == 0) {
    iVar7 = 0;
    do {
      *(short *)(iVar7 + (int)param_2) = *(short *)(iVar7 + (int)(param_2 + -0x6f8)) << 1;
      iVar7 = iVar7 + 2;
      puVar4 = param_2;
      puVar6 = param_2 + -0x6f8;
      puVar8 = param_2 + param_1;
    } while (iVar7 < param_1 * 2);
  }
  else {
    puVar3 = param_2;
    iVar7 = 0;
    do {
      iVar9 = iVar7 + 1;
      puVar4 = puVar3 + 1;
      uStack_1a[iVar7 + 1] = *puVar3;
      puVar3 = puVar4;
      puVar6 = param_2;
      iVar7 = iVar9;
      puVar8 = param_2;
    } while (iVar9 < param_1);
  }
  iVar9 = 0;
  iVar7 = (uint)DAT_0003cd47 + param_1 * -2;
  do {
    if (_DAT_0003f252 <= *puVar6) {
      iVar9 = iVar9 + 1;
    }
    *puVar8 = (ushort)((int)((uint)puVar6[param_1] * 2 + (uint)*puVar6 + (uint)puVar6[param_1 * 2])
                      >> 1);
    puVar6 = puVar6 + 1;
    puVar8 = puVar8 + 1;
    iVar7 = iVar7 + -1;
  } while (iVar7 != 0);
  if ((DAT_0003cd2c & 1) == 0) {
    uVar2 = (uint)DAT_0003cd47;
    iVar7 = 0;
    do {
      *(short *)((int)param_2 + iVar7 + (uVar2 - param_1) * 2) =
           *(short *)(iVar7 + (int)puVar6) << 1;
      iVar7 = iVar7 + 2;
    } while (iVar7 < param_1 * 2);
  }
  else {
    iVar7 = (uint)DAT_0003cd47 + param_1 * -2;
    do {
      puVar6 = puVar6 + -1;
      puVar6[param_1] = *puVar6;
      iVar7 = iVar7 + -1;
    } while (iVar7 != 0);
    iVar7 = param_1 << 1;
    do {
      puVar4 = puVar4 + -1;
      iVar5 = iVar7 + -2;
      *puVar4 = *(short *)((int)uStack_1a + iVar7) << 1;
      iVar7 = iVar5;
    } while (iVar5 != 0);
  }
  if (((int)((uint)DAT_0003cd47 + param_1 * -2 >> (DAT_0003f19c & 0x1f)) <= iVar9) &&
     ((DAT_0003cd2c & 4) == 0)) {
    DAT_0003cb9b = DAT_0003cb9b | 0x80;
  }
  return;
}
