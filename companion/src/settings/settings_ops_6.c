/* settings_ops_6.c - Companion Settings Part 6 (0xf6fbc..0xf8266)
 * Consolidated from 33 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"
#include "ram_flasher.h"

/* @k10d check_status_and_return_code @ 0x000f6fbc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates bits in DAT_0003c12e and DAT_0003ce06 to return a status code (0, 6, or 7).
 * summary:
 *   The function checks if bits 2 and 3 of DAT_0003c12e are clear. If so, it calls
 *   call_with_low_two_bits(0), potentially sets bit 7 of DAT_0003ce04, calls
 *   clear_status_flag_bits_000cca22, clears bits 0-2 of DAT_0003ce01, and returns 7.
 *   Otherwise, it checks bit 4 of DAT_0003c12e or bits 2-3 of DAT_0003ce06 to return 6. If
 *   neither condition is met, it returns 0.
 * @end */
uint32_t __attribute__((noinline, noipa)) check_status_and_return_code(void)

{
  undefined4 uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((IO8(0x3c12e) & 0xc) == 0) {
    iVar2 = call_with_low_two_bits();
    if (iVar2 == 0) {
      BITS8(0x3ce04).b7 = 1;
    }
    sm_clear_status_flag_bits();
    IO8(0x3ce01) = IO8(0x3ce01) & 0xf8;
    uVar1 = 7;
  }
  else if (((BITS8(0x3c12e).b4 != 0)) || (((BITS8(0x3ce06).b2 == 0) && ((BITS8(0x3ce06).b3 == 0)))))
  {
    uVar1 = 6;
  }
  return uVar1;
}

/* @k10d FUN_000f6ffe @ 0x000f6ffe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) process_byte_flag_and_dispatch(void)

{
  int iVar1;
  
  if ((((BITS8(0x3c128).b6 != 0)) && ((BITS8(0x3ce06).b1 == 0))) &&
     (((BITS8(0x3ce00).b5 == 0) || ((BITS8(0x3cb80).b0 != 0))))) {
    check_and_update_byte_flag();
    iVar1 = call_with_low_two_bits();
    if (iVar1 == 0) {
      sm_update_counter_and_flags();
      BITS8(0x3ce01).b0 = 0;
      BITS8(0x3ce04).b7 = 1;
      sm_process_state_flags_and_dispatch_1();
    }
  }
  return;
}

/* @k10d call_with_low_two_bits @ 0x000f7044
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Passes the low two bits of DAT_0003c12e to xor_with_low_nibble_shifted.
 * summary:
 *   Reads the global DAT_0003c12e, masks it with 3 to extract the low two bits, and passes
 *   that value as the sole argument to xor_with_low_nibble_shifted. No other side effects
 *   are visible in the pseudocode. The role of DAT_0003c12e and xor_with_low_nibble_shifted
 *   is unknown.
 * @end */
uint32_t __attribute__((noinline, noipa)) call_with_low_two_bits(void)

{
  undefined4 uVar1;
  
  uVar1 = sm_xor_with_low_nibble_shifted(IO8(0x3c12e) & 3);
  return uVar1;
}

/* @k10d FUN_000f7078 @ 0x000f7078
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint16_t __attribute__((noinline, noipa)) poll_input_and_return_value(void)

{
  poll_input_and_fill_buffer(0x82,0x11,(volatile void *)&DAT_0003c13c,2);
  return IO16(0x3c13c);
}

/* @k10d FUN_000f7094 @ 0x000f7094
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) clamp_products_and_send_command(void)

{
  uint uVar1;
  undefined4 uVar2;
  uint uVar3;
  bool bVar4;
  
  if ((BITS8(0x3c128).b6 != 0)) {
    bVar4 = (IO16(0x3ce24) & 0x8000) == 0x8000;
    if (bVar4) {
      IO16(0x3ce24) = IO16(0x3ce24) & 0x7fff;
    }
    if ((BITS8(0x3ce01).b0 == 0)) {
      uVar1 = compute_clamped_delta_value(IO16(0x3ce30),IO16(0x3ce18));
      uVar1 = uVar1 & 0xffff;
      uVar2 = af_safox_clamp_product_to_16bit((uint)IO16(0x3ce18),(uint)IO16(0x3ce30),uVar1);
      IO16(0x3cc6a) = IO16(0x3ce2c) + (short)uVar2 + IO16(0x3cc6a);
      uVar3 = sm_clamp_shifted_value_to_16_bits((uint)IO16(0x3cc6a));
      IO16(0x3cc30) = (short)uVar3;
    }
    else {
      uVar1 = (uint)IO16(0x3ce24);
    }
    sm_clamp_product_to_16bit_1(IO16(0x3ce0e),uVar1);
    uVar1 = sm_clamp_shifted_value_to_16_bits(0x400);
    IO16(0x3c13c) = (ushort)uVar1;
    if (bVar4) {
      IO16(0x3c13c) = (ushort)uVar1 | 0x8000;
    }
    send_two_byte_command_with_payload(0x89,0x14,(volatile void *)&DAT_0003c13c,2);
  }
  return;
}

/* @k10d FUN_000f7164 @ 0x000f7164
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) process_status_and_poll_input(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    if ((BITS8(0x3ce01).b0 != 0)) {
      process_status_update(1);
    }
    if ((BITS8(0x3ce01).b0 == 0)) {
      poll_input_and_return_value();
    }
    else {
      poll_input_and_fill_buffer(0x82,0x15,(volatile void *)&DAT_0003c13c,2);
    }
    IO16(0x3ce1c) = IO16(0x3c13c);
  }
  return;
}

/* @k10d process_state_transition_000f71a6 @ 0x000f71a6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a flag and state value to invoke subroutines and update a linked list of state
 *   ae_values.
 * summary:
 *   The function is gated by bit 6 of DAT_0003c128. If the low 3 bits of _DAT_0003ce22 are
 *   1, it calls clamp_products_and_send_command and increments _DAT_0003ce22. It always calls
 *   check_and_update_byte_flag if the initial flag is set. It then conditionally shifts
 *   ae_values from _DAT_0003ce24 to _DAT_0003ce30 and _DAT_0003ce30 to _DAT_0003ce36, and
 *   manipulates bits in DAT_0003ce05.
 * @end */
void __attribute__((noinline, noipa)) process_state_transition(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    if ((IO16(0x3ce22) & 7) == 1) {
      clamp_products_and_send_command();
      IO16(0x3ce22) = IO16(0x3ce22) + 1;
    }
    check_and_update_byte_flag();
    if ((((BITS8(0x3c12e).b5 != 0)) || ((IO8(0x3c12e) & 0xc) == 0)) || (200 < IO16(0x3ce22))) {
      IO16(0x3ce36) = IO16(0x3ce30);
      IO16(0x3ce30) = IO16(0x3ce24);
      if ((IO8(0x3ce05) & 2) != 0) {
        IO16(0x3ce38) = 0;
      }
      IO8(0x3ce05) = IO8(0x3ce05) & 0xef | 2;
    }
  }
  return;
}

