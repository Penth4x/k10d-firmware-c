/* shutter_mirror_ops_5.c - Companion Shutter/Mirror Part 5 (0xce45c..0xceb96)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d update_sign_flag_and_dispatch @ 0x000ce45c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Normalizes a signed value, sets a status flag based on its sign, and calls two dispatch
 *   routines.
 * summary:
 *   The function checks the sign of _DAT_0003cc6a, negates it if negative and sets bit 3 of
 *   DAT_0003ce02, or sets bit 2 if positive. It then calls compute_state_offset_value and
 *   sm_dispatch_state_machine_2(0). Depending on bits in DAT_0003ce04, it either waits
 *   for a condition and calls negate_value_if_flag_set, or computes a difference and calls
 *   adjust_value_if_flag_set.
 * @end */
void __attribute__((noinline, noipa)) sm_update_sign_flag_and_dispatch(void)

{
  short sVar1;
  
  if (IO16(0x3cc6a) < 0) {
    IO16(0x3cc6a) = -IO16(0x3cc6a);
    BITS8(0x3ce02).b3 = 1;
  }
  else {
    BITS8(0x3ce02).b2 = 1;
  }
  sm_compute_state_offset_value();
  sm_dispatch_state_machine_2(0);
  if (((IO8(0x3ce04) & 0x80) == 0) && ((IO8(0x3ce04) & 8) == 0)) {
    do {
    } while ((IO8(0x3ce01) & 7) != 0);
    IO16(0x3ce40) = IO16(0x5a);
    IO16(0x3ce40) = IO16(0x3ce40) ^ 0xffff;
    negate_value_if_flag_set();
  }
  else {
    sVar1 = IO16(0x5a);
    IO16(0x3ce40) = IO16(0x3cc6a) - sVar1;
    adjust_value_if_flag_set();
  }
  return;
}


/* @k10d FUN_000ce4da @ 0x000ce4da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_check_status_and_reset_state(void)

{
  byte bVar1;
  
  if (((IO8(0x3c21f) ^ 0xff) & 1) == 0) {
    BITS8(0x3ce02).b2 = 0;
  }
  else {
    BITS8(0x3ce02).b2 = 1;
  }
  if (IO16(0x3ce40) == 0xff) {
    sm_clear_bit1_of_dat_0003ce01();
  }
  else {
    BITS8(0x3ce06).b3 = 1;
    sm_reset_two_word_state();
  }
  if ((BITS8(0x3c128).b6 == 0)) {
    if ((IO8(0x3ce01) & 7) != 0) {
      bVar1 = IO8(0x1);
      while (((bVar1 & 1) != 0 && ((IO8(0x3ce01) & 7) != 0))) {
        bVar1 = IO8(0x1);
      }
    }
  }
  else {
    do {
      check_and_update_byte_flag();
      check_status_and_return_code();
      if ((IO8(0x3ce01) & 7) == 0) break;
      bVar1 = IO8(0x1);
    } while ((bVar1 & 1) != 0);
  }
  if (-1 < IO16(0x3ce40)) {
    sm_reset_state_flags_and_call_initializers();
  }
  return;
}


/* @k10d call_single_function_with_global @ 0x000ce572
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls af_safox_set_3c180_b3 passing the global DAT_0003ce40 as its sole argument.
 * summary:
 *   This function is a one-line wrapper that invokes af_safox_set_3c180_b3 with the value of
 *   DAT_0003ce40. No other operations, side effects, or state changes are visible in the
 *   pseudocode. The role of the callee and the global is unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_call_single_function_with_global(void)

{
  af_safox_set_3c180_b3(IO16(0x3ce40));
  return;
}


/* @k10d initialize_state_and_call_routines @ 0x000ce584
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets several global variables to specific ae_values and invokes two other functions.
 * summary:
 *   The function sets DAT_000000ea, DAT_000000e8, DAT_000000ec, and DAT_000000db to 0, 0,
 *   3, and 0xf respectively. It clears the lower two bits of DAT_00000401. It then calls
 *   FUN_000cdaa4, sets bit 6 of DAT_0003ce09, and finally calls
 *   clear_and_set_status_flags_000cb73c with DAT_0003ce40 as an argument.
 * @end */
void __attribute__((noinline, noipa)) sm_initialize_state_and_call_routines(void)

