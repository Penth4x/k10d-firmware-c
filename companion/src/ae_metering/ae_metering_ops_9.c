/* ae_metering_ops_9.c - Consolidated from 23 single-function .c files.
 * VA range: 0x000c8000..0x000c8fff. Arithmetic/flag/state-machine names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6c. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d adjust_scroll_position @ 0x000c80be
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates a scroll/offset value in DAT_0003c481 based on a signed step parameter and
 *   current state flags.
 * summary:
 *   The function reads a current offset from DAT_0003c480 and applies a variable increment
 *   or decrement based on the sign of param_1 and the lower 3 bits of the current offset.
 *   It consults several state flags (DAT_0003c440, DAT_0003c58a, DAT_0003c58b) to determine
 *   if the adjustment is allowed. It uses lookup tables at 0x000fa1e8, 0x000fa1f1, and
 *   0x000fa1f7 to add or subtract additional ae_values when param_1 is greater than 1. The
 *   result is clamped between DAT_0003c575 and DAT_0003c577 (or DAT_0003c576) and stored in
 *   DAT_0003c481.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_scroll_position(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (uint)IO8(0x3c480);
  if (param_1 < 0) {
    if (((((IO8(0x3c440) != '\x04') || ((IO8(0x3c58a) & 0x80) == 0)) || ((BITS8(0x3c58b).b0 != 0)))
        && ((IO8(0x3c440) != '\b' || ((IO8(0x3c58a) & 0x80) == 0)))) &&
       ((IO8(0x3c440) != '\a' || ((IO8(0x3c58a) & 0x80) == 0)))) {
      uVar2 = uVar1 & 7;
      if ((((IO8(0x3c480) & 7) == 0) || (uVar2 == 2)) || (uVar2 == 5)) {
        uVar1 = uVar1 - 1;
      }
      else if (((uVar2 == 1) || (uVar2 == 3)) || (uVar2 == 6)) {
        uVar1 = uVar1 - 2;
      }
      else {
        uVar1 = uVar1 - 3;
      }
      param_1 = -param_1;
      if (1 < param_1) {
        if ((uVar1 & 3) == 3) {
          uVar2 = (uint)*(byte *)((int)&DAT_000fa1e8 + param_1 + 3);
        }
        else if ((uVar1 & 3) == 0) {
          uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1f1)[param_1];
        }
        else {
          uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1f7)[param_1];
        }
        uVar1 = uVar1 - uVar2;
      }
      if (uVar1 <= IO8(0x3c575)) {
        uVar1 = (uint)IO8(0x3c576);
      }
    }
  }
  else if ((((IO8(0x3c440) != '\x04') || ((BITS8(0x3c58a).b6 == 0))) || ((BITS8(0x3c58b).b0 != 0)))
          && (((IO8(0x3c440) != '\b' || ((BITS8(0x3c58a).b6 == 0))) &&
              ((IO8(0x3c440) != '\a' || ((BITS8(0x3c58a).b6 == 0))))))) {
    if ((((IO8(0x3c118) & 0x20) != 0x20) || (IO8(0x3c576) < uVar1)) &&
       (((IO8(0x3c113) != '\x03' || (IO8(0x3c576) < uVar1)) &&
        ((((IO8(0x3c113) != '\x18' || (IO8(0x3c576) < uVar1)) && (uVar1 <= IO8(0x3c575))) &&
         (uVar1 = (uint)IO8(0x3c575), (IO8(0x3c480) & 7) == 0)))))) {
      uVar1 = uVar1 + 1;
    }
    uVar2 = uVar1 & 7;
    if (((uVar2 == 0) || (uVar2 == 3)) || (uVar2 == 6)) {
      uVar1 = uVar1 + 1;
    }
    else if ((uVar2 == 1) || (uVar2 == 4)) {
      uVar1 = uVar1 + 3;
    }
    else {
      uVar1 = uVar1 + 2;
    }
    if (1 < param_1) {
      if ((uVar1 & 3) == 3) {
        uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1f7)[param_1];
      }
      else if ((uVar1 & 3) == 0) {
        uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1f1)[param_1];
      }
      else {
        uVar2 = (uint)*(byte *)((int)&DAT_000fa1e8 + param_1 + 3);
      }
      uVar1 = uVar1 + uVar2;
    }
    if (IO8(0x3c577) <= uVar1) {
      uVar1 = (uint)IO8(0x3c577);
    }
  }
  IO8(0x3c481) = (signed char)uVar1;
  return;
}

/* @k10d dispatch_on_flag_zero_000c8252 @ 0x000c8252
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Branches to one of two handlers based on whether DAT_0003c3ac is zero.
 * summary:
 *   Reads the global DAT_0003c3ac and calls ae_adjust_dat_0003c48b_by_param if it is zero,
 *   otherwise calls ae_adjust_clamped_value_by_table. No other side effects are visible in
 *   this function. The role of DAT_0003c3ac and the two callees is not determinable from
 *   the given information.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_on_flag_zero_a(void)

{
  if (IO8(0x3c3ac) == '\0') {
    ae_adjust_dat_0003c48b_by_param(__frv_reg_unset(4));
  }
  else {
    ae_adjust_clamped_value_by_table(__frv_reg_unset(4));
  }
  return;
}

/* @k10d adjust_dat_0003c48b_by_param @ 0x000c826c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Adds a scaled offset to DAT_0003c48b and passes the result to
 *   clamp_value_to_range_000d9ac0.
 * summary:
 *   The function computes a new value by adding param_1 * -4 to the current contents of
 *   DAT_0003c48b, truncating to a short. It then calls clamp_value_to_range_000d9ac0 with
 *   this computed value, 0x28, and 0x58, and stores the return value back into
 *   DAT_0003c48b. The specific role of DAT_0003c48b and clamp_value_to_range_000d9ac0 is
 *   not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_dat_0003c48b_by_param(short param_1)

{
  IO8(0x3c48b) = afs_clamp_value_to_range((int)(short)((ushort)IO8(0x3c48b) + param_1 * -4),0x28,0x58);
  return;
}

/* @k10d adjust_clamped_value_by_table @ 0x000c8296
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Adjusts a clamped byte value using a lookup table selected by the low two bits of the
 *   stored value.
 * summary:
 *   Reads the byte at DAT_0003c48b and uses its low two bits to select one of three lookup
 *   tables. Depending on the sign of param_1, it adds or subtracts the table entry at index
 *   |param_1| from the stored value. The result is clamped to the range [0x30, 0x50] and
 *   written back to DAT_0003c48b. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_value_by_table(int param_1)

{
  uint uVar1;
  uint uVar2;
  
  uVar2 = (uint)IO8(0x3c48b);
  if (param_1 < 0) {
    param_1 = -param_1;
    if ((uVar2 & 3) == 3) {
      uVar1 = (uint)(byte)((uint8_t *)&LAB_000fa1f8)[param_1];
    }
    else if ((IO8(0x3c48b) & 3) == 0) {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1f2)[param_1];
    }
    else {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1ec)[param_1];
    }
    uVar2 = uVar2 + uVar1;
    if (0x50 < uVar2) {
      uVar2 = 0x50;
    }
  }
  else {
    if ((uVar2 & 3) == 3) {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1ec)[param_1];
    }
    else if ((IO8(0x3c48b) & 3) == 0) {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1f2)[param_1];
    }
    else {
      uVar1 = (uint)(byte)((uint8_t *)&LAB_000fa1f8)[param_1];
    }
    uVar2 = uVar2 - uVar1;
    if (uVar2 < 0x30) {
      uVar2 = 0x30;
    }
  }
  IO8(0x3c48b) = (signed char)uVar2;
  return;
}

/* @k10d dispatch_on_flag_zero_000c830a @ 0x000c830a
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Branches to one of two handlers based on whether DAT_0003c3ac is zero.
 * summary:
 *   Reads the global DAT_0003c3ac and calls ae_advance_buffer_pointer_by_param if it is zero,
 *   otherwise calls ae_adjust_value_with_lut. No other side effects are visible in this
 *   function. The role of the flag and the two callees is not determinable from the given
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_on_flag_zero_b(void)

{
  if (IO8(0x3c3ac) == '\0') {
    ae_advance_buffer_pointer_by_param(__frv_reg_unset(4));
  }
  else {
    ae_adjust_value_with_lut(__frv_reg_unset(4));
  }
  return;
}

/* @k10d advance_buffer_pointer_by_param @ 0x000c8324
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Advances a 16-bit pointer by param_1*4 bytes and passes it to
 *   clamp_value_to_range_000d9ac0 with a flag-dependent third argument.
 * summary:
 *   Reads a 16-bit value from DAT_0003c488, adds param_1*4 to it, and calls
 *   clamp_value_to_range_000d9ac0 with the result, 0x20, and either 0x40 or 0x48 depending
 *   on bit 7 of DAT_0003f324. The return value of clamp_value_to_range_000d9ac0 is stored
 *   back into DAT_0003c488. The role of clamp_value_to_range_000d9ac0 and the two DAT
 *   globals is not established from the given information.
 * @end */