/* @k10d extract_shifted_field_if_flag_set @ 0x000f7210
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns param_1, or a right-shifted value from DAT_0003c13c if bit 6 of DAT_0003c128 is
 *   set.
 * summary:
 *   Checks bit 6 (0x40) of the global DAT_0003c128. If set, it calls
 *   poll_input_and_fill_buffer with arguments 0x82, 0x13, a pointer to DAT_0003c13c, and 2,
 *   then returns the value at DAT_0003c13c shifted right by 5 bits. Otherwise, it returns
 *   the input parameter unchanged. The role of DAT_0003c128 and DAT_0003c13c is not
 *   determinable from the provided context.
 * @end */
int __attribute__((noinline, noipa)) extract_shifted_field_if_flag_set(int param_1)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    poll_input_and_fill_buffer(0x82,0x13,(volatile uint8_t *)&DAT_0003c13c,2);
    param_1 = (int)(uint)IO16(0x3c13c) >> 5;
  }
  return param_1;
}

/* @k10d prepare_and_send_3_byte_packet @ 0x000f723a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Constructs a 3-byte payload from a parameter and a computed value, then sends it via
 *   send_two_byte_command_with_payload.
 * summary:
 *   The function checks status flags in DAT_0003c128 and DAT_0003ce06/05. If valid, it
 *   stores param_1 (potentially ORed with 0x8000) into _DAT_0003ce24. It calls
 *   clamp_products_and_send_command, then computes a value using clamp_shifted_value_to_16_bits with
 *   _DAT_0003cc6a and _DAT_0003ce0e. The result is packed into a 3-byte buffer at
 *   DAT_0003c13c (with sign extension logic) and sent via
 *   send_two_byte_command_with_payload with arguments 0x89, 0x12, and length 3. Finally, it
 *   sets bit 0x10 in DAT_0003ce05.
 * @end */
void __attribute__((noinline, noipa)) prepare_and_send_3_byte_packet(ushort param_1)

{
  uint uVar1;
  
  if (((BITS8(0x3c128).b6 != 0)) && (IO16(0x3cc6a) != 0)) {
    IO16(0x3ce22) = 0;
    IO16(0x3ce24) = param_1;
    if (((BITS8(0x3ce06).b5 != 0)) && ((BITS8(0x3ce05).b5 != 0))) {
      IO16(0x3ce24) = param_1 | 0x8000;
    }
    clamp_products_and_send_command();
    if ((short)IO16(0x3cc6a) < 0) {
      IO16(0x3ce24) = param_1;
      uVar1 = sm_clamp_shifted_value_to_16_bits(-(uint)IO16(0x3cc6a) & 0xffff);
      IO16(0x3cc30) = (short)uVar1;
    }
    else {
      IO16(0x3ce24) = param_1;
      uVar1 = sm_clamp_shifted_value_to_16_bits((uint)IO16(0x3cc6a));
      IO16(0x3cc30) = (short)uVar1;
    }
    IO8(0x3c13c) = 0;
    IO8(0x3c13d) = (byte)((ushort)IO16(0x3cc30) >> 8) & 0x3f;
    IO8(0x3c13e) = (undefined1)IO16(0x3cc30);
    if ((short)IO16(0x3cc6a) < 0) {
      IO8(0x3c13d) = IO8(0x3c13d) | 0x80;
    }
    send_two_byte_command_with_payload(0x89,0x12,(volatile void *)&DAT_0003c13c,3);
    BITS8(0x3ce05).b4 = 1;
  }
  return;
}

/* @k10d adjust_value_if_flag_set @ 0x000f730a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Subtracts the result of poll_input_and_return_value from DAT_0003cc6a into DAT_0003ce40 when bit 6 of
 *   DAT_0003c128 is set.
 * summary:
 *   Checks bit 6 (0x40) of the global DAT_0003c128. If set, it calls poll_input_and_return_value, stores
 *   the return value in DAT_0003ce40, then overwrites DAT_0003ce40 with the difference
 *   between DAT_0003cc6a and that return value. If the bit is clear, the function returns
 *   without modifying DAT_0003ce40. The roles of the involved globals and the callee are
 *   not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) adjust_value_if_flag_set(void)

{
  short sVar1;
  
  sVar1 = IO16(0x3cc6a);
  if ((BITS8(0x3c128).b6 != 0)) {
    IO16(0x3ce40) = poll_input_and_return_value();
    IO16(0x3ce40) = sVar1 - IO16(0x3ce40);
  }
  return;
}

/* @k10d negate_value_if_flag_set @ 0x000f732c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Negates the result of poll_input_and_return_value and stores it in DAT_0003ce40 if bit 6 of
 *   DAT_0003c128 is set.
 * summary:
 *   Checks bit 6 (0x40) of the global flag word DAT_0003c128. If set, it calls
 *   poll_input_and_return_value, negates the returned value, and writes the result to DAT_0003ce40. If the
 *   flag is clear, the function returns without modifying DAT_0003ce40. The specific roles
 *   of the globals and the callee are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) negate_value_if_flag_set(void)

{
  if ((BITS8(0x3c128).b6 != 0)) {
    IO16(0x3ce40) = poll_input_and_return_value();
    IO16(0x3ce40) = -IO16(0x3ce40);
  }
  return;
}

/* @k10d verify_buffer_checksum @ 0x000f7384
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Polls a status flag, then computes and compares an XOR checksum of a buffer to verify
 *   data integrity.
 * summary:
 *   The function first waits for a condition (DAT_0003c13c == 1) with a timeout of 100
 *   iterations. If successful, it calculates the XOR of 0x1bfe bytes from the buffer
 *   pointed to by param_1. It then compares this calculated checksum against a value read
 *   from DAT_0003c13c (after a second call to poll_input_and_fill_buffer). Returns 1 if the
 *   checksums match, 0 otherwise. The callees appear to be low-level I/O or delay
 *   functions, but their specific roles are not verified.
 * @end */
uint32_t __attribute__((noinline, noipa)) verify_buffer_checksum(int param_1)