{
  byte bVar1;
  
  IO16(0xea) = 32000;
  IO16(0xe8) = 0x100;
  IO16(0xec) = 3;
  IO8(0xdb) = 0xf;
  BITS8(0x401).b0 = 0;
  bVar1 = IO8(0x401);
  IO8(0x401) = bVar1 & 0xfd;
  sm_dispatch_transition_and_clear_fields();
  BITS8(0x3ce09).b6 = 1;
  sm_clear_and_set_status_flags(IO16(0x3ce40));
  return;
}


/* @k10d conditional_call_two_routines @ 0x000ce5ca
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls lens_set_6_b6_1 if bit 4 of DAT_0003f285 is set, then
 *   always calls poll_status_and_set_flags.
 * summary:
 *   The function checks bit 4 (0x10) of the global DAT_0003f285. If set, it invokes
 *   lens_set_6_b6_1. It then unconditionally invokes
 *   poll_status_and_set_flags. No other side effects or data manipulations are visible in
 *   the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) sm_conditional_call_two_routines(void)

{
  if ((BITS8(0x3f285).b4 != 0)) {
    lens_set_6_b6_1();
  }
  poll_status_and_set_flags();
  return;
}


/* @k10d FUN_000ce5e4 @ 0x000ce5e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_accumulate_offset_and_write_cc2a(void)

{
  compute_clamped_scaled_value();
  af_safox_write_3cc70();
  af_safox_write_3cc2a();
  accumulate_signed_offset();
  return;
}


/* @k10d FUN_000ce602 @ 0x000ce602
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_write_state_to_cc100_and_cc117(void)

{
  af_safox_write_3c100();
  af_safox_write_3c117();
  return;
}


/* @k10d FUN_000ce614 @ 0x000ce614
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_compute_state_index_and_dispatch(void)

{
  compute_state_index_value();
  return;
}


/* @k10d empty_stub_000ce620 @ 0x000ce620
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is a no-op placeholder.
 * @end */
void __attribute__((noinline, noipa)) sm_empty_stub(void)

{
  return;
}


/* @k10d dispatch_on_bit_flag @ 0x000ce622
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects one of two data pointers and a count based on a bit in DAT_0003c022, then calls
 *   zero_memory_bytes.
 * summary:
 *   Checks bit 0 of DAT_0003c022. If clear, passes 9 and &DAT_0003ce00 to
 *   zero_memory_bytes; otherwise passes 6 and &DAT_0003ce03. No other side effects are
 *   visible in this function.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_on_bit_flag(void)

{
  undefined4 uVar1;
  volatile undefined1 *puVar2;
  
  if ((BITS8(0x3c022).b0 == 0)) {
    uVar1 = 9;
    puVar2 = (volatile undefined1 *)(&DAT_0003ce00);
  }
  else {
    uVar1 = 6;
    puVar2 = (volatile undefined1 *)(&DAT_0003ce03);
  }
  sm_zero_memory_bytes(uVar1,puVar2);
  return;
}


/* @k10d zero_memory_bytes @ 0x000ce640
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes zero to param_1 consecutive bytes starting at param_2.
 * summary:
 *   A simple loop that stores 0 into each byte of the buffer pointed to by param_2,
 *   decrementing param_1 until it reaches zero. No callees are invoked and no other side
 *   effects are visible. The function is called from two other routines, likely to clear a
 *   buffer or structure before use.
 * @end */
void __attribute__((noinline, noipa)) sm_zero_memory_bytes(int param_1,volatile uint8_t *param_2)

{
  do {
    *param_2 = 0;
    param_1 = param_1 + -1;
    param_2 = param_2 + 1;
  } while (param_1 != 0);
  return;
}


/* @k10d zero_fill_two_byte_array @ 0x000ce650
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes zero to a sequence of 16-bit memory locations for a given count.
 * summary:
 *   The function iterates param_1 times, writing 0 to the memory location pointed to by
 *   param_2 and incrementing the pointer by 2 bytes each iteration. It performs a simple
 *   memset-like operation for 16-bit elements. No other side effects or callees are
 *   present.
 * @end */
void __attribute__((noinline, noipa)) sm_zero_fill_two_byte_array(int param_1,volatile uint16_t *param_2)

{
  do {
    *param_2 = 0;
    param_1 = param_1 + -1;
    param_2 = param_2 + 1;
  } while (param_1 != 0);
  return;
}