void __attribute__((noinline, noipa)) ae_advance_buffer_pointer_by_param(short param_1)

{
  undefined4 uVar1;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar1 = 0x40;
  }
  else {
    uVar1 = 0x48;
  }
  IO8(0x3c488) = afs_clamp_value_to_range((int)(short)(param_1 * 4 + (ushort)IO8(0x3c488)),0x20,uVar1);
  return;
}

/* @k10d adjust_value_with_lut @ 0x000c8356
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Adjusts a value using a lookup table and stores the result in DAT_0003c488.
 * summary:
 *   The function takes an integer parameter and uses it as an index into one of three
 *   lookup tables (DAT_000fa1ec, DAT_000fa1f2, LAB_000fa1f8) based on the lower two bits of
 *   DAT_0003c488. It performs an addition or subtraction with the table value, applies
 *   clamping logic, and stores the final result back into DAT_0003c488. The sign of the
 *   input parameter determines whether the table value is added or subtracted.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_value_with_lut(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar4 = 0x40;
  }
  else {
    uVar4 = 0x48;
  }
  uVar3 = (uint)IO8(0x3c488);
  if (param_1 < 0) {
    param_1 = -param_1;
    if ((uVar3 & 3) == 3) {
      uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1ec)[param_1];
    }
    else if ((IO8(0x3c488) & 3) == 0) {
      uVar2 = (uint)(byte)((uint8_t *)&DAT_000fa1f2)[param_1];
    }
    else {
      uVar2 = (uint)(byte)((uint8_t *)&LAB_000fa1f8)[param_1];
    }
    uVar2 = uVar3 - uVar2;
    if (uVar2 < 0x20) {
      uVar2 = 0x20;
    }
  }
  else {
    if ((uVar3 & 3) == 3) {
      uVar1 = (uint)(byte)((uint8_t *)&LAB_000fa1f8)[param_1];
    }
    else if ((IO8(0x3c488) & 3) == 0) {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1f2)[param_1];
    }
    else {
      uVar1 = (uint)(byte)((uint8_t *)&DAT_000fa1ec)[param_1];
    }
    uVar2 = uVar3 + uVar1;
    if (uVar4 < uVar3 + uVar1) {
      uVar2 = uVar4;
    }
  }
  IO8(0x3c488) = (signed char)uVar2;
  return;
}

/* @k10d clamp_and_store_counter @ 0x000c83dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Reads a value via clamp_value_to_range_000d9ac0, clamps it to [-3, 2], stores it in
 *   DAT_0003c44c, and clears DAT_0003c041 if non-zero.
 * summary:
 *   Calls clamp_value_to_range_000d9ac0 with param_1, 0xfffffffe, and 2 to obtain a value.
 *   Adds DAT_0003c44c to the result, then clamps the sum to the range [-3, 2] using sign-
 *   bit and magnitude checks. Stores the clamped result back into DAT_0003c44c as a char.
 *   If the stored value is non-zero, sets DAT_0003c041 to 0. The role of
 *   clamp_value_to_range_000d9ac0 and the two DAT globals is not determinable from the
 *   given information.
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_and_store_counter(short param_1)

{
  int iVar1;
  
  iVar1 = afs_clamp_value_to_range((int)param_1,0xfffffffe,2);
  iVar1 = iVar1 + (uint)IO8(0x3c44c);
  if (iVar1 < 0) {
    iVar1 = iVar1 + 3;
  }
  else if (2 < iVar1) {
    iVar1 = iVar1 + -3;
  }
  IO8(0x3c44c) = (signed char)iVar1;
  if ((signed char)iVar1 != '\0') {
    IO8(0x3c041) = 0;
  }
  return;
}

/* @k10d FUN_000c841e @ 0x000c841e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_add_and_map_index(short param_1)

{
  short sVar1;
  
  sVar1 = afs_clamp_value_to_range((int)param_1,0xfffffffe,2);
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c450) = afs_clamp_value_to_range((int)(short)(sVar1 + (ushort)IO8(0x3c450)),0,3);
  }
  else {
    IO8(0x3c450) = afs_clamp_value_to_range((int)(short)(sVar1 + (ushort)IO8(0x3c450)),0,5);
  }
  ae_map_index_to_dat(__frv_reg_unset(4));
  return;
}

/* @k10d quantize_state_value @ 0x000c846a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps and quantizes DAT_0003c454 to specific discrete ae_values based on DAT_0003c3ac.
 * summary:
 *   The function reads DAT_0003c3ac as a mode selector. If zero, it maps DAT_0003c454 to
 *   even ae_values (0, 4, 8, 0xc, 0x10) or resets it to 0. If non-zero, it maps DAT_0003c454
 *   to odd ae_values (0, 3, 5, 8, 0xb, 0xd, 0x10) or resets it to 0. Finally, it copies the
 *   resulting value to DAT_0003c453 and DAT_0003c452. No external calls are made.
 * @end */