{
  bool bVar1;
  undefined4 uVar2;
  uint uVar3;
  int iVar4;
  byte bVar5;
  
  bVar1 = false;
  iVar4 = 100;
  bVar5 = 0;
  poll_keypad_with_retry(0xa0,0x55);
  cc_busy_wait_on_mode_flag(100);
  do {
    poll_input_and_fill_buffer(0xa2,1,(volatile void *)&DAT_0003c13c,1);
    if (IO8(0x3c13c) == 1) {
      bVar1 = true;
    }
    else {
      iVar4 = iVar4 + -1;
    }
    cc_wait_for_mode_flag_and_toggle(1);
  } while ((!bVar1) && (iVar4 != 0));
  if (iVar4 == 0) {
    uVar2 = 0;
  }
  else {
    cc_wait_for_mode_flag_and_toggle(0xe);
    send_two_byte_command_with_payload((uint)(0xa9),(short)(0xa2),(uint8_t *)(param_1),(short)(0x1bfe));
    cc_wait_for_mode_flag_and_toggle(500);
    uVar3 = 0;
    do {
      bVar5 = bVar5 ^ *(byte *)(uVar3 + param_1);
      uVar3 = uVar3 + 1;
    } while (uVar3 < 0x1bfe);
    cc_busy_wait_on_mode_flag(100);
    poll_input_and_fill_buffer(0xa2,0x83,(volatile void *)&DAT_0003c13c,1);
    cc_wait_for_mode_flag_and_toggle(100);
    if (IO8(0x3c13c) == bVar5) {
      poll_keypad_with_retry(0xa0,0x80);
      uVar2 = 1;
    }
    else {
      poll_keypad_with_retry(0xa0,0x82);
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d compute_scaled_offset @ 0x000f766e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a scaled integer offset from two parameters based on a bitfield condition in
 *   the third.
 * summary:
 *   The function extracts bits 20-28 of param_3. If that 9-bit field is zero, it returns
 *   (param_1 >> 20) * 0x200000, or 0 if the result is zero. Otherwise, it returns param_1 *
 *   2 if param_1 * 2 equals -param_3 * 2, otherwise it returns param_1 * 2. The logic
 *   appears to be a specialized offset or size calculation, possibly for memory alignment
 *   or buffer indexing, but the specific domain is not determinable from the code alone.
 * @end */
int __attribute__((noinline, noipa)) compute_scaled_offset(uint param_1, uint32_t param_2, uint param_3, uint32_t param_x3)

{
  int iVar1;
  
  if ((param_3 >> 0x14 & 0x7ff) == 0) {
    iVar1 = (param_1 >> 0x14) * 0x200000;
    if (iVar1 == 0) {
      return 0;
    }
  }
  else {
    iVar1 = param_1 * 2;
    if ((iVar1 != 0) && (iVar1 + param_3 * -2 == 0)) {
      return iVar1;
    }
  }
  return iVar1;
}

/* @k10d divide_two_integers @ 0x000f78b0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Performs integer division of param_1 by param_2 and returns the quotient.
 * summary:
 *   The function takes two integer parameters and returns the result of dividing the first
 *   by the second. It has no callees and no side effects. It is called by eight other
 *   functions, likely serving as a helper for arithmetic operations.
 * @end */
int __attribute__((noinline, noipa)) divide_two_integers(int param_1,int param_2)

{
  return param_1 / param_2;
}

/* @k10d normalize_fixed_point_value @ 0x000f78fe
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Normalizes a 32-bit fixed-point value to a standard range based on its exponent field.
 * summary:
 *   Extracts the exponent from bits 12-30 of param_1 and adjusts the mantissa
 *   (param_1/param_2) to a normalized range. Returns 0 for underflow, clamps to 0x7fffffff
 *   or -0x80000000 for overflow, and otherwise returns the normalized signed value. No
 *   callees are invoked.
 * @end */
int __attribute__((noinline, noipa)) normalize_fixed_point_value(uint param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ((param_1 & 0x7fffffff) >> 0x14) - 0x3ff;
  if (iVar1 < 0) {
    return 0;
  }
  uVar2 = 0x1f - iVar1;
  if ((int)uVar2 < 0) {
    if (-1 < (int)param_1) {
      return 0x7fffffff;
    }
    return -0x80000000;
  }
  return ((param_1 << 0xb | param_2 >> 0x15 | 0x80000000) >> (uVar2 & 0x1f) ^ (int)param_1 >> 0x1f)
         - ((int)param_1 >> 0x1f);
}

/* @k10d count_leading_zeros @ 0x000f793c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the number of leading zero bits in a 32-bit unsigned integer.
 * summary:
 *   The function computes the index of the most significant set bit in param_1 and returns
 *   31 minus that index, which is the count of leading zeros. It handles the zero input
 *   case by returning 0 and uses bit manipulation to determine the magnitude of the input.
 *   No callees are invoked, and the result is returned in r4.
 * @end */
int __attribute__((noinline, noipa)) count_leading_zeros(uint param_1)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ((param_1 & 0x7fffffff) >> 0x17) - 0x7f;
  if (iVar1 < 0) {
    return 0;
  }
  uVar2 = 0x1f - iVar1;
  if ((int)uVar2 < 0) {
    if (-1 < (int)param_1) {
      return 0x7fffffff;
    }
    return -0x80000000;
  }
  return ((param_1 << 8 | 0x80000000) >> (uVar2 & 0x1f) ^ (int)param_1 >> 0x1f) -
         ((int)param_1 >> 0x1f);
}

/* @k10d abs_uint_via_helper @ 0x000f7974
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the absolute value of a 32-bit unsigned integer using a sign-bit mask and a
 *   helper call.
 * summary:
 *   Extracts the sign bit of param_1 and constructs a mask (0xffffffff if negative, 0
 *   otherwise). It applies the standard absolute-value idiom (x ^ mask) - mask to get the
 *   magnitude, passes it to compute_page_table_entry, and ORs the result with the original
 *   sign-bit mask. The function returns a value in r4.
 * @end */
uint __attribute__((noinline, noipa)) abs_uint_via_helper(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (int)param_1 >> 0x1f;
  uVar2 = uVar1 << 0x1f;
  uVar1 = compute_page_table_entry((param_1 ^ uVar1) - uVar1);
  return uVar1 | uVar2;
}

/* @k10d abs_value_via_helper @ 0x000f798e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes the absolute value of a signed 32-bit integer using a helper function.
 * summary:
 *   The function extracts the sign bit of param_1 and uses it to compute the absolute value
 *   via XOR and subtraction. It then calls compute_log2_index on the result and ORs the
 *   sign bit back into the return value. The callee compute_log2_index is not named, so its
 *   specific role is unknown.
 * @end */
uint __attribute__((noinline, noipa)) abs_value_via_helper(uint param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (int)param_1 >> 0x1f;
  uVar2 = uVar1 << 0x1f;
  uVar1 = compute_log2_index((param_1 ^ uVar1) - uVar1);
  return uVar1 | uVar2;
}

/* @k10d compute_modulo_000f79a8 @ 0x000f79a8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the remainder of param_1 divided by param_2.
 * summary:
 *   A simple arithmetic helper that computes the modulo of two integer arguments. It has no
 *   callees and no side effects. The three callers at 0x000f66a6, 0x000f69ca, and
 *   0x000f6522 use it for remainder calculations.
 * @end */
int __attribute__((noinline, noipa)) compute_modulo(int param_1,int param_2)

{
  return param_1 % param_2;
}

/* @k10d unsigned_divide @ 0x000f7bbc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Performs an unsigned integer division of param_1 by param_2 and returns the quotient.
 * summary:
 *   The function takes two unsigned integer parameters and returns the result of dividing
 *   the first by the second. It has no callees and no side effects. It is called by eight
 *   other functions, likely as a helper for arithmetic operations.
 * @end */
uint __attribute__((noinline, noipa)) unsigned_divide(uint param_1,uint param_2)

{
  return param_1 / param_2;
}

/* @k10d compute_page_table_entry @ 0x000f7c04
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a 32-bit page table entry from a virtual address and a base flag value.
 * summary:
 *   The function takes a virtual address in param_1 and normalizes it by left-shifting
 *   until it falls within the 0x40000000..0x7fffffff range, tracking the shift amount in
 *   iVar1. It then constructs a 32-bit value where the upper 10 bits encode the shift
 *   amount minus 1, and the lower 22 bits contain the shifted address masked to 0x3fffffff.
 *   This pattern is characteristic of a simple page table entry or memory descriptor
 *   construction routine.
 * @end */
uint64_t __attribute__((noinline, noipa)) compute_page_table_entry(uint param_1)

{
  int iVar1;
  
  iVar1 = 0x41e;
  if (param_1 != 0) {
    if (param_1 < 0x10000) {
      param_1 = param_1 << 0x10;
      iVar1 = 0x40e;
    }
    if (param_1 < 0x1000000) {
      param_1 = param_1 << 8;
      iVar1 = iVar1 + -8;
    }
    if (param_1 < 0x10000000) {
      param_1 = param_1 << 4;
      iVar1 = iVar1 + -4;
    }
    if (param_1 < 0x40000000) {
      param_1 = param_1 << 2;
      iVar1 = iVar1 + -2;
    }
    return CONCAT44((param_1 & 0x3fffffff) >> 10 | (iVar1 + -1) * 0x100000,param_1 << 0x16);
  }
  return 0;
}

/* @k10d compute_log2_index @ 0x000f7c4e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes a 23-bit index from the position of the most significant set bit of the input.
 * summary:
 *   The function normalizes the input by left-shifting it until it falls into the range
 *   [0x40000000, 0x80000000), tracking the number of shifts in a local variable. It then
 *   extracts bits 7 through 29 of the normalized value to form a 23-bit result. A
 *   conditional increment is applied based on bit 7 of the normalized value and the parity
 *   of the extracted index. The final result is the extracted index plus a multiple of
 *   0x800000 derived from the shift count. Returns 0 if the input is 0.
 * @end */
int __attribute__((noinline, noipa)) compute_log2_index(uint param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0x9e;
  if (param_1 != 0) {
    if (param_1 < 0x10000) {
      param_1 = param_1 << 0x10;
      iVar2 = 0x8e;
    }
    if (param_1 < 0x1000000) {
      param_1 = param_1 << 8;
      iVar2 = iVar2 + -8;
    }
    if (param_1 < 0x10000000) {
      param_1 = param_1 << 4;
      iVar2 = iVar2 + -4;
    }
    if (param_1 < 0x40000000) {
      param_1 = param_1 << 2;
      iVar2 = iVar2 + -2;
    }
    uVar1 = (param_1 & 0x3fffffff) >> 7;
    if ((param_1 << 2 & 0x100) != 0) {
      uVar1 = uVar1 + ((param_1 << 2 & 0xff) == 0 && (uVar1 & 1) != 0);
    }
    return uVar1 + (iVar2 + -1) * 0x800000;
  }
  return 0;
}

/* @k10d compute_modulo_000f7ca0 @ 0x000f7ca0
 * name: model (proposed by the local model from the decompile, confidence 0.99)
 * purpose:
 *   Returns the remainder of param_1 divided by param_2.
 * summary:
 *   A simple arithmetic helper that computes the modulo of two unsigned integers. It has no
 *   callees and no side effects. The single caller at 0x000d0950 uses it for a remainder
 *   calculation.
 * @end */
uint __attribute__((noinline, noipa)) compute_modulo_1(uint param_1,uint param_2)

{
  return param_1 % param_2;
}

/* @k10d branch_on_flag_bit7 @ 0x000f8000
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Dispatches to one of two subroutines based on bit 7 of a global flag byte.
 * summary:
 *   Reads global DAT_00000002 and tests bit 7 (0x80). If clear, calls
 *   poll_status_and_dispatch; otherwise calls poll_status_and_dispatch_1.
 *   No other side effects are visible in this function itself.
 * @end */
void __attribute__((noinline, noipa)) branch_on_flag_bit7(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x2);
  if ((bVar1 & 0x80) == 0) {
    poll_status_and_dispatch();
  }
  else {
    poll_status_and_dispatch_1();
  }
  return;
}

/* @k10d poll_status_and_dispatch_000f8014 @ 0x000f8014
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls a status flag in DAT_00000005 and conditionally invokes a sequence of handler
 *   functions based on bit states.
 * summary:
 *   The function waits for bit 1 of DAT_00000005 to clear, then checks bit 0 and bit 7 of
 *   DAT_00000002 to determine execution path. It manipulates DAT_0000000a (setting/clearing
 *   bit 7) and calls various subroutines (clear_and_set_flag_bits_000d59c4,
 *   store_byte_and_constant, etc.) in a loop while bit 1 of DAT_00000005 is set. Returns a
 *   status code (0, 6, or 7) indicating the outcome of the polling sequence.
 * @end */
int __attribute__((noinline, noipa)) poll_status_and_dispatch(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = 0;
  __DI();
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x2);
    bVar4 = (bVar1 & 0x80) != 0;
    if (bVar4) {
      cc_clear_and_set_flag_bits();
      bVar1 = IO8(0xd1);
      IO8(0xd1) = bVar1 & 0xfe;
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x5);
    }
    BITS8(0xa).b7 = 1;
    if (bVar4) {
      store_byte_and_constant(0x3d08);
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        iVar2 = test_bit_2_of_dat_000000cf();
        if (iVar2 != 0) {
          clear_bit_2_of_global_flag();
          update_low_address_byte_state();
          configure_timer_channels();
          cc_init_globals_and_dispatch_event(0x41);
        }
        iVar2 = test_bit_2_of_dat_0003c030();
        if (iVar2 != 0) {
          iVar3 = 7;
          break;
        }
        bVar1 = IO8(0x5);
      }
      clear_dat_000000ce();
      bVar1 = IO8(0x5);
      if ((bVar1 & 1) != 0) {
        iVar3 = 7;
      }
    }
    else {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x5);
      }
    }
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    if (iVar3 == 0) {
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) == 0) {
        bVar1 = IO8(0x5);
      }
      BITS8(0xa).b7 = 1;
      bVar1 = IO8(0x5);
      while ((bVar1 & 2) != 0) {
        bVar1 = IO8(0x5);
      }
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
    }
  }
  else {
    iVar3 = 6;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  if (iVar3 != 7) {
    toggle_bit_and_wait_for_flag();
  }
  clear_two_flag_bits_and_call_helpers();
  __EI();
  return iVar3;
}