/* @k10d clamp_product_to_16bit_000ce660 @ 0x000ce660
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Multiplies two parameters, scales the result by a global constant, and clamps it to
 *   0xffff.
 * summary:
 *   The function calls unsigned_divide with the product of param_1 and param_2 and the
 *   global _DAT_0003ce34. It then multiplies the returned value by _DAT_0003ce3a, shifts
 *   right by 8 bits, and clamps the result to a maximum of 0xffff. The specific meaning of
 *   the globals and the callee is not determinable from the provided context.
 * @end */
uint __attribute__((noinline, noipa)) sm_clamp_product_to_16bit(int param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = unsigned_divide(param_1 * param_2,IO16(0x3ce34));
  uVar2 = iVar1 * (uint)IO16(0x3ce3a) >> 8;
  if (0xffff < uVar2) {
    uVar2 = 0xffff;
  }
  return uVar2;
}


/* @k10d clamp_product_to_16bit_000ce692 @ 0x000ce692
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Multiplies two integers, right-shifts by 8, and clamps the result to 0xffff.
 * summary:
 *   Computes (param_1 * param_2) >> 8 and returns the value capped at 0xffff. No callees
 *   are invoked. The 8-bit right shift suggests a fixed-point scaling or normalization
 *   operation, but the specific domain is not determinable from the code alone.
 * @end */
uint __attribute__((noinline, noipa)) sm_clamp_product_to_16bit_1(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = (uint)(param_1 * param_2) >> 8;
  if (0xffff < uVar1) {
    uVar1 = 0xffff;
  }
  return uVar1;
}


/* @k10d clamp_shifted_value_to_16_bits @ 0x000ce6a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Shifts input left by 8 bits, calls a helper, and clamps the result to 0xffff.
 * summary:
 *   The function takes param_1, left-shifts it by 8 bits, and passes the result to
 *   unsigned_divide. The return value from that callee is then clamped to a maximum of
 *   0xffff (65535) before being returned. The role of unsigned_divide is unknown, so the
 *   specific domain meaning of this operation cannot be determined.
 * @end */
uint __attribute__((noinline, noipa)) sm_clamp_shifted_value_to_16_bits(int param_1)

{
  uint uVar1;
  
  uVar1 = unsigned_divide(param_1 << 8, __frv_reg_unset(5));
  if (0xffff < uVar1) {
    uVar1 = 0xffff;
  }
  return uVar1;
}


/* @k10d copy_two_record_blocks @ 0x000ce6c4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Copes two 6-byte records from a source buffer to a destination buffer and updates
 *   pointer offsets.
 * summary:
 *   The function checks a flag in DAT_0003f282 and a pointer in _DAT_0003ce42. If valid, it
 *   iterates twice, copying 6 bytes (three undefined2 ae_values) from a source address derived
 *   from a table at 0x3ce44 to a destination address derived from _DAT_0003ce42. It then
 *   updates _DAT_0003ce42 to point past the copied data and writes ae_values from
 *   _DAT_0003ce34 and _DAT_0003ce60 into the destination buffer. Finally, it clears
 *   _DAT_0003ce50.
 * @end */
void __attribute__((noinline, noipa)) sm_copy_two_record_blocks(void)

{
  undefined2 *puVar1;
  undefined2 *puVar2;
  int iVar3;
  int iVar4;
  
  if (((BITS8(0x3f282).b5 != 0)) && (IO16(0x3ce42) != 0)) {
    if ((undefined2 *)(IO16(0x3ce42) | 0x30000) < (undefined2 *)0x3fc00) {
      iVar4 = 2;
      iVar3 = 0;
      puVar1 = (undefined2 *)(IO16(0x3ce42) | 0x30000);
      do {
        puVar2 = puVar1;
        *puVar2 = *(undefined2 *)(*(ushort *)(iVar3 + 0x3ce44) | 0x30000);
        puVar2[1] = *(undefined2 *)(*(ushort *)(iVar3 + 0x3ce46) | 0x30000);
        puVar2[2] = *(undefined2 *)(*(ushort *)(iVar3 + 0x3ce48) | 0x30000);
        iVar3 = iVar3 + 6;
        iVar4 = iVar4 + -1;
        puVar1 = puVar2 + 3;
      } while (0 < iVar4);
      puVar2[3] = IO16(0x3ce34);
      IO16(0x3ce42) = (short)((uint32_t)puVar2 + 10);
      puVar2[4] = IO16(0x3ce60);
      if (IO16(0x3ce50) != 0) {
        puVar2[-4] = (IO16(0x3ce60) + IO16(0x3ce50)) - IO16(0x3ce52);
      }
    }
    IO16(0x3ce50) = 0;
  }
  return;
}