void __attribute__((noinline, noipa)) ae_quantize_state_value(void)

{
  if (IO8(0x3c3ac) == '\0') {
    if (IO8(0x3c454) < 3 || IO8(0x3c454) >= 0x13) {
      IO8(0x3c454) = 0;
    }
    else if (IO8(0x3c454) < 6) {
      IO8(0x3c454) = 4;
    }
    else if (IO8(0x3c454) < 0xb) {
      IO8(0x3c454) = 8;
    }
    else if (IO8(0x3c454) < 0xe) {
      IO8(0x3c454) = 0xc;
    }
    else {
      IO8(0x3c454) = 0x10;
    }
  }
  else if (IO8(0x3c454) < 2) {
    IO8(0x3c454) = 0;
  }
  else if (IO8(0x3c454) < 5) {
    IO8(0x3c454) = 3;
  }
  else if (IO8(0x3c454) < 7) {
    IO8(0x3c454) = 5;
  }
  else if (IO8(0x3c454) < 10) {
    IO8(0x3c454) = 8;
  }
  else if (IO8(0x3c454) < 0xd) {
    IO8(0x3c454) = 0xb;
  }
  else if ((IO8(0x3c454) < 0xd) || (0xe < IO8(0x3c454))) {
    if ((IO8(0x3c454) < 0xf) || (0x11 < IO8(0x3c454))) {
      IO8(0x3c454) = 0;
    }
    else {
      IO8(0x3c454) = 0x10;
    }
  }
  else {
    IO8(0x3c454) = 0xd;
  }
  IO8(0x3c453) = IO8(0x3c454);
  IO8(0x3c452) = IO8(0x3c454);
  return;
}

/* @k10d map_index_to_dat_0003c453 @ 0x000c8500
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a value to DAT_0003c453 based on param_1 and the state of DAT_0003c3ac.
 * summary:
 *   The function checks the value of DAT_0003c3ac. If it is zero, it maps param_1 (0-3) to
 *   ae_values 4, 8, 0xc, or 0x10 respectively, otherwise 0. If DAT_0003c3ac is non-zero, it
 *   maps param_1 (0-5) to ae_values 3, 5, 8, 0xb, 0xd, or 0x10 respectively, otherwise 0. The
 *   result is stored in DAT_0003c453. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_map_index_to_dat(int param_1)

{
  if (IO8(0x3c3ac) == '\0') {
    if (param_1 == 0) {
      IO8(0x3c453) = 4;
    }
    else if (param_1 == 1) {
      IO8(0x3c453) = 8;
    }
    else if (param_1 == 2) {
      IO8(0x3c453) = 0xc;
    }
    else if (param_1 == 3) {
      IO8(0x3c453) = 0x10;
    }
    else {
      IO8(0x3c453) = 0;
    }
  }
  else if (param_1 == 0) {
    IO8(0x3c453) = 3;
  }
  else if (param_1 == 1) {
    IO8(0x3c453) = 5;
  }
  else if (param_1 == 2) {
    IO8(0x3c453) = 8;
  }
  else if (param_1 == 3) {
    IO8(0x3c453) = 0xb;
  }
  else if (param_1 == 4) {
    IO8(0x3c453) = 0xd;
  }
  else if (param_1 == 5) {
    IO8(0x3c453) = 0x10;
  }
  else {
    IO8(0x3c453) = 0;
  }
  return;
}

/* @k10d map_index_to_level @ 0x000c857e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Maps an input integer to a 0-6 level stored in DAT_0003c450 based on a mode flag.
 * summary:
 *   The function checks the global flag DAT_0003c3ac to select between two different
 *   threshold-based mapping schemes. If the flag is zero, it maps param_1 to levels 0-3 or
 *   6 using thresholds 5, 9, 13, and 17. If the flag is non-zero, it maps param_1 to levels
 *   0-5 or 6 using thresholds 4, 6, 9, 12, 14, and 17. The resulting level is written to
 *   the global variable DAT_0003c450. No other side effects or callees are observed.
 * @end */
void __attribute__((noinline, noipa)) ae_map_index_to_level(int param_1)

{
  if (IO8(0x3c3ac) == '\0') {
    if (param_1 < 5) {
      IO8(0x3c450) = 0;
    }
    else if (param_1 < 9) {
      IO8(0x3c450) = 1;
    }
    else if (param_1 < 0xd) {
      IO8(0x3c450) = 2;
    }
    else if (param_1 < 0x11) {
      IO8(0x3c450) = 3;
    }
    else {
      IO8(0x3c450) = 6;
    }
  }
  else if (param_1 < 4) {
    IO8(0x3c450) = 0;
  }
  else if (param_1 < 6) {
    IO8(0x3c450) = 1;
  }
  else if (param_1 < 9) {
    IO8(0x3c450) = 2;
  }
  else if (param_1 < 0xc) {
    IO8(0x3c450) = 3;
  }
  else if (param_1 < 0xe) {
    IO8(0x3c450) = 4;
  }
  else if (param_1 < 0x11) {
    IO8(0x3c450) = 5;
  }
  else {
    IO8(0x3c450) = 6;
  }
  return;
}