/* @k10d poll_status_and_dispatch_000f80d6 @ 0x000f80d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a status flag in DAT_00000005 and dispatches to different handler routines based
 *   on the result.
 * summary:
 *   The function waits for bit 1 of DAT_00000005 to be set, then checks bit 0 to determine
 *   the execution path. It calls FUN_000d5b38 with various arguments (0x4e, 0x41) and
 *   branches to different subroutines (store_byte_and_constant, infinite_loop,
 *   etc.) depending on the status. Returns a status code (0, 5, 6, or 7) indicating the
 *   outcome of the operation.
 * @end */
int __attribute__((noinline, noipa)) poll_status_and_dispatch_1(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  bool bVar4;
  
  iVar3 = 0;
  __DI();
  BITS8(0xa).b7 = 1;
  bVar1 = IO8(0x5);
  while ((bVar1 & 2) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  if ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x2);
    bVar4 = (bVar1 & 0x80) == 0;
    cc_clear_and_set_flag_bits();
    BITS8(0xd1).b0 = 0;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
    bVar1 = IO8(0x5);
    while ((bVar1 & 2) == 0) {
      bVar1 = IO8(0x5);
    }
    BITS8(0xa).b7 = 1;
    iVar2 = cc_init_globals_and_dispatch_event(0x4e);
    if (iVar2 == 0) {
      if (bVar4) {
        bVar1 = IO8(0x5);
        while ((bVar1 & 2) != 0) {
          bVar1 = IO8(0x5);
        }
      }
      else {
        store_byte_and_constant(0x3d08);
        bVar1 = IO8(0x5);
        while ((bVar1 & 2) != 0) {
          iVar2 = test_bit_2_of_dat_000000cf();
          if (iVar2 != 0) {
            clear_bit_2_of_global_flag();
            update_low_address_byte_state();
            configure_timer_channels();
            cc_init_globals_and_dispatch_event(0x41);
          }
          iVar2 = test_bit_2_of_dat_0003c030();
          if (iVar2 != 0) {
            iVar3 = 7;
            break;
          }
          bVar1 = IO8(0x5);
        }
        clear_dat_000000ce();
        bVar1 = IO8(0x5);
        if ((bVar1 & 1) != 0) {
          iVar3 = 7;
        }
      }
      infinite_loop(0xf423);
      if (iVar3 == 0) {
        cc_copy_1798_bytes_from_rodata();
        cc_copy_83_bytes_from_rodata();
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0x7f;
        ((void (*)(int))FLASHER_RUN)(bVar4);   /* the RAM flasher (ram_flasher.h); stock: call 0x3ec00 */
      }
      else {
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0x7f;
      }
    }
    else {
      iVar3 = 5;
      bVar1 = IO8(0xa);
      IO8(0xa) = bVar1 & 0x7f;
    }
  }
  else {
    iVar3 = 6;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0x7f;
  }
  if (iVar3 != 7) {
    toggle_bit_and_wait_for_flag();
  }
  clear_two_flag_bits_and_call_helpers();
  __EI();
  return iVar3;
}