/* @k10d check_and_update_flag_bits @ 0x000ce780
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks bits 0 and 2 of DAT_0003c330 to conditionally clear or set bit 6 of DAT_0003c06e
 *   and returns a boolean status.
 * summary:
 *   The function reads DAT_0003c330 and tests if both bit 0 and bit 2 are clear. If so, it
 *   clears bit 6 (0x40) of DAT_0003c06e and returns 0 if DAT_00000001 is 0, otherwise 1. If
 *   either bit is set, it sets bit 6 of DAT_0003c06e and returns 0. No callees are invoked.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_and_update_flag_bits(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  if (((BITS8(0x3c330).b0 == 0)) && ((BITS8(0x3c330).b2 == 0))) {
    BITS8(0x3c06e).b6 = 0;
    bVar1 = IO8(0x1);
    if ((bVar1 & 1) == 0) {
      uVar2 = 0;
    }
  }
  else {
    uVar2 = 0;
    BITS8(0x3c06e).b6 = 1;
  }
  return uVar2;
}


/* @k10d check_two_flag_bits_000ce7a6 @ 0x000ce7a6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if bit 1 of DAT_00000001 is clear or bit 1 of DAT_0003c330 is set, else 0.
 * summary:
 *   Reads two global byte-sized ae_values and tests bit 1 of each. The result is 1 when the
 *   first bit is 0 or the second bit is 1, otherwise 0. No callees or side effects are
 *   visible.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_two_flag_bits(void)

{
  byte bVar1;
  undefined4 uVar2;
  
  uVar2 = 1;
  bVar1 = IO8(0x1);
  if (((bVar1 & 2) == 0) || ((BITS8(0x3c330).b1 != 0))) {
    uVar2 = 0;
  }
  return uVar2;
}


/* @k10d clear_flag_and_call_handler_000ce7bc @ 0x000ce7bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears three adjacent globals and calls FUN_000d5fe6 when a specific combination of
 *   flag bits is met.
 * summary:
 *   Checks a complex condition involving bits in DAT_0003c066, DAT_0003c395, DAT_0003c022,
 *   and the ae_values of _DAT_0003ce84/_DAT_0003ce86. If the condition is true, it zeroes
 *   _DAT_0003ce82, _DAT_0003ce84, and _DAT_0003ce86, then invokes FUN_000d5fe6. The role of
 *   the globals and the callee is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flag_and_call_handler(void)

{
  if (((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) &&
     (((BITS8(0x3c022).b0 == 0) || ((IO16(0x3ce86) == 0 && (IO16(0x3ce84) != 0)))))) {
    IO16(0x3ce82) = 0;
    IO16(0x3ce84) = 0;
    IO16(0x3ce86) = 0;
    cc_toggle_bit_and_dispatch_b();
  }
  return;
}


/* @k10d build_status_word_from_flags @ 0x000ce808
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Constructs a 16-bit status word in _DAT_0003ce86 by combining bits from several flag
 *   registers.
 * summary:
 *   The function reads a base value from _DAT_0003ce6a and modifies it based on the value
 *   of DAT_0003cc6e (clearing or setting bit 15) and specific bits in DAT_0003cb80 and
 *   DAT_0003cbd4 (setting bits 14, 13, and 12). It also updates the upper nibble of
 *   DAT_0003ce82 based on DAT_0003cf0f and DAT_0003ce01. No MMIO writes or external calls
 *   are observed.
 * @end */
void __attribute__((noinline, noipa)) sm_build_status_word_from_flags(void)