/* @k10d adjust_clamped_counter @ 0x000c8600
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments or decrements a 16-bit counter based on a signed parameter, clamping the
 *   result to a 5-bit range.
 * summary:
 *   The function modifies the global variable DAT_0003c49a by adding or subtracting 1
 *   depending on the sign of param_1. It uses clamp_value_to_range_000d9ac0 to clamp the
 *   resulting value, likely to a range defined by the constants 0xffffffe1 and 0x1f. It
 *   also manipulates specific bits (0x40 and 0x80) in the global flag variable DAT_0003c4d7
 *   before and after the adjustment.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_clamped_counter(int param_1)

{
  short sVar1;
  
  if ((BITS8(0x3c4d7).b6 == 0)) {
    if ((IO8(0x3c4d7) & 0x80) == 0) {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
      if (param_1 < 1) {
        sVar1 = IO8(0x3c49a) + -1;
      }
      else {
        sVar1 = IO8(0x3c49a) + 1;
      }
      IO8(0x3c49a) = afs_clamp_value_to_range((int)sVar1,0xffffffe1,0x1f);
    }
    else if (param_1 < 0) {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0x7f;
      IO8(0x3c49a) = afs_clamp_value_to_range((int)(short)(IO8(0x3c49a) + -1),0xffffffe1,0x1f);
    }
  }
  else if (0 < param_1) {
    BITS8(0x3c4d7).b6 = 0;
    IO8(0x3c49a) = afs_clamp_value_to_range((int)(short)(IO8(0x3c49a) + 1),0xffffffe1,0x1f);
  }
  return;
}

/* @k10d clear_flags_and_dispatch @ 0x000c867c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in two global byte variables and calls one of three subroutines
 *   based on two other global flags.
 * summary:
 *   The function masks DAT_0003c410 with 0xbf and DAT_0003c4db with 0xed, then zeroes
 *   DAT_0003c4a6. It checks DAT_0003c3c8 and DAT_0003c3ac to select which of three callees
 *   (ae_compute_and_store_offset, ae_compute_aligned_offset_and_call, or
 *   ae_compute_clamped_offset_value_b) to invoke. Finally, it copies the value of
 *   DAT_0003c484 into DAT_0003c485.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_flags_and_dispatch(void)

{
  BITS8(0x3c410).b6 = 0;
  IO8(0x3c4db) = IO8(0x3c4db) & 0xed;
  IO8(0x3c4a6) = 0;
  if (IO8(0x3c3c8) == '\0') {
    ae_compute_and_store_offset(__frv_reg_unset(4));
  }
  else if (IO8(0x3c3ac) == '\0') {
    ae_compute_aligned_offset_and_call(__frv_reg_unset(4));
  }
  else {
    ae_compute_clamped_offset_value_b(__frv_reg_unset(4));
  }
  IO8(0x3c485) = IO8(0x3c484);
  return;
}

/* @k10d compute_and_store_offset @ 0x000c86c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates an 8-byte aligned offset from a base value and stores the result of a callee
 *   call.
 * summary:
 *   The function reads a base value from DAT_0003c566 and adjusts it by param_1 * 8,
 *   ensuring alignment to an 8-byte boundary. It selects a second argument (0x40 or 0x48)
 *   based on bit 7 of DAT_0003f324. The final computed offset is passed to
 *   clamp_value_to_range_000d9ac0 along with a constant 0x20, and the return value is
 *   stored in DAT_0003c484.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_store_offset(int param_1)

{
  ushort uVar1;
  ushort uVar3;
  undefined4 uVar4;
  ushort uVar2;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar4 = 0x40;
  }
  else {
    uVar4 = 0x48;
  }
  uVar1 = (ushort)IO8(0x3c566);
  uVar2 = (ushort)IO8(0x3c566);
  uVar3 = (ushort)IO8(0x3c566);
  if (param_1 < 1) {
    if (param_1 < 0) {
      uVar3 = uVar1 & 7;
      if ((IO8(0x3c566) & 7) == 0) {
        uVar2 = uVar1 - 8;
      }
      else if (uVar3 == 1) {
        uVar2 = uVar1 - 9;
      }
      else if (uVar3 == 2) {
        uVar2 = uVar1 - 10;
      }
      else if (uVar3 == 3) {
        uVar2 = uVar1 - 0xb;
      }
      else if (uVar3 == 4) {
        uVar2 = uVar1 - 0xc;
      }
      else if (uVar3 == 5) {
        uVar2 = uVar1 - 5;
      }
      else if (uVar3 == 6) {
        uVar2 = uVar1 - 6;
      }
      else if (uVar3 == 7) {
        uVar2 = uVar1 - 7;
      }
      uVar3 = uVar2 + ((short)param_1 + 1) * 8;
    }
  }
  else {
    uVar3 = uVar1 & 7;
    if ((IO8(0x3c566) & 7) == 0) {
      uVar2 = uVar1 + 8;
    }
    else if (uVar3 == 1) {
      uVar2 = uVar1 + 7;
    }
    else if (uVar3 == 2) {
      uVar2 = uVar1 + 6;
    }
    else if (uVar3 == 3) {
      uVar2 = uVar1 + 5;
    }
    else if (uVar3 == 4) {
      uVar2 = uVar1 + 4;
    }
    else if (uVar3 == 5) {
      uVar2 = uVar1 + 0xb;
    }
    else if (uVar3 == 6) {
      uVar2 = uVar1 + 10;
    }
    else if (uVar3 == 7) {
      uVar2 = uVar1 + 9;
    }
    uVar3 = uVar2 + ((short)param_1 + -1) * 8;
  }
  IO8(0x3c484) = afs_clamp_value_to_range((int)(short)uVar3,0x20,uVar4);
  return;
}

/* @k10d compute_aligned_offset_and_call @ 0x000c8796
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a 4-byte-aligned offset from a base value and a signed index, then passes it
 *   to clamp_value_to_range_000d9ac0.
 * summary:
 *   The function reads a base value from DAT_0003c566 and adjusts it by a multiple of 4
 *   based on the sign and value of param_1, ensuring the result is aligned to a 4-byte
 *   boundary. It selects a second argument (0x40 or 0x48) based on bit 7 of DAT_0003f324.
 *   The final computed offset is passed as the first argument to
 *   clamp_value_to_range_000d9ac0, along with a constant 0x20 and the selected value. The
 *   return value of clamp_value_to_range_000d9ac0 is stored in DAT_0003c484.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_aligned_offset_and_call(int param_1)

{
  ushort uVar1;
  ushort uVar3;
  undefined4 uVar4;
  ushort uVar2;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar4 = 0x40;
  }
  else {
    uVar4 = 0x48;
  }
  uVar1 = (ushort)IO8(0x3c566);
  uVar2 = (ushort)IO8(0x3c566);
  uVar3 = (ushort)IO8(0x3c566);
  if (param_1 < 1) {
    if (param_1 < 0) {
      uVar3 = uVar1 & 3;
      if ((IO8(0x3c566) & 3) == 0) {
        uVar2 = uVar1 - 4;
      }
      else if (uVar3 == 1) {
        uVar2 = uVar1 - 5;
      }
      else if (uVar3 == 2) {
        uVar2 = uVar1 - 6;
      }
      else if (uVar3 == 3) {
        uVar2 = uVar1 - 3;
      }
      uVar3 = uVar2 + ((short)param_1 + 1) * 4;
    }
  }
  else {
    uVar3 = uVar1 & 3;
    if ((IO8(0x3c566) & 3) == 0) {
      uVar2 = uVar1 + 4;
    }
    else if (uVar3 == 1) {
      uVar2 = uVar1 + 3;
    }
    else if (uVar3 == 2) {
      uVar2 = uVar1 + 2;
    }
    else if (uVar3 == 3) {
      uVar2 = uVar1 + 5;
    }
    uVar3 = uVar2 + ((short)param_1 + -1) * 4;
  }
  IO8(0x3c484) = afs_clamp_value_to_range((int)(short)uVar3,0x20,uVar4);
  return;
}

/* @k10d compute_clamped_offset_value_000c8826 @ 0x000c8826
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a clamped byte value from param_1 and DAT_0003c566, storing the result in
 *   DAT_0003c484.
 * summary:
 *   The function branches on the sign of param_1. For positive ae_values it adds a small
 *   offset (1-4) to DAT_0003c566 based on its low 3 bits, then adds a lookup value from a
 *   table near 0x000fa1e8, and clamps the result to a maximum defined by DAT_0003f324 (0x40
 *   or 0x48). For negative ae_values it performs a similar subtraction and lookup, clamping
 *   the result to a minimum of 0x20. The final value is stored as a signed char in
 *   DAT_0003c484. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_offset_value_b(int param_1)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uVar3 = 0x40;
  }
  else {
    uVar3 = 0x48;
  }
  uVar1 = (uint)IO8(0x3c566);
  if (param_1 < 1) {
    if (param_1 < 0) {
      uVar3 = uVar1 & 7;
      switch (uVar3) {
      case 0: case 3: case 6: uVar1 = uVar1 - 3; break;
      case 1:                 uVar1 = uVar1 - 4; break;
      case 2: case 5: case 7: uVar1 = uVar1 - 2; break;
      case 4:                 uVar1 = uVar1 - 1; break;
      default: break;
      }
      param_1 = -param_1;
      uVar3 = uVar1 & 7;
      if (uVar3 == 3) {
        uVar3 = (uint)*(byte *)((int)&DAT_000fa1e8 + param_1 + 3);
      }
      else if (uVar3 == 0) {
        uVar3 = (uint)(byte)(&DAT_000fa1f1)[param_1];
      }
      else if (uVar3 == 5) {
        uVar3 = (uint)(byte)(&DAT_000fa1f7)[param_1];
      }
      else {
        uVar3 = 0;
      }
      uVar1 = uVar1 - uVar3;
      if (uVar1 < 0x20) {
        uVar1 = 0x20;
      }
    }
  }
  else {
    uVar2 = uVar1 & 7;
    switch (uVar2) {
    case 0: case 2: case 5: uVar1 = uVar1 + 3; break;
    case 1: case 3: case 6: uVar1 = uVar1 + 2; break;
    case 4: case 7:         uVar1 = uVar1 + 4; break;
    default: break;
    }
    if ((uVar1 & 7) == 3) {
      uVar2 = (uint)(byte)(&DAT_000fa1f7)[param_1];
    }
    else if ((uVar1 & 7) == 0) {
      uVar2 = (uint)(byte)(&DAT_000fa1f1)[param_1];
    }
    else if ((uVar1 & 5) == 5) {
      uVar2 = (uint)*(byte *)((int)&DAT_000fa1e8 + param_1 + 3);
    }
    else {
      uVar2 = 0;
    }
    uVar1 = uVar1 + uVar2;
    if (uVar3 < uVar1) {
      uVar1 = uVar3;
    }
  }
  IO8(0x3c484) = (signed char)uVar1;
  return;
}

/* @k10d initialize_status_flags_000c8950 @ 0x000c8950
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets a block of byte flags and calls six helper functions to set initial state.
 * summary:
 *   The function writes specific ae_values (0x40, 0, etc.) to a contiguous block of globals
 *   starting at DAT_0003c37f, preserving bit 5 of DAT_0003c383. It then invokes six unnamed
 *   helper functions (cc_update_status_flags, ae_compute_state_from_mode_index,
 *   cc_update_status_flag_bits, ae_pack_status_byte_fields,
 *   cc_build_status_byte_from_flags, cc_accumulate_status_flags). Finally, it conditionally
 *   updates DAT_0003c385 and DAT_0003c381 based on the state of other global flags.
 * @end */