/* @k10d test_bit_2_of_dat_0003c030 @ 0x000f81be
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns true if bit 2 of the global variable DAT_0003c030 is set.
 * summary:
 *   The function shifts the 32-bit value at DAT_0003c030 left by 29 bits and checks if the
 *   result is negative, which is the standard Ghidra idiom for testing bit 2 (31 - 29 = 2).
 *   It has no callees and no side effects. The role of DAT_0003c030 is unknown.
 * @end */
bool __attribute__((noinline, noipa)) test_bit_2_of_dat_0003c030(void)

{
  return (int)((uint)IO8(0x3c030) << 0x1d) < 0;
}

/* @k10d toggle_bit_and_wait_for_flag_000f81d2 @ 0x000f81d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets bit 2 of DAT_00000501, clears bit 2 of DAT_00000401, and waits for bit 2 of
 *   DAT_00000001 to be set.
 * summary:
 *   The function modifies two global variables (DAT_00000501 and DAT_00000401) by setting
 *   and clearing bit 2 respectively. It then calls infinite_loop with argument 5,
 *   followed by a busy-wait loop checking if bit 2 of DAT_00000001 is set. It repeats a
 *   similar pattern with argument 0x30d3 twice more, waiting for the same flag after each
 *   call. The role of the global variables and the specific hardware or subsystem involved
 *   is not determinable from the provided pseudocode and callees.
 * @end */
void __attribute__((noinline, noipa)) toggle_bit_and_wait_for_flag(void)

{
  byte bVar1;
  
  BITS8(0x501).b2 = 1;
  BITS8(0x401).b2 = 0;
  infinite_loop(5);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  infinite_loop(0x30d3);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  infinite_loop(0x30d3);
  bVar1 = IO8(0x1);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x1);
  }
  return;
}

/* @k10d infinite_loop_000f8214 @ 0x000f8214
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes an infinite loop with no operations.
 * summary:
 *   The function consists solely of a do-while loop that never terminates. It performs no
 *   memory accesses, calls no other functions, and has no observable side effects. It is
 *   called by two other functions at 0x000f81d2 and 0x000f80d6.
 * @end */
void __attribute__((noinline, noipa)) infinite_loop(uint32_t param_x0)
{
  IO16(0xce) = 0;
  IO16(0xc8) = (unsigned short)param_x0;
  IO16(0xce) = 0x1803;
  while (!BITS8(0xcf).b2) {
  }
  IO16(0xce) = 0;
}

/* @k10d store_byte_and_constant @ 0x000f8238
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Stores the input byte into DAT_000000c8 and writes the constant 0x1813 to
 *   _DAT_000000ce.
 * summary:
 *   The function takes a single byte parameter and writes it to the global variable
 *   DAT_000000c8. It then immediately writes the 16-bit constant 0x1813 to the adjacent
 *   global variable _DAT_000000ce. No other operations, memory accesses, or function calls
 *   are performed.
 * @end */
void __attribute__((noinline, noipa)) store_byte_and_constant(uint16_t param_1)

{
  IO16(0xce) = 0;
  IO16(0xc8) = param_1;
  IO16(0xce) = 0x1813;
  return;
}

/* @k10d clear_dat_000000ce @ 0x000f824c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets the global variable DAT_000000ce to zero.
 * summary:
 *   The function performs a single write operation, assigning the value 0 to the global
 *   variable DAT_000000ce. It has no other side effects, does not call any other functions,
 *   and returns immediately. The role of DAT_000000ce is not determinable from the provided
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) clear_dat_000000ce(void)

{
  IO16(0xce) = 0;
  return;
}

/* @k10d test_bit_2_of_dat_000000cf @ 0x000f8254
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns true if bit 2 of the global DAT_000000cf is set.
 * summary:
 *   The function reads the global variable DAT_000000cf and tests bit 2 (via the Ghidra
 *   idiom `(int)(x << 0x1d) < 0`). It returns a boolean result. No other side effects or
 *   callees are present.
 * @end */
bool __attribute__((noinline, noipa)) test_bit_2_of_dat_000000cf(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xcf);
  return (int)((uint)bVar1 << 0x1d) < 0;
}