{
  byte bVar1;
  
  IO16(0x3ce86) = IO16(0x3ce6a);
  if (IO8(0x3cc6e) != 0) {
    if (IO8(0x3cc6e) < 10) {
      IO16(0x3ce86) = IO16(0x3ce6a) & 0x7fff;
    }
    else {
      IO16(0x3ce86) = IO16(0x3ce6a) | 0x8000;
    }
    if ((BITS8(0x3cb80).b3 == 0)) {
      IO16(0x3ce86) = IO16(0x3ce86) & 0xbfff;
    }
    else {
      IO16(0x3ce86) = IO16(0x3ce86) | 0x4000;
    }
    if ((BITS8(0x3cb80).b1 == 0)) {
      IO16(0x3ce86) = IO16(0x3ce86) & 0xdfff;
    }
    else {
      IO16(0x3ce86) = IO16(0x3ce86) | 0x2000;
    }
    if ((BITS8(0x3cbd4).b7 == 0)) {
      IO16(0x3ce86) = IO16(0x3ce86) & 0xefff;
    }
    else {
      IO16(0x3ce86) = IO16(0x3ce86) | 0x1000;
    }
    bVar1 = (IO8(0x3cf0f) & 7) << 4;
    if ((BITS8(0x3ce01).b6 == 0)) {
      IO8(0x3ce82) = bVar1 | IO8(0x3ce82) & 0xf;
    }
    else {
      IO8(0x3ce82) = bVar1 | IO8(0x3ce82) & 0x8f | 0x80;
    }
  }
  return;
}


/* @k10d check_and_clear_state_flags_000ce88c @ 0x000ce88c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates specific bit patterns in global state variables and conditionally clears
 *   flags while calling helper functions.
 * summary:
 *   The function checks if bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of
 *   DAT_0003c395 is clear. If these conditions are met, it synchronizes _DAT_0003ce84 with
 *   _DAT_0003ce86 and calls FUN_000d5fe6 if they differ or if bit 1 of DAT_0003c391 is set.
 *   It then checks if bit 0 of DAT_0003c330 is set and bit 0 of DAT_0003c008 is clear; if
 *   so, it clears bit 0 of DAT_0003c330, clears bit 6 of DAT_0003c06e, and calls
 *   call_subroutine_with_0x40 and call_subroutine_with_0x78.
 * @end */
void __attribute__((noinline, noipa)) sm_check_and_clear_state_flags(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    if ((IO16(0x3ce84) != IO16(0x3ce86)) || ((BITS8(0x3c391).b1 != 0))) {
      IO16(0x3ce84) = IO16(0x3ce86);
      cc_toggle_bit_and_dispatch_b();
    }
    if (((IO8(0x3c330) & 1) != 0) && ((BITS8(0x3c008).b0 == 0))) {
      IO8(0x3c330) = IO8(0x3c330) & 0xfe;
      BITS8(0x3c06e).b6 = 0;
      cc_call_subroutine_with_0x40();
      cc_call_subroutine_with_0x78();
    }
  }
  return;
}


/* @k10d check_and_clear_flag_bit_000ce8ee @ 0x000ce8ee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks a combination of bits in two global variables and clears bit 2 of the second if
 *   conditions are met.
 * summary:
 *   The function evaluates a complex boolean condition involving bits 0 and 1 of
 *   DAT_0003c066, bit 5 of DAT_0003c395, and bit 2 of DAT_0003c067. If the condition is
 *   true, it calls cc_dispatch_camera_state_machine and then clears bit 2 of DAT_0003c067. The specific roles
 *   of the global variables and the callee are unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_check_and_clear_flag_bit(void)

{
  if (((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) &&
     ((BITS8(0x3c067).b2 != 0))) {
    cc_dispatch_camera_state_machine();
    IO8(0x3c067) = IO8(0x3c067) & 0xfb;
  }
  return;
}


/* @k10d compute_clamped_offset_value_000ce91c @ 0x000ce91c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a signed 8-bit value from two pointer differences and a state flag, clamping
 *   the result to [-128, 127].
 * summary:
 *   The function calculates a difference between two globals (_DAT_0003f24e and
 *   _DAT_0003cd78), adjusting the sign based on DAT_0003f1b2. It calls unsigned_divide with
 *   a shifted difference and a parameter derived from DAT_0003f1b3/b4/b5. The final result
 *   is clamped to the signed 8-bit range, stored in DAT_0003ce88, and returned.
 * @end */