void __attribute__((noinline, noipa)) ae_initialize_status_flags(void)

{
  IO8(0x3c37f) = 0x40;
  IO8(0x3c380) = 0;
  IO8(0x3c381) = 0;
  IO8(0x3c382) = 0;
  IO8(0x3c383) = IO8(0x3c383) & 0x20;
  IO8(0x3c384) = 0;
  IO8(0x3c385) = 0x40;
  IO8(0x3c386) = 0x40;
  IO8(0x3c388) = 0;
  IO8(0x3c389) = 0;
  IO8(0x3c38b) = 0;
  IO8(0x3c38a) = 0;
  IO8(0x3c38c) = 0;
  IO8(0x3c38d) = 0;
  IO8(0x3c38e) = 0;
  cc_update_status_flags();
  ae_compute_state_from_mode_index();
  cc_update_status_flag_bits();
  ae_pack_status_byte_fields();
  if (((BITS8(0x3c4de).b1 != 0)) &&
     (((BITS8(0x3c129).b0 == 0) ||
      ((((BITS8(0x3c129).b0 != 0) && ((BITS8(0x3c1eb).b5 != 0))) && ((BITS8(0x3c038).b1 == 0)))))))
  {
    IO8(0x3c385) = IO8(0x3c574);
  }
  IO8(0x3c386) = (undefined1)((int)(uint)IO16(0x3c5a0) >> 2);
  cc_build_status_byte_from_flags();
  cc_accumulate_status_flags();
  if ((BITS8(0x3c58b).b0 == 0)) {
    IO8(0x3c381) = IO8(0x3c578);
  }
  else {
    IO8(0x3c381) = IO8(0x3c571);
    if (((((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c18f).b3 == 0))) ||
        ((IO8(0x3c492) == '\x06' || ((IO8(0x3c492) == '\r' || (IO8(0x3c492) == '\x16')))))) ||
       (IO8(0x3c493) == '\n')) {
      IO8(0x3c381) = IO8(0x3c578);
    }
  }
  return;
}