/* @k10d clear_bit_2_of_global_flag @ 0x000f8266
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 2 (value 0x04) of the global variable at DAT_000000cf.
 * summary:
 *   The function performs a bitwise AND with 0xfb on the global variable DAT_000000cf,
 *   which clears bit 2 while preserving all other bits. It has no arguments, no return
 *   value, and no callees. The role of DAT_000000cf is not determinable from the provided
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) clear_bit_2_of_global_flag(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xcf);
  IO8(0xcf) = bVar1 & 0xfb;
  return;
}

/* @k10d multiply_two_floats_000f76e4 @ 0x000f76e4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Multiplies two 32-bit IEEE 754 single-precision floating-point ae_values and returns the
 *   64-bit result.
 * summary:
 *   The function takes four 32-bit parameters representing two float ae_values
 *   (param_1/param_2 and param_3/param_4) and performs floating-point multiplication. It
 *   handles special cases like zero, infinity, and NaN, and implements the core
 *   multiplication logic with exponent adjustment and mantissa multiplication. The result
 *   is returned as a 64-bit value, likely representing the high and low parts of the float
 *   result or a double-precision intermediate.
 * @end */
longlong __attribute__((noinline, noipa)) multiply_doubles(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  uint uVar4;
  longlong lVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  int iVar13;
  uint uVar14;
  uint uVar15;
  sbyte sVar17;
  uint uVar16;
  
  uVar14 = (param_1 ^ param_3) & 0x80000000;
  uVar12 = (param_1 & 0x7fffffff) >> 0x14;
  if (uVar12 == 0) {
    iVar13 = (int)(param_3 << 1) >> 0x15;
    if (iVar13 == 0) {
      return -1;
    }
    if (iVar13 != -1) goto LAB_000f76b8;
  }
  else {
    if (uVar12 == 0x7ff) {
      if ((param_1 & 0xfffff) != 0 || param_2 != 0) {
        return -1;
      }
      if ((int)(param_3 << 1) >> 0x15 == -1) {
        return -1;
      }
LAB_000f76da:
      return (ulonglong)(uVar14 | 0x7ff00000) << 0x20;
    }
    uVar8 = (param_3 & 0x7fffffff) >> 0x14;
    if (uVar8 == 0) goto LAB_000f76da;
    if (uVar8 != 0x7ff) {
      uVar11 = (param_3 & 0xfffff) << 10 | param_4 >> 0x16;
      uVar2 = (param_1 & 0xfffff) << 10 | param_2 >> 0x16 | 0x40000000;
      param_2 = param_2 * 0x400;
      uVar7 = uVar2;
      uVar10 = param_2;
      if (param_4 * 0x400 != 0) {
        uVar7 = param_4 * -0x400;
        uVar9 = (uint)((ulonglong)(CONCAT44(-(uint)(param_4 * 0x400 != 0) - uVar11,uVar7) << 2) >>
                      0x20);
        lVar5 = ((ulonglong)uVar7 & 0x3fffffff) * 4 * (ulonglong)uVar2 +
                (((ulonglong)uVar7 & 0x3fffffff) * 4 * (ulonglong)param_2 >> 0x20);
        uVar6 = (uint)((ulonglong)lVar5 >> 0x20);
        lVar3 = (ulonglong)uVar9 * (ulonglong)param_2;
        uVar1 = (uint)((ulonglong)lVar3 >> 0x20);
        uVar7 = (uint)CARRY4((uint)lVar5,(uint)lVar3);
        uVar10 = uVar1 + uVar6;
        lVar3 = (ulonglong)uVar9 * (ulonglong)uVar2 +
                (ulonglong)CONCAT14(CARRY4(uVar1,uVar6) || CARRY4(uVar10,uVar7),uVar10 + uVar7);
        uVar7 = (uint)((ulonglong)lVar3 >> 0x20);
        sVar17 = 9;
        if (-1 < (int)(uVar7 * 2)) {
          sVar17 = 8;
        }
        uVar9 = ((uint)lVar3 >> sVar17) + 1;
        uVar10 = uVar9 << sVar17;
        uVar7 = (uVar7 & 0x7fffffff) + (uint)((0U >> sVar17 & uVar9) != 0);
        if ((uVar9 & 1) != 0) {
          uVar11 = uVar11 << 2 | (param_4 & 0x3fffff) >> 0x14;
          lVar3 = (ulonglong)(param_4 << 0xc) * (ulonglong)uVar10;
          uVar9 = (uint)((ulonglong)lVar3 >> 0x20);
          if (lVar3 != 0) {
            uVar9 = uVar9 | 1;
          }
          lVar3 = (ulonglong)(param_4 << 0xc) * (ulonglong)uVar7 + (ulonglong)uVar9;
          uVar16 = (uint)lVar3;
          uVar15 = (uint)((ulonglong)lVar3 >> 0x20);
          lVar3 = (ulonglong)uVar11 * (ulonglong)uVar10;
          uVar4 = (uint)lVar3;
          uVar6 = (uint)((ulonglong)lVar3 >> 0x20);
          uVar9 = (uint)CARRY4(uVar16,uVar4);
          uVar1 = uVar6 + uVar15;
          lVar3 = (ulonglong)uVar11 * (ulonglong)uVar7 +
                  (ulonglong)CONCAT14(CARRY4(uVar6,uVar15) || CARRY4(uVar1,uVar9),uVar1 + uVar9);
          uVar11 = (uint)lVar3 | (uint)(uVar16 + uVar4 != 0);
          if (((int)((int)((ulonglong)lVar3 >> 0x20) + uVar7 + (uint)CARRY4(uVar11,uVar10)) <
               (int)uVar2) || (-1 < (int)(param_2 - (uVar11 + uVar10)))) {
            sVar17 = 10;
            if (-1 < (int)(uVar7 * 2)) {
              sVar17 = 9;
            }
            uVar11 = (uVar10 >> sVar17) + 1;
            uVar7 = (uVar7 & 0x7fffffff) + (uint)((0U >> sVar17 & uVar11) != 0);
            uVar10 = uVar11 << sVar17;
          }
        }
      }
      iVar13 = (uVar12 - uVar8) + 0x3fe;
      if (0 < iVar13) {
        if (iVar13 < 0x7ff) {
          return CONCAT44((uVar7 & 0x1fffffff) >> 9 | iVar13 * 0x100000 | uVar14,
                          uVar10 >> 9 | uVar7 << 0x17);
        }
        return (ulonglong)(uVar14 | 0x7ff00000) << 0x20;
      }
      return (ulonglong)uVar14 << 0x20;
    }
  }
  if (param_4 != 0 || (param_3 & 0xfffff) != 0) {
    return -1;
  }
LAB_000f76b8:
  return (ulonglong)uVar14 << 0x20;
}

/* @k10d normalize_double_precision @ 0x000f74c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Normalizes a 64-bit IEEE 754 double-precision floating-point value.
 * summary:
 *   The function takes four 32-bit parameters representing the high and low 32-bit halves
 *   of a double-precision floating-point number. It handles special cases like zero,
 *   infinity, and NaN, then performs exponent normalization by shifting the mantissa and
 *   adjusting the exponent field. The logic includes handling subnormal numbers and
 *   rounding, which are characteristic of floating-point normalization routines.
 * @end */