uint sm_compute_clamped_offset_value_1(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  iVar3 = 0;
  if (IO8(0x3f1b2) == 0) {
    iVar1 = (uint)IO16(0x3f24e) - (uint)IO16(0x3cd78);
    uVar2 = 0x2a;
  }
  else {
    uVar2 = 1;
    iVar1 = (uint)IO16(0x3cd78) - (uint)IO16(0x3f24e);
  }
  if (iVar1 < 0) {
    iVar1 = (int)(short)-(short)iVar1;
    if (IO8(0x3f1b2) != 0) {
      uVar2 = (uint)IO8(0x3f1b3);
      iVar3 = (int)(short)(uVar2 * 3 >> 1);
      if (iVar3 < iVar1) {
        iVar1 = iVar1 - iVar3;
        uVar2 = (uint)IO8(0x3f1b2);
        iVar3 = 0;
      }
      else {
        iVar3 = 0x19;
      }
    }
    iVar1 = unsigned_divide(iVar1 << 4,uVar2);
    uVar2 = iVar3 - iVar1;
    if ((int)uVar2 < -0x80) {
      uVar2 = 0x80;
    }
  }
  else {
    if (IO8(0x3f1b2) != 0) {
      uVar2 = (uint)IO8(0x3f1b4);
      if (iVar1 < (short)(ushort)IO8(0x3f1b4)) {
        iVar3 = 0x19;
      }
      else {
        iVar1 = iVar1 - (short)(ushort)IO8(0x3f1b4);
        uVar2 = (uint)IO8(0x3f1b5);
        iVar3 = 0x28;
      }
    }
    iVar1 = unsigned_divide(iVar1 << 4,uVar2);
    uVar2 = iVar3 + iVar1;
    if (0x7f < (int)uVar2) {
      uVar2 = 0x7f;
    }
  }
  IO8(0x3ce88) = (signed char)uVar2;
  return uVar2 & 0xff;
}


/* @k10d compute_signed_offset_value_000ce9ce @ 0x000ce9ce
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a value stored in _DAT_0003ce8a based on the sign and magnitude of
 *   _DAT_0003f24c using two calls to unsigned_divide.
 * summary:
 *   The function branches on whether _DAT_0003f24c is zero, negative, or positive. For non-
 *   zero ae_values, it calls unsigned_divide with constants 2500000 and 4000000, passing the
 *   magnitude of _DAT_0003f24c (with sign adjustment) and an offset of +/-2000. The result
 *   is stored in _DAT_0003ce8a, with sign inversion applied for negative inputs. The final
 *   value is returned.
 * @end */
int __attribute__((noinline, noipa)) sm_compute_signed_offset_value(void)

{
  int iVar1;
  
  if (IO16(0x3f24c) == 0) {
    IO16(0x3ce8a) = 0;
  }
  else if (IO16(0x3f24c) < 1) {
    iVar1 = unsigned_divide(2500000,-(int)IO16(0x3f24c));
    IO16(0x3ce8a) = unsigned_divide(4000000,iVar1 + 2000);
    IO16(0x3ce8a) = -IO16(0x3ce8a);
  }
  else {
    iVar1 = unsigned_divide(2500000,(int)IO16(0x3f24c));
    IO16(0x3ce8a) = unsigned_divide(4000000,iVar1 + -2000);
  }
  return (int)IO16(0x3ce8a);
}


/* @k10d sync_two_state_variables @ 0x000cea50
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a value between two global variables based on a bit-2 flag in a third global.
 * summary:
 *   The function reads three global variables: _DAT_0003ce94, _DAT_0003f24c, and
 *   DAT_0003c4dd. It first ensures _DAT_0003ce94 matches _DAT_0003f24c under certain
 *   conditions. Then, if bit 2 of DAT_0003c4dd is clear, it copies _DAT_0003ce94 into
 *   _DAT_0003f24c; otherwise, it clears _DAT_0003f24c to zero. No callees are invoked, and
 *   no MMIO or RTOS primitives are used.
 * @end */
void __attribute__((noinline, noipa)) sm_sync_two_state_variables(void)

{
  if ((IO16(0x3ce94) == 0) || ((IO16(0x3f24c) != 0 && (IO16(0x3ce94) != IO16(0x3f24c))))) {
    IO16(0x3ce94) = IO16(0x3f24c);
  }
  if ((BITS8(0x3c4dd).b2 == 0)) {
    IO16(0x3f24c) = IO16(0x3ce94);
  }
  else {
    IO16(0x3f24c) = 0;
  }
  return;
}