/* @k10d reset_status_flags_and_call_initializers @ 0x000c8a7c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a block of status bytes at 0x3c370, calls ten unknown initializers, and updates
 *   bitfields in 0x3c37d based on other globals.
 * summary:
 *   The function zeroes 14 bytes starting at DAT_0003c370, preserving bits 3 and 4 of
 *   DAT_0003c37d. It then calls a sequence of ten functions (ae_compute_state_from_mode_index
 *   through cc_update_two_flag_bits) with no arguments. It sets a bit in _DAT_0003c374 based
 *   on DAT_0003c467, and modifies bits in DAT_0003c37d based on DAT_0003c07e, DAT_0003c4d7,
 *   DAT_0003c3a2, and DAT_0003c4a3. The specific roles of the callees and the meaning of
 *   the status bits are not determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) ae_reset_status_flags_and_call_initializers(void)

{
  IO8(0x3c370) = 0;
  IO8(0x3c371) = 0;
  IO8(0x3c372) = 0;
  IO8(0x3c373) = 0;
  IO16(0x3c374) = 0;
  IO8(0x3c376) = 0;
  IO8(0x3c377) = 0;
  IO8(0x3c378) = 0;
  IO8(0x3c379) = 0;
  IO8(0x3c37a) = 0;
  IO8(0x3c37b) = 0;
  IO8(0x3c37c) = 0;
  IO8(0x3c37d) = IO8(0x3c37d) & 0x18;
  IO8(0x3c37e) = 0;
  ae_compute_state_from_mode_index();
  ae_set_status_flags_from_conditions();
  ae_pack_status_byte_fields();
  cc_accumulate_status_flags();
  cc_map_mode_index_to_flags();
  cc_update_status_flags();
  cc_compute_shifted_value();
  cc_compute_status_flag_bits();
  if (IO8(0x3c467) == '\0') {
    IO16(0x3c374) = 0;
  }
  else {
    IO16(0x3c374) = (undefined2)(1 << (IO8(0x3c467) - 1U & 0xf));
  }
  cc_pack_two_byte_fields();
  if ((BITS8(0x3c07e).b2 == 0)) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0x7f;
  }
  else {
    IO8(0x3c37d) = IO8(0x3c37d) | 0x80;
  }
  cc_update_two_flag_bits();
  if (((IO8(0x3c4d7) & 0x10) != 0) || ((IO8(0x3c4d7) & 0x20) != 0)) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0xe7 | (IO8(0x3c3a2) & 3) << 3;
  }
  IO8(0x3c37d) = IO8(0x3c37d) & 0x9f | (IO8(0x3c4a3) & 3) << 5;
  return;
}

/* @k10d reset_status_flags @ 0x000c8b92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a block of status bytes and recomputes specific flag bits from other global
 *   variables.
 * summary:
 *   The function zeroes out a sequence of bytes starting at DAT_0003c370, preserving only
 *   bits 3 and 4 of DAT_0003c37d. It calls a series of unknown helper functions
 *   (ae_compute_state_from_mode_index through cc_update_two_flag_bits). It then updates
 *   DAT_0003c373 and DAT_0003c37d based on the ae_values of DAT_0003c037, DAT_0003c464,
 *   DAT_0003c467, DAT_0003c07e, DAT_0003c4d7, and DAT_0003c4a3. The specific meaning of
 *   these flags and the helper functions is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_reset_status_flags(void)

{
  IO8(0x3c370) = 0;
  IO8(0x3c371) = 0;
  IO8(0x3c372) = 0;
  IO8(0x3c373) = 0;
  IO16(0x3c374) = 0;
  IO8(0x3c376) = 0;
  IO8(0x3c377) = 0;
  IO8(0x3c378) = 0;
  IO8(0x3c379) = 0;
  IO8(0x3c37a) = 0;
  IO8(0x3c37b) = 0;
  IO8(0x3c37c) = 0;
  IO8(0x3c37d) = IO8(0x3c37d) & 0x18;
  IO8(0x3c37e) = 0;
  ae_compute_state_from_mode_index();
  ae_set_status_flags_from_conditions();
  ae_pack_status_byte_fields();
  cc_accumulate_status_flags();
  cc_map_mode_index_to_flags();
  cc_update_status_flags();
  cc_compute_shifted_value();
  if ((IO8(0x3c037) & 0x3f) >> 4 == 1) {
    IO8(0x3c373) = 0;
  }
  else if ((BITS8(0x3c037).b4 == 0)) {
    IO8(0x3c373) = 1;
  }
  else {
    IO8(0x3c373) = 2;
  }
  if (IO8(0x3c464) != '\0') {
    if (IO8(0x3c464) == '\x01') {
      IO8(0x3c373) = IO8(0x3c373) | 0x20;
    }
    else {
      IO8(0x3c373) = IO8(0x3c373) | 0x10;
    }
  }
  if (IO8(0x3c467) == '\0') {
    IO16(0x3c374) = 0;
  }
  else {
    IO16(0x3c374) = (undefined2)(1 << (IO8(0x3c467) - 1U & 0xf));
  }
  cc_pack_two_byte_fields();
  if ((BITS8(0x3c07e).b2 == 0)) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0x7f;
  }
  else {
    IO8(0x3c37d) = IO8(0x3c37d) | 0x80;
  }
  cc_update_two_flag_bits();
  if (((BITS8(0x3c4d7).b4 != 0)) || ((BITS8(0x3c4d7).b5 != 0))) {
    IO8(0x3c37d) = IO8(0x3c37d) & 0xe7 | (IO8(0x3c3a2) & 3) << 3;
  }
  IO8(0x3c37d) = IO8(0x3c37d) & 0x9f | (IO8(0x3c4a3) & 3) << 5;
  return;
}

/* @k10d compute_state_from_mode_index @ 0x000c8d18
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes new ae_values for two byte state variables based on a switch over a mode index
 *   and auxiliary flag bytes.
 * summary:
 *   The function reads a mode index from DAT_0003c440 and a base state byte from
 *   DAT_0003c382. It performs a large switch statement to compute new ae_values for
 *   DAT_0003c370 and DAT_0003c382, incorporating bits from DAT_0003c444, DAT_0003c3bd,
 *   DAT_0003c4de, and DAT_0003c4df. The final computed value is written back to
 *   DAT_0003c382, while DAT_0003c370 is updated in most cases. No external functions are
 *   called.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_state_from_mode_index(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3c382);
  switch(IO8(0x3c440)) {
  case 0:
    IO8(0x3c370) = 2;
    IO8(0x3c371) = IO8(0x3c371) & 0xe0 | IO8(0x3c444) & 0x1f;
    bVar1 = IO8(0x3c382) & 7 | IO8(0x3c444) << 3;
    if (((IO8(0x3c3bd) == '\x01') || (IO8(0x3c3bd) == '\x02')) || (IO8(0x3c3bd) == '\x03')) {
      bVar1 = bVar1 | 3;
    }
    break;
  case 1:
    IO8(0x3c370) = 3;
    IO8(0x3c371) = IO8(0x3c371) & 0xe0;
    bVar1 = IO8(0x3c382) & 7 | 3;
    break;
  case 2:
    IO8(0x3c370) = 5;
    bVar1 = IO8(0x3c382) | 1;
    break;
  case 3:
    IO8(0x3c370) = 4;
    bVar1 = IO8(0x3c382) | 2;
    break;
  case 4:
    IO8(0x3c370) = 7;
    break;
  case 5:
    IO8(0x3c370) = 6;
    break;
  case 6:
    IO8(0x3c370) = 0xf;
    bVar1 = IO8(0x3c382) | 3;
    break;
  case 7:
    IO8(0x3c370) = 0xd;
    break;
  case 8:
    IO8(0x3c370) = 8;
    if ((IO8(0x3c4de) & 1) == 0) {
      if ((IO8(0x3c4df) & 8) != 0) {
        IO8(0x3c370) = 0x10;
        bVar1 = IO8(0x3c382) | 1;
      }
    }
    else {
      IO8(0x3c370) = 9;
      bVar1 = IO8(0x3c382) | 1;
    }
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    IO8(0x3c370) = 10;
    bVar1 = IO8(0x3c382) | 3;
    break;
  case 0x11:
    IO8(0x3c370) = 0xb;
    if ((IO8(0x3c4de) & 1) == 0) {
      bVar1 = IO8(0x3c382) | 2;
      if ((IO8(0x3c4df) & 8) != 0) {
        IO8(0x3c370) = 0x11;
        bVar1 = IO8(0x3c382) | 3;
      }
    }
    else {
      IO8(0x3c370) = 0xc;
      bVar1 = IO8(0x3c382) | 3;
    }
    break;
  case 0xff:
    IO8(0x3c370) = 1;
    IO8(0x3c371) = IO8(0x3c371) & 0xe0 | IO8(0x3c444) + 4 & 0x1f;
    bVar1 = (IO8(0x3c444) + 4) * '\b' | IO8(0x3c382) & 7 | 3;
    break;
  default:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
  case 0x39:
  case 0x3a:
  case 0x3b:
  case 0x3c:
  case 0x3d:
  case 0x3e:
  case 0x3f:
  case 0x40:
  case 0x41:
  case 0x42:
  case 0x43:
  case 0x44:
  case 0x45:
  case 0x46:
  case 0x47:
  case 0x48:
  case 0x49:
  case 0x4a:
  case 0x4b:
  case 0x4c:
  case 0x4d:
  case 0x4e:
  case 0x4f:
  case 0x50:
  case 0x51:
  case 0x52:
  case 0x53:
  case 0x54:
  case 0x55:
  case 0x56:
  case 0x57:
  case 0x58:
  case 0x59:
  case 0x5a:
  case 0x5b:
  case 0x5c:
  case 0x5d:
  case 0x5e:
  case 0x5f:
  case 0x60:
  case 0x61:
  case 0x62:
  case 99:
  case 100:
  case 0x65:
  case 0x66:
  case 0x67:
  case 0x68:
  case 0x69:
  case 0x6a:
  case 0x6b:
  case 0x6c:
  case 0x6d:
  case 0x6e:
  case 0x6f:
  case 0x70:
  case 0x71:
  case 0x72:
  case 0x73:
  case 0x74:
  case 0x75:
  case 0x76:
  case 0x77:
  case 0x78:
  case 0x79:
  case 0x7a:
  case 0x7b:
  case 0x7c:
  case 0x7d:
  case 0x7e:
  case 0x7f:
  case 0x80:
  case 0x81:
  case 0x82:
  case 0x83:
  case 0x84:
  case 0x85:
  case 0x86:
  case 0x87:
  case 0x88:
  case 0x89:
  case 0x8a:
  case 0x8b:
  case 0x8c:
  case 0x8d:
  case 0x8e:
  case 0x8f:
  case 0x90:
  case 0x91:
  case 0x92:
  case 0x93:
  case 0x94:
  case 0x95:
  case 0x96:
  case 0x97:
  case 0x98:
  case 0x99:
  case 0x9a:
  case 0x9b:
  case 0x9c:
  case 0x9d:
  case 0x9e:
  case 0x9f:
  case 0xa0:
  case 0xa1:
  case 0xa2:
  case 0xa3:
  case 0xa4:
  case 0xa5:
  case 0xa6:
  case 0xa7:
  case 0xa8:
  case 0xa9:
  case 0xaa:
  case 0xab:
  case 0xac:
  case 0xad:
  case 0xae:
  case 0xaf:
  case 0xb0:
  case 0xb1:
  case 0xb2:
  case 0xb3:
  case 0xb4:
  case 0xb5:
  case 0xb6:
  case 0xb7:
  case 0xb8:
  case 0xb9:
  case 0xba:
  case 0xbb:
  case 0xbc:
  case 0xbd:
  case 0xbe:
  case 0xbf:
  case 0xc0:
  case 0xc1:
  case 0xc2:
  case 0xc3:
  case 0xc4:
  case 0xc5:
  case 0xc6:
  case 199:
  case 200:
  case 0xc9:
  case 0xca:
  case 0xcb:
  case 0xcc:
  case 0xcd:
  case 0xce:
  case 0xcf:
  case 0xd0:
  case 0xd1:
  case 0xd2:
  case 0xd3:
  case 0xd4:
  case 0xd5:
  case 0xd6:
  case 0xd7:
  case 0xd8:
  case 0xd9:
  case 0xda:
  case 0xdb:
  case 0xdc:
  case 0xdd:
  case 0xde:
  case 0xdf:
  case 0xe0:
  case 0xe1:
  case 0xe2:
  case 0xe3:
  case 0xe4:
  case 0xe5:
  case 0xe6:
  case 0xe7:
  case 0xe8:
  case 0xe9:
  case 0xea:
  case 0xeb:
  case 0xec:
  case 0xed:
  case 0xee:
  case 0xef:
  case 0xf0:
  case 0xf1:
  case 0xf2:
  case 0xf3:
  case 0xf4:
  case 0xf5:
  case 0xf6:
  case 0xf7:
  case 0xf8:
  case 0xf9:
  case 0xfa:
  case 0xfb:
  case 0xfc:
  case 0xfd:
  case 0xfe:
    IO8(0x3c370) = 3;
    IO8(0x3c371) = IO8(0x3c371) & 0xe0;
    bVar1 = IO8(0x3c382) & 7 | 3;
  }
  IO8(0x3c382) = bVar1;
  return;
}

/* @k10d set_status_flags_from_conditions @ 0x000c8e60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits 5, 6, and 7 of a status byte based on the ae_values of three other global
 *   variables.
 * summary:
 *   The function checks three global variables (DAT_0003c3ac, DAT_0003c3b5, DAT_0003c3bd)
 *   and conditionally sets bits 0x20, 0x80, and 0x40 in DAT_0003c371. It has no callees and
 *   only performs bitwise OR operations on these globals. The specific meaning of these
 *   flags is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_set_status_flags_from_conditions(void)

{
  if (IO8(0x3c3ac) == '\x01') {
    BITS8(0x3c371).b5 = 1;
  }
  if (IO8(0x3c3b5) == '\x01') {
    BITS8(0x3c371).b7 = 1;
  }
  if ((IO8(0x3c3bd) != '\0') && (IO8(0x3c3bd) != '\x04')) {
    BITS8(0x3c371).b6 = 1;
  }
  return;
}

/* @k10d pack_status_byte_fields @ 0x000c8e90
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Packs multiple 4-bit status fields from global variables into composite byte ae_values.
 * summary:
 *   The function reads several global variables (DAT_0003c471, DAT_0003c46d, DAT_0003c46e,
 *   DAT_0003c493, DAT_0003c492) and combines their lower 4 bits into higher-order nibbles
 *   of target globals (DAT_0003c37c, DAT_0003c384, DAT_0003c372, DAT_0003c38d,
 *   DAT_0003c38e). It applies specific conditional overrides for certain ae_values (e.g., -1,
 *   0x12, 0x15) and sets flag bits based on other global states (DAT_0003c589,
 *   DAT_0003c193, DAT_0003c004). It also sets DAT_0003c37b to specific constants (0xf3,
 *   0x9c, 0xfc) based on the value of DAT_0003c440.
 * @end */