ulonglong __attribute__((noinline, noipa)) normalize_double_precision(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  
  uVar1 = param_1 * 2;
  uVar4 = param_3 * 2;
  uVar2 = uVar1;
  uVar5 = param_3;
  uVar7 = param_4;
  if ((uVar4 <= uVar1) && ((uVar1 + param_3 * -2 != 0 || (param_4 <= param_2)))) {
    uVar2 = uVar4;
    uVar4 = uVar1;
    uVar5 = param_1;
    uVar7 = param_2;
    param_1 = param_3;
    param_2 = param_4;
  }
  uVar4 = uVar4 >> 0x15;
  if (uVar4 == 0) {
    return (ulonglong)(uVar5 & param_1 & 0x80000000) << 0x20;
  }
  uVar2 = uVar2 >> 0x15;
  if (uVar4 == 0x7ff) {
    if (((uVar5 & 0xfffff) != 0 || uVar7 != 0) ||
       ((uVar2 == 0x7ff &&
        (((param_1 & 0xfffff) != 0 || param_2 != 0 || ((int)(param_1 ^ uVar5) < 0)))))) {
      return CONCAT44(uVar5,uVar7) | 0x8000000000000;
    }
LAB_000f74b2:
    return CONCAT44(uVar5,uVar7);
  }
  if (uVar2 == 0) goto LAB_000f74b2;
  uVar6 = uVar7 * 0x800;
  uVar1 = uVar5 << 0xb | uVar7 >> 0x15 | 0x80000000;
  uVar9 = param_2 << 0xb;
  uVar8 = param_1 << 0xb | param_2 >> 0x15 | 0x80000000;
  uVar2 = uVar4 - uVar2;
  if ((int)uVar2 < 2) {
    if (uVar2 == 1) {
      uVar9 = (param_2 & 0x1fffff) << 10 | (param_2 >> 0x15) << 0x1f;
      uVar8 = uVar8 >> 1;
    }
    if (-1 < (int)(uVar5 ^ param_1)) goto LAB_000f754c;
    uVar7 = uVar6 - uVar9;
    uVar2 = (uVar1 - uVar8) - (uint)(uVar6 < uVar9);
    if ((int)uVar2 < 0) goto LAB_000f7556;
    iVar3 = 0;
    uVar1 = uVar7;
    if (uVar2 == 0) {
      uVar9 = 0;
      uVar4 = uVar4 - 0x20;
      uVar8 = 0;
      uVar2 = uVar7;
      uVar1 = uVar9;
      if (uVar7 == 0) goto LAB_000f75b0;
    }
    if (uVar2 < 0x10000) {
      uVar2 = uVar2 << 0x10;
      iVar3 = 0x10;
    }
    if (uVar2 < 0x1000000) {
      uVar2 = uVar2 << 8;
      iVar3 = iVar3 + 8;
    }
    if (uVar2 < 0x10000000) {
      uVar2 = uVar2 << 4;
      iVar3 = iVar3 + 4;
    }
    if (uVar2 < 0x40000000) {
      uVar2 = uVar2 << 2;
      iVar3 = iVar3 + 2;
    }
    uVar7 = iVar3 + 1;
    uVar4 = uVar4 - uVar7;
    uVar8 = (uVar2 & 0x3fffffff) >> 10;
    uVar9 = uVar1;
    if (uVar7 != 0xb) {
      if (uVar7 < 0xc) {
        uVar9 = uVar1 >> (0xb - uVar7 & 0x1f) | uVar2 << 0x16;
      }
      else {
        uVar9 = uVar1 << ((byte)(iVar3 + -10) & 0xf);
        uVar8 = uVar8 | uVar1 >> (0x20U - (iVar3 + -10) & 0x1f);
      }
    }
  }
  else {
    iVar3 = 0x20 - uVar2;
    if (iVar3 < 0) {
      uVar2 = uVar2 - 0x20;
      if ((int)(0x16 - uVar2) < 0) {
        return CONCAT44(uVar5,uVar7 & 0x1fffff | (uVar7 >> 0x15) << 0x15);
      }
      iVar3 = uVar8 << ((signed char)(0x16 - uVar2) + 10U & 0xf);
      uVar10 = uVar8 >> (uVar2 & 0x1f);
      uVar8 = 0;
      if (uVar9 != 0 || iVar3 != 0) goto LAB_000f753c;
    }
    else {
      if (iVar3 == 0) {
        uVar10 = uVar8;
        uVar8 = 0;
      }
      else {
        uVar10 = uVar9 >> (uVar2 & 0x1f) | uVar8 << ((byte)iVar3 & 0xf);
        uVar8 = uVar8 >> (uVar2 & 0x1f);
        uVar9 = uVar9 << ((byte)iVar3 & 0xf);
      }
      if (uVar9 != 0) {
LAB_000f753c:
        uVar10 = uVar10 | uVar2;
      }
    }
    uVar9 = uVar10;
    if ((int)(uVar5 ^ param_1) < 0) {
      uVar7 = uVar6 - uVar10;
      uVar2 = (uVar1 - uVar8) - (uint)(uVar6 < uVar10);
      if ((int)uVar2 < 0) goto LAB_000f7556;
      uVar4 = uVar4 - 1;
      uVar2 = uVar2 * 4 | uVar7 >> 0x1e;
      uVar7 = uVar7 * 4;
    }
    else {
LAB_000f754c:
      uVar7 = uVar6 + uVar9;
      uVar9 = (uint)CARRY4(uVar6,uVar9);
      uVar6 = uVar1 + uVar8;
      uVar2 = uVar6 + uVar9;
      uVar4 = uVar4 + (CARRY4(uVar1,uVar8) || CARRY4(uVar6,uVar9));
      if (!CARRY4(uVar1,uVar8) && !CARRY4(uVar6,uVar9)) {
LAB_000f7556:
        uVar2 = uVar2 << 1 | uVar7 >> 0x1f;
        uVar7 = uVar7 << 1;
      }
    }
    uVar8 = uVar2 >> 0xc;
    uVar9 = uVar7 >> 0xc | uVar2 << 0x14;
    if ((uVar7 & 0x800) != 0) {
      uVar2 = (uint)((uVar7 & 0x7ff) == 0 && (uVar7 >> 0xc & 1) != 0);
      uVar8 = uVar8 + CARRY4(uVar9,uVar2);
      uVar9 = uVar9 + uVar2;
    }
  }
  uVar8 = uVar8 + uVar4 * 0x100000;
  if (((int)uVar8 < 0) || ((uVar8 & 0x7ff00000) == 0)) {
    return (ulonglong)(uVar5 & 0x80000000) << 0x20;
  }
  if ((uVar8 & 0x7ff00000) == 0x7ff00000) {
    return (ulonglong)(uVar5 & 0x80000000 | 0x7ff00000) << 0x20;
  }
  uVar8 = uVar8 | uVar5 & 0x80000000;
LAB_000f75b0:
  return CONCAT44(uVar8,uVar9);
}

/* @k10d float32_subtract @ 0x000f7b48
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Performs IEEE 754 single-precision floating-point subtraction of param_2 from param_1.
 * summary:
 *   The function implements the full IEEE 754 binary32 subtraction algorithm, handling
 *   special cases like NaN, infinity, and zero. It normalizes the result by computing the
 *   exponent difference, aligning the mantissas, and performing the subtraction with proper
 *   rounding. The result is returned as a 64-bit value where the upper 32 bits contain the
 *   float result and the lower 32 bits contain the fractional part of the normalized
 *   mantissa.
 * @end */