/* @k10d read_bits_4_to_6_of_dat_0003c037 @ 0x000cea90
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Extracts bits 4-6 from the global variable DAT_0003c037 and returns the 3-bit value.
 * summary:
 *   The function performs a bitwise AND with 0x1f to isolate the lower 5 bits of
 *   DAT_0003c037, then right-shifts by 4 to return bits 4, 5, and 6. It has no callees and
 *   no side effects. The role of DAT_0003c037 is not determinable from the provided
 *   information.
 * @end */
uint __attribute__((noinline, noipa)) sm_read_bits_4_to_6_of_dat_0003c037(void)

{
  return (IO8(0x3c037) & 0x1f) >> 4;
}


/* @k10d dispatch_first_pending_callback @ 0x000cead4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a function pointer table to the stack and invokes the first non-null entry if a
 *   global flag is set.
 * summary:
 *   The function copies 16 bytes from a global pointer array (PTR_FUN_000faebc) to a local
 *   stack buffer. It checks two global flags (DAT_0003c022 and DAT_0003ce00) to
 *   conditionally set bit 0 of DAT_0003ce80. It then calculates the index of the least
 *   significant set bit in _DAT_0003c334 (using a loop to count trailing zeros) and, if the
 *   index is less than 16, calls the function pointer at that index in the local buffer.
 *   Finally, it clears bit 0 of DAT_0003ce80.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_first_pending_callback(void)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  undefined4 auStack_50 [17];
  int iVar5;
  
  iVar5 = 0x40;
  do {
    iVar4 = iVar5 + -4;
    bVar1 = 3 < iVar5;
    *(undefined4 *)((int)auStack_50 + iVar5) = *(undefined4 *)((int)TBL_000faebc + iVar5);
    iVar5 = iVar4;
  } while (bVar1 && iVar4 != 0);
  if (((BITS8(0x3c022).b0 != 0)) && ((IO8(0x3ce00) & 0xe0) == 0)) {
    BITS8(0x3ce80).b0 = 1;
  }
  uVar3 = 0xffffffff;
  uVar2 = (uint)IO16(0x3c334);
  if (IO16(0x3c334) != 0) {
    do {
      uVar3 = uVar3 + 1;
      uVar2 = uVar2 >> 1;
    } while (uVar2 != 0);
  }
  if (uVar3 < 0x10) {
    (*(code *)auStack_50[uVar3 + 1])();
  }
  IO8(0x3ce80) = IO8(0x3ce80) & 0xfe;
  return;
}


/* @k10d FUN_000ceb3a @ 0x000ceb3a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_1(void)
{
  if ((IO8(0x3c335) & 1) != 0) {
    IO8(0x3c21f) = 0x20;
    sm_toggle_bit7_of_dat_ce09();
    IO8(0x3c335) = IO8(0x3c335) & 0xfe;
    cc_call_single_argument_wrapper();
  }
  return;
}


/* @k10d FUN_000ceb68 @ 0x000ceb68
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_2(void)
{
  if ((IO8(0x3c335) & 2) != 0) {
    IO8(0x3c21f) = 0x21;
    sm_toggle_bit7_of_dat_ce09();
    IO8(0x3c335) = IO8(0x3c335) & 0xfd;
    cc_call_d5afc_with_0x91();
  }
  return;
}


/* @k10d FUN_000ceb96 @ 0x000ceb96
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_3(void)
{
  if ((BITS8(0x3c335).b2 != 0)) {
    IO16(0x3ce40) = 0;
    sm_initialize_state_and_call_routines();
    IO16(0x3cc6a) = IO16(0x3c400);
    sm_update_sign_flag_and_dispatch();
    BITS8(0x3ce09).b6 = 0;
    IO16(0x3c404) = IO16(0x3ce40);
    IO8(0x3c2ca) = IO8(0x3c122);
    if ((IO8(0x3c122) == '\0') && (IO16(0x3ce40) < 0)) {
      IO8(0x3c2ca) = -1;
    }
    if (((BITS8(0x3c128).b6 == 0)) && (((IO8(0x3ce04) & 0x80) != 0 || ((IO8(0x3ce04) & 8) != 0))))
    {
      IO8(0x3c2ca) = -1;
    }
    BITS8(0x3c335).b2 = 0;
    cc_call_subroutine_with_arg_0x92();
  }
  return;
}