void __attribute__((noinline, noipa)) ae_pack_status_byte_fields(void)

{
  signed char cVar1;
  byte bVar2;
  
  IO8(0x3c37c) = IO8(0x3c471) & 0xf;
  bVar2 = IO8(0x3c384) & 0xf;
  IO8(0x3c384) = bVar2 | IO8(0x3c471) << 4;
  if ((IO8(0x3c471) == 0) &&
     ((((BITS8(0x3c127).b1 != 0) || ((BITS8(0x3c127).b0 != 0))) || (IO8(0x3c440) == 0x11)))) {
    IO8(0x3c37c) = 1;
    IO8(0x3c384) = bVar2 | 0x10;
  }
  switch(IO8(0x3c46d)) {
  case 0:
    cVar1 = '\0';
    break;
  case 1:
    cVar1 = '\x01';
    break;
  case 2:
    cVar1 = '\x02';
    break;
  case 3:
    cVar1 = '\x03';
    break;
  case 4:
    cVar1 = '\x04';
    break;
  case 5:
    cVar1 = '\x05';
    break;
  case 6:
    cVar1 = '\x06';
    break;
  case 7:
    cVar1 = '\a';
    break;
  case 8:
    cVar1 = '\b';
    break;
  case 9:
    cVar1 = '\t';
    break;
  case 10:
    cVar1 = '\n';
    if ((BITS8(0x3c129).b0 != 0)) {
      cVar1 = '\0';
    }
    break;
  default:
    cVar1 = '\0';
  }
  IO8(0x3c37c) = IO8(0x3c37c) | cVar1 << 4;
  switch(IO8(0x3c46e)) {
  case 0:
    bVar2 = 0;
    break;
  case 1:
    bVar2 = 1;
    break;
  case 2:
    bVar2 = 2;
    break;
  case 3:
    bVar2 = 3;
    break;
  case 4:
    bVar2 = 4;
    break;
  case 5:
    bVar2 = 5;
    break;
  case 6:
    bVar2 = 6;
    break;
  case 7:
    bVar2 = 7;
    break;
  case 8:
    bVar2 = 8;
    break;
  case 9:
    bVar2 = 9;
    break;
  case 10:
    bVar2 = 10;
    break;
  default:
    bVar2 = 0;
  }
  IO8(0x3c372) = IO8(0x3c471) & 0xf | bVar2 << 4;
  IO8(0x3c38d) = IO8(0x3c493) << 4;
  if (IO8(0x3c493) == 0xff) {
    IO8(0x3c38d) = 0xf0;
  }
  if (IO8(0x3c493) == '\x12') {
    IO8(0x3c38d) = 0xb0;
  }
  if (IO8(0x3c493) == '\x15') {
    IO8(0x3c38d) = 0xc0;
  }
  IO8(0x3c38d) = IO8(0x3c38d) | bVar2;
  IO8(0x3c38e) = IO8(0x3c38e) & 0xc0 | IO8(0x3c492) & 0x3f;
  if (IO8(0x3c492) == 0xff) {
    IO8(0x3c38e) = IO8(0x3c38e) | 0x3f;
  }
  if ((BITS8(0x3c589).b0 == 0)) {
    if ((BITS8(0x3c193).b0 == 0)) {
      if ((BITS8(0x3c004).b1 == 0)) {
        IO8(0x3c38e) = IO8(0x3c38e) & 0x3f;
      }
      else {
        IO8(0x3c38e) = IO8(0x3c38e) & 0x3f | 0x40;
      }
    }
    else {
      IO8(0x3c38e) = IO8(0x3c38e) & 0x3f | 0x80;
    }
  }
  else {
    IO8(0x3c38e) = IO8(0x3c38e) | 0xc0;
  }
  if (IO8(0x3c440) == 1) {
    IO8(0x3c37b) = 0xf3;
  }
  else if (((IO8(0x3c440) == 8) && ((BITS8(0x3c4df).b3 != 0))) ||
          (((IO8(0x3c440) == 0) || ((IO8(0x3c440) == 6 || (IO8(0x3c440) == 2))) ||
           (((IO8(0x3c440) == 3) || (IO8(0x3c440) == 7)) || (IO8(0x3c440) == 8))))) {
    IO8(0x3c37b) = 0x9c;
  }
  else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
    if (IO8(0x3c440) == 0x11) {
      IO8(0x3c37b) = 0xfc;
    }
    else {
      IO8(0x3c37b) = 0x9c;
    }
  }
  else {
    IO8(0x3c37b) = 0xfc;
  }
  return;
}