ulonglong __attribute__((noinline, noipa)) float32_subtract(uint param_1,uint param_2)

{
  longlong lVar1;
  uint uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar8;
  bool bVar9;
  uint uVar7;
  
  uVar2 = param_1 & 0x7f800000;
  if (uVar2 == 0) {
    if ((param_2 & 0x7f800000) != 0x7f800000) {
code_r0x000f7b2c:
      return CONCAT44(param_1 ^ param_2,param_2) & 0x80000000ffffffff;
    }
  }
  else {
    if (uVar2 == 0x7f800000) {
      if (((param_1 & 0x7fffff) != 0) || ((param_2 & 0x7f800000) == 0)) goto LAB_000f7b3a;
      if ((param_2 & 0x7f800000) != 0x7f800000) goto LAB_000f7b40;
    }
    else {
      uVar4 = param_2 & 0x7f800000;
      if (uVar4 == 0) goto code_r0x000f7b2c;
      if (uVar4 != 0x7f800000) {
        iVar3 = uVar2 + uVar4 + -0x3f800000;
        uVar5 = param_1 ^ param_2;
        uVar8 = param_2 << 8 | 0x80000000;
        lVar1 = (ulonglong)uVar8 * (ulonglong)(param_1 << 9);
        uVar7 = (uint)((ulonglong)lVar1 >> 0x20);
        if (lVar1 != 0) {
          uVar7 = uVar7 | 1;
        }
        uVar6 = uVar7 + uVar8;
        if (CARRY4(uVar7,uVar8)) {
          iVar3 = uVar2 + uVar4 + -0x3f000000;
        }
        else {
          uVar6 = uVar6 * 2;
        }
        bVar9 = (uVar6 & 0x100) != 0;
        uVar8 = uVar6 >> 9;
        uVar2 = uVar6 & 0xff;
        if (((uVar6 & 0xff) == 0) && (uVar2 = uVar8, bVar9)) {
          bVar9 = (uVar8 & 1) != 0;
          uVar2 = uVar6 >> 10;
        }
        uVar8 = uVar8 + iVar3 + (uint)bVar9;
        if ((uVar8 < 0x7f800000) && ((uVar8 & 0x7f800000) != 0)) {
          return CONCAT44(uVar8 | uVar5 & 0x80000000,uVar2);
        }
        if (0x3f7fffff < uVar4) {
          return CONCAT44(uVar5,uVar2) & 0x80000000ffffffff | 0x7f80000000000000;
        }
        return CONCAT44(uVar5,uVar2) & 0x80000000ffffffff;
      }
    }
    if ((param_2 & 0x7fffff) == 0) {
LAB_000f7b40:
      return CONCAT44(param_1 ^ param_2,param_2) & 0x80000000ffffffff | 0x7f80000000000000;
    }
  }
LAB_000f7b3a:
  return CONCAT44(0xffffffff,param_2);
}

/* @k10d multiply_two_floats_000f7a44 @ 0x000f7a44
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Performs IEEE 754 double-precision multiplication of two 64-bit floating-point ae_values.
 * summary:
 *   The function takes four 32-bit parameters representing the high and low 32-bit halves
 *   of two double-precision floating-point numbers (param_1/param_2 and param_3/param_4).
 *   It handles special cases for zero, infinity, and NaN, and performs the core
 *   multiplication by shifting exponents, multiplying mantissas, and normalizing the
 *   result. The return value is a 64-bit double-precision floating-point number.
 * @end */
longlong __attribute__((noinline, noipa)) multiply_doubles_compact(uint param_1,uint param_2,uint param_3,uint param_4)

{
  uint uVar1;
  uint uVar2;
  longlong lVar3;
  ulonglong uVar4;
  ulonglong uVar5;
  ulonglong uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  uint uVar10;
  uint uVar11;
  bool bVar12;
  
  uVar11 = (param_1 ^ param_3) & 0x80000000;
  uVar7 = (param_1 & 0x7fffffff) >> 0x14;
  if (uVar7 == 0) {
    if ((int)(param_3 << 1) >> 0x15 != -1) {
LAB_000f7a00:
      return (ulonglong)uVar11 << 0x20;
    }
  }
  else {
    if (uVar7 == 0x7ff) {
      if (param_2 != 0 || (param_1 & 0xfffff) != 0) {
        return -1;
      }
      iVar9 = (int)(param_3 << 1) >> 0x15;
      if (iVar9 == 0) {
        return -1;
      }
      if (iVar9 != -1) {
        return CONCAT44(param_1 & 0x7fffffff | uVar11,param_2);
      }
    }
    else {
      uVar10 = (param_3 & 0x7fffffff) >> 0x14;
      if (uVar10 == 0) goto LAB_000f7a00;
      if (uVar10 != 0x7ff) {
        uVar1 = (param_1 << 0xb | 0x80000000) >> 5 | param_2 >> 0x1a;
        uVar2 = (param_3 << 0xb | 0x80000000) >> 5 | param_4 >> 0x1a;
        lVar3 = (ulonglong)(param_4 << 6) * (ulonglong)(param_2 << 6);
        uVar8 = (uint)((ulonglong)lVar3 >> 0x20);
        if (lVar3 != 0) {
          uVar8 = uVar8 | 1;
        }
        uVar4 = (ulonglong)(param_4 << 6) * (ulonglong)uVar1 + (ulonglong)uVar8 +
                (ulonglong)uVar2 * (ulonglong)(param_2 << 6);
        uVar5 = (ulonglong)uVar2 * (ulonglong)uVar1 + (uVar4 >> 0x20);
        if (uVar5 < 0x20000000000000) {
          uVar6 = uVar5 ^ 0x10000000000000;
          bVar12 = false;
        }
        else {
          uVar6 = uVar5 >> 1;
          bVar12 = false;
          if ((uVar5 & 1) != 0) {
            uVar1 = (uint)((int)uVar4 != 0 || ((uint)uVar5 >> 1 & 1) != 0);
            bVar12 = CARRY4((uint)uVar6,uVar1);
            uVar6 = CONCAT44((int)(uVar6 >> 0x20),(uint)uVar6 + uVar1);
          }
        }
        uVar7 = (int)(uVar6 >> 0x20) + (uVar7 + uVar10 + -0x3ff) * 0x100000 + (uint)bVar12;
        if (((int)(uVar7 + 0x80100000) < 0) && ((uVar7 & 0x7ff00000) != 0)) {
          return CONCAT44(uVar7 | uVar11,(int)uVar6);
        }
        if (0x3fe < uVar10) {
          return (ulonglong)(uVar11 | 0x7ff00000) << 0x20;
        }
        return (ulonglong)uVar11 << 0x20;
      }
    }
    if (param_4 == 0 && (param_3 & 0xfffff) == 0) {
      return (ulonglong)(uVar11 | 0x7ff00000) << 0x20;
    }
  }
  return -1;
}
