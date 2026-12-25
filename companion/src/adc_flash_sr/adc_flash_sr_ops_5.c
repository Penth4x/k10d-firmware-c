/* adc_flash_sr_ops_5.c - Companion ADC/Flash/SR Part 5 (0xdc2da..0xdd620)
 * Consolidated from 26 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d clamp_accumulated_values @ 0x000dc2da
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Adds deltas to two accumulators, clamps them within min/max bounds, and sets flags on
 *   adjustment.
 * summary:
 *   The function performs 32-bit additions on _DAT_0003c894 and _DAT_0003c898 using deltas
 *   from _DAT_0003c820 and _DAT_0003c824. It processes these ae_values through a series of
 *   arithmetic helper functions (abs_uint_via_helper, multiply_two_floats_000f7a44,
 *   normalize_double_precision, multiply_two_floats_000f76e4, compute_scaled_offset) to
 *   compute clamped results stored in _DAT_0003c828 and _DAT_0003c82c. If the results
 *   exceed bounds defined by _DAT_0003f380-0x0003f386 (scaled by 0x100), it sets bits in
 *   DAT_0003c805 and recalculates the accumulator.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_accumulated_values(void)

{
  byte bVar1;
  byte bVar2;
  undefined8 uVar3;
  undefined8 uVar4;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  bVar1 = CARRY4(IO32(0x3c894),IO32(0x3c820));
  IO32(0x3c894) = IO32(0x3c894) + IO32(0x3c820);
  bVar2 = IO32(0x3c894) == 0;
  uVar3 = abs_uint_via_helper(IO32(0x3c894));
  uVar4 = abs_uint_via_helper(IO32(0x3c860));
  uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                       (int)uVar4);
  uVar3 = normalize_double_precision((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40e00000,0);
  uVar3 = multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
  compute_scaled_offset((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x41dfffff,0xffc00000);
  if ((bVar1 | bVar2) != 1) {
    uVar3 = 0x41dfffffffc00000;
  }
  uStack_20 = (undefined4)((ulonglong)uVar3 >> 0x20);
  uStack_1c = (undefined4)uVar3;
  compute_scaled_offset(uStack_20,uStack_1c,0xc1dfffff,0xffc00000);
  if (bVar1 != 0) {
    uVar3 = 0xc1dfffffffc00000;
  }
  uStack_20 = (undefined4)((ulonglong)uVar3 >> 0x20);
  uStack_1c = (undefined4)uVar3;
  IO32(0x3c828) = normalize_fixed_point_value(uStack_20,uStack_1c);
  bVar1 = CARRY4(IO32(0x3c898),IO32(0x3c824));
  IO32(0x3c898) = IO32(0x3c898) + IO32(0x3c824);
  bVar2 = IO32(0x3c898) == 0;
  uVar3 = abs_uint_via_helper(IO32(0x3c898));
  uVar4 = abs_uint_via_helper(IO32(0x3c864));
  uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                       (int)uVar4);
  uVar3 = normalize_double_precision((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40e00000,0);
  uVar3 = multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
  compute_scaled_offset((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x41dfffff,0xffc00000);
  if ((bVar1 | bVar2) != 1) {
    uVar3 = 0x41dfffffffc00000;
  }
  uStack_20 = (undefined4)((ulonglong)uVar3 >> 0x20);
  uStack_1c = (undefined4)uVar3;
  compute_scaled_offset(uStack_20,uStack_1c,0xc1dfffff,0xffc00000);
  if (bVar1 != 0) {
    uVar3 = 0xc1dfffffffc00000;
  }
  uStack_20 = (undefined4)((ulonglong)uVar3 >> 0x20);
  uStack_1c = (undefined4)uVar3;
  IO32(0x3c82c) = normalize_fixed_point_value(uStack_20,uStack_1c);
  if (IO16(0x3f382) * 0x100 < IO32(0x3c828)) {
    BITS8(0x3c805).b1 = 1;
    IO32(0x3c828) = IO16(0x3f382) * 0x100;
    uVar3 = abs_uint_via_helper(__frv_reg_unset(4));
    uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
    uVar4 = abs_uint_via_helper(IO32(0x3c860));
    multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                 (int)uVar4);
    IO32(0x3c894) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  }
  if (IO32(0x3c828) < IO16(0x3f380) * 0x100) {
    BITS8(0x3c805).b0 = 1;
    IO32(0x3c828) = IO16(0x3f380) * 0x100;
    uVar3 = abs_uint_via_helper(__frv_reg_unset(4));
    uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
    uVar4 = abs_uint_via_helper(IO32(0x3c860));
    multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                 (int)uVar4);
    IO32(0x3c894) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  }
  if (IO16(0x3f386) * 0x100 < IO32(0x3c82c)) {
    BITS8(0x3c805).b3 = 1;
    IO32(0x3c82c) = IO16(0x3f386) * 0x100;
    uVar3 = abs_uint_via_helper(__frv_reg_unset(4));
    uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
    uVar4 = abs_uint_via_helper(IO32(0x3c864));
    multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                 (int)uVar4);
    IO32(0x3c898) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  }
  if (IO32(0x3c82c) < IO16(0x3f384) * 0x100) {
    BITS8(0x3c805).b2 = 1;
    IO32(0x3c82c) = IO16(0x3f384) * 0x100;
    uVar3 = abs_uint_via_helper(__frv_reg_unset(4));
    uVar3 = multiply_doubles_compact((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,0x40f00000,0);
    uVar4 = abs_uint_via_helper(IO32(0x3c864));
    multiply_doubles((int)((ulonglong)uVar3 >> 0x20),(int)uVar3,(int)((ulonglong)uVar4 >> 0x20),
                 (int)uVar4);
    IO32(0x3c898) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  }
  return;
}


/* @k10d update_two_offset_values @ 0x000dc5ac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes two deltas via divide_two_integers based on a threshold and adds them to two
 *   stored offsets.
 * summary:
 *   Selects one of three DAT_0003f3xx parameters based on whether DAT_0003c564 is below
 *   0x54, below 100, or above. Calls divide_two_integers twice with that parameter to
 *   produce ae_values stored at DAT_0003c850 and DAT_0003c858. Computes differences against
 *   DAT_0003c828 and DAT_0003c82c, stores them at DAT_0003c830/834/880, and increments
 *   DAT_0003c854 and DAT_0003c85c by those differences.
 * @end */
void __attribute__((noinline, noipa)) afs_update_two_offset_values(void)

{
  if (IO8(0x3c564) < 100) {
    if (IO8(0x3c564) < 0x54) {
      IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f3b4));
      IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f3b4));
    }
    else {
      IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f3b2));
      IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f3b2));
    }
  }
  else {
    IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f39e));
    IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f39e));
  }
  IO32(0x3c830) = IO32(0x3c828) - IO32(0x3c850);
  IO32(0x3c834) = IO32(0x3c82c) - IO32(0x3c858);
  IO32(0x3c880) = IO32(0x3c834);
  IO32(0x3c854) = IO32(0x3c854) + (IO32(0x3c828) - IO32(0x3c850));
  IO32(0x3c85c) = IO32(0x3c85c) + IO32(0x3c834);
  return;
}


/* @k10d clamp_and_flag_range_limits @ 0x000dc68e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Compares limit ae_values against scaled thresholds, updates the limits, and sets
 *   corresponding bits in a status word.
 * summary:
 *   The function performs six comparisons between ae_values at 0x0003f380-0x0003f386 (scaled
 *   by 0x100) and limit ae_values at 0x0003c830, 0x0003c834, and 0x0003c880. When a limit is
 *   outside the scaled range, it updates the limit to the scaled value and sets a specific
 *   bit (1, 2, 4, or 8) in the status word at 0x0003c805. No callees are invoked; the
 *   function only reads and writes to these global variables.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_and_flag_range_limits(void)

{
  if (IO16(0x3f382) * 0x100 < IO32(0x3c830)) {
    BITS8(0x3c805).b1 = 1;
    IO32(0x3c830) = IO16(0x3f382) * 0x100;
  }
  if (IO32(0x3c830) < IO16(0x3f380) * 0x100) {
    BITS8(0x3c805).b0 = 1;
    IO32(0x3c830) = IO16(0x3f380) * 0x100;
  }
  if (IO16(0x3f386) * 0x100 < IO32(0x3c834)) {
    BITS8(0x3c805).b3 = 1;
    IO32(0x3c834) = IO16(0x3f386) * 0x100;
  }
  if (IO32(0x3c834) < IO16(0x3f384) * 0x100) {
    BITS8(0x3c805).b2 = 1;
    IO32(0x3c834) = IO16(0x3f384) * 0x100;
  }
  if (IO16(0x3f386) * 0x100 < IO32(0x3c880)) {
    BITS8(0x3c805).b3 = 1;
    IO32(0x3c880) = IO16(0x3f386) * 0x100;
  }
  if (IO32(0x3c880) < IO16(0x3f384) * 0x100) {
    BITS8(0x3c805).b2 = 1;
    IO32(0x3c880) = IO16(0x3f384) * 0x100;
  }
  return;
}


/* @k10d call_two_unnamed_helpers @ 0x000dc710
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes two unnamed helper functions, passing three consecutive 16-bit ae_values to the
 *   second.
 * summary:
 *   The function has no local logic. It calls accumulate_three_fixed_point_values with no
 *   arguments, then calls dispatch_three_subcalls with three 16-bit ae_values loaded from
 *   DAT_0003c81a, DAT_0003c81c, and DAT_0003c81e. No side effects or flags are visible in
 *   this function itself.
 * @end */
void __attribute__((noinline, noipa)) afs_call_two_unnamed_helpers(void)

{
  afs_accumulate_three_fixed_point_values();
  afs_dispatch_three_subcalls((int)IO16(0x3c81a),(int)IO16(0x3c81c),(int)IO16(0x3c81e));
  return;
}


/* @k10d accumulate_three_fixed_point_values @ 0x000dc736
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Accumulates three separate fixed-point ae_values using a shared helper and stores the
 *   results in global variables.
 * summary:
 *   The function performs three nearly identical blocks of arithmetic. In each block, it
 *   computes a delta from two global variables, adds it to an accumulator, calls
 *   divide_two_integers with the scaled accumulator and a parameter, and then performs a
 *   fixed-point multiplication and addition sequence. The final result of each block is
 *   stored in a distinct global variable (DAT_0003c81a, DAT_0003c81c, DAT_0003c81e). The
 *   function also updates several other global variables (DAT_0003c868, DAT_0003c870,
 *   DAT_0003c878, DAT_0003f570, DAT_0003f574, DAT_0003f578) as part of the state management
 *   for these calculations.
 * @end */
void __attribute__((noinline, noipa)) afs_accumulate_three_fixed_point_values(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  
  iVar3 = IO32(0x3c830) + IO16(0x3c814) * -0x100;
  IO32(0x3c868) = IO32(0x3c868) + iVar3;
  iVar2 = divide_two_integers(IO32(0x3c868) * 0x100,(int)IO16(0x3f3a2));
  iVar1 = (int)IO16(0x3f3a4) * (iVar3 - IO32(0x3c86c));
  iVar1 = (int)IO16(0x3f3a0) * (((int)(iVar1 + ((uint)(iVar1 >> 7) >> 0x18)) >> 8) + iVar3 + iVar2);
  iVar1 = iVar1 + ((uint)(iVar1 >> 7) >> 0x18);
  IO16(0x3c81a) = (undefined2)((iVar1 >> 8) + ((uint)(iVar1 >> 0xf) >> 0x18) >> 8);
  IO32(0x3c86c) = IO32(0x3f570);
  iVar4 = IO32(0x3c834) + IO16(0x3c816) * -0x100;
  IO32(0x3c870) = IO32(0x3c870) + iVar4;
  IO32(0x3f570) = iVar3;
  iVar2 = divide_two_integers(IO32(0x3c870) * 0x100,(int)IO16(0x3f3a8));
  iVar1 = (int)IO16(0x3f3aa) * (iVar4 - IO32(0x3c874));
  iVar1 = (int)IO16(0x3f3a6) * (((int)(iVar1 + ((uint)(iVar1 >> 7) >> 0x18)) >> 8) + iVar4 + iVar2);
  iVar1 = iVar1 + ((uint)(iVar1 >> 7) >> 0x18);
  IO16(0x3c81c) = (undefined2)((iVar1 >> 8) + ((uint)(iVar1 >> 0xf) >> 0x18) >> 8);
  IO32(0x3c874) = IO32(0x3f574);
  iVar3 = IO32(0x3c880) + IO16(0x3c818) * -0x100;
  IO32(0x3c878) = IO32(0x3c878) + iVar3;
  IO32(0x3f574) = iVar4;
  iVar2 = divide_two_integers(IO32(0x3c878) * 0x100,(int)IO16(0x3f3ae));
  iVar1 = (int)IO16(0x3f38e) * (iVar3 - IO32(0x3c87c));
  iVar1 = (int)IO16(0x3f3ac) * (((int)(iVar1 + ((uint)(iVar1 >> 7) >> 0x18)) >> 8) + iVar3 + iVar2);
  iVar1 = iVar1 + ((uint)(iVar1 >> 7) >> 0x18);
  IO16(0x3c81e) = (short)((iVar1 >> 8) + ((uint)(iVar1 >> 0xf) >> 0x18) >> 8);
  IO32(0x3c87c) = IO32(0x3f578);
  IO32(0x3f578) = iVar3;
  return;
}


/* @k10d shift_two_globals_left_eight @ 0x000dc8e6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Left-shifts two 16-bit globals by 8 bits and stores the results into two other globals.
 * summary:
 *   The function reads _DAT_0003c814 and _DAT_0003c816, casts them to int, shifts each left
 *   by 8 bits, and writes the results to _DAT_0003c828 and _DAT_0003c82c respectively. No
 *   MMIO, no callees, no branching. The role of these specific globals is not determinable
 *   from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_shift_two_globals_left_eight(void)

{
  IO32(0x3c828) = (int)IO16(0x3c814) << 8;
  IO32(0x3c82c) = (int)IO16(0x3c816) << 8;
  return;
}


/* @k10d FUN_000dc908 @ 0x000dc908
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_compute_pid_loop_and_store(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
  uVar1 = abs_uint_via_helper(IO32(0x3c828));
  uVar1 = multiply_doubles_compact((int)((ulonglong)uVar1 >> 0x20),(int)uVar1,0x40f00000,0);
  uVar2 = abs_uint_via_helper(IO32(0x3c860));
  multiply_doubles((int)((ulonglong)uVar1 >> 0x20),(int)uVar1,(int)((ulonglong)uVar2 >> 0x20),(int)uVar2
              );
  IO32(0x3c894) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  uVar1 = abs_uint_via_helper(IO32(0x3c82c));
  uVar1 = multiply_doubles_compact((int)((ulonglong)uVar1 >> 0x20),(int)uVar1,0x40f00000,0);
  uVar2 = abs_uint_via_helper(IO32(0x3c864));
  multiply_doubles((int)((ulonglong)uVar1 >> 0x20),(int)uVar1,(int)((ulonglong)uVar2 >> 0x20),(int)uVar2
              );
  IO32(0x3c898) = normalize_fixed_point_value(__frv_reg_unset(4), __frv_reg_unset(5));
  return;
}


/* @k10d step_toward_target_values @ 0x000dc9bc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Increments or decrements three state variables by one to approach target ae_values, then
 *   shifts them left by 8 bits into output globals.
 * summary:
 *   If param_1 is zero, the function initializes three state variables (_DAT_0003f596,
 *   _DAT_0003f598, _DAT_0003f59a) from source globals (_DAT_0003c814, _DAT_0003c816,
 *   _DAT_0003c818). Otherwise, it adjusts each state variable by +1 or -1 to move it toward
 *   the corresponding target parameter (param_2, param_3, param_4). Finally, it writes the
 *   shifted ae_values (<< 8) to output globals _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_step_toward_target_values(int param_1,int param_2,int param_3,int param_4)

{
  if (param_1 == 0) {
    IO16(0x3f596) = IO16(0x3c814);
    IO16(0x3f598) = IO16(0x3c816);
    IO16(0x3f59a) = IO16(0x3c818);
  }
  else {
    if (IO16(0x3f596) != param_2) {
      if (IO16(0x3f596) < param_2) {
        IO16(0x3f596) = IO16(0x3f596) + 1;
      }
      else {
        IO16(0x3f596) = IO16(0x3f596) + -1;
      }
    }
    if (IO16(0x3f598) != param_3) {
      if (IO16(0x3f598) < param_3) {
        IO16(0x3f598) = IO16(0x3f598) + 1;
      }
      else {
        IO16(0x3f598) = IO16(0x3f598) + -1;
      }
    }
    if (IO16(0x3f59a) != param_4) {
      if (IO16(0x3f59a) < param_4) {
        IO16(0x3f59a) = IO16(0x3f59a) + 1;
      }
      else {
        IO16(0x3f59a) = IO16(0x3f59a) + -1;
      }
    }
  }
  IO32(0x3c830) = (int)IO16(0x3f596) << 8;
  IO32(0x3c834) = (int)IO16(0x3f598) << 8;
  IO32(0x3c880) = (int)IO16(0x3f59a) << 8;
  return;
}


/* @k10d store_shifted_params_to_globals @ 0x000dca78
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Stores three parameters left-shifted by 8 bits into three global variables.
 * summary:
 *   The function takes three integer parameters and writes each, shifted left by 8 bits, to
 *   distinct global variables at 0x0003c830, 0x0003c834, and 0x0003c880. It performs no
 *   other operations and has no callees. The role of these globals is not determinable from
 *   the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_store_shifted_params_to_globals(int param_1,int param_2,int param_3)

{
  IO32(0x3c830) = param_1 << 8;
  IO32(0x3c834) = param_2 << 8;
  IO32(0x3c880) = param_3 << 8;
  return;
}


/* @k10d step_3d_offset_by_table @ 0x000dcb8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Steps a 3D offset vector by a table-indexed factor and stores the scaled result.
 * summary:
 *   When param_1 is zero, it initializes a counter and three offset deltas from globals at
 *   0x0003c814-0x0003c818 minus the input parameters. It then increments the counter up to
 *   0x3d, looks up a short factor from a table at 0x000fc390, and applies a fixed-point
 *   multiplication (factor/256) to each delta, accumulating the result. The final
 *   accumulated ae_values are left-shifted by 8 and written to globals at 0x0003c830,
 *   0x0003c834, and 0x0003c880. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_step_3d_offset_by_table(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (param_1 == 0) {
    IO8(0x3f5b6) = 0;
    IO16(0x3f5aa) = IO16(0x3c814);
    IO16(0x3f5ac) = IO16(0x3c816);
    IO16(0x3f5ae) = IO16(0x3c818);
    IO16(0x3f5b0) = (short)((IO16(0x3c814) - param_2) / 2);
    IO16(0x3f5b2) = (short)((IO16(0x3c816) - param_3) / 2);
    IO16(0x3f5b4) = (short)((IO16(0x3c818) - param_4) / 2);
  }
  if (IO8(0x3f5b6) < 0x3d) {
    iVar1 = (int)(short)(&DAT_000fc390)[IO8(0x3f5b6)];
    param_2 = (int)(short)(IO16(0x3f5b0) +
                          (short)(IO16(0x3f5b0) * iVar1 +
                                  ((uint)(IO16(0x3f5b0) * iVar1 >> 7) >> 0x18) >> 8));
    param_3 = (int)(short)(IO16(0x3f5b2) +
                          (short)(IO16(0x3f5b2) * iVar1 +
                                  ((uint)(IO16(0x3f5b2) * iVar1 >> 7) >> 0x18) >> 8));
    param_4 = (int)(short)(IO16(0x3f5b4) +
                          (short)(IO16(0x3f5b4) * iVar1 +
                                  ((uint)(IO16(0x3f5b4) * iVar1 >> 7) >> 0x18) >> 8));
    IO8(0x3f5b6) = IO8(0x3f5b6) + 1;
  }
  IO32(0x3c830) = param_2 << 8;
  IO32(0x3c834) = param_3 << 8;
  IO32(0x3c880) = param_4 << 8;
  return;
}


/* @k10d copy_three_words_if_flag_clear @ 0x000dcca0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies three 16-bit ae_values from DAT_0003c814 into DAT_0003f558 when bit 4 of
 *   DAT_0003f55e is clear.
 * summary:
 *   Checks bit 4 (0x10) of the global DAT_0003f55e. If that bit is not set, it copies three
 *   consecutive 16-bit words from DAT_0003c814, DAT_0003c816, and DAT_0003c818 into
 *   DAT_0003f558, DAT_0003f55a, and DAT_0003f55c respectively. No other side effects or
 *   callees are present.
 * @end */
void __attribute__((noinline, noipa)) afs_copy_three_words_if_flag_clear(void)

{
  if ((BITS8(0x3f55e).b4 == 0)) {
    IO16(0x3f558) = IO16(0x3c814);
    IO16(0x3f55a) = IO16(0x3c816);
    IO16(0x3f55c) = IO16(0x3c818);
  }
  return;
}


/* @k10d apply_fixed_point_transform @ 0x000dccd4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Applies a fixed-point arithmetic transform to three input ae_values using a lookup table
 *   and stores the results.
 * summary:
 *   The function performs a series of fixed-point multiplications and additions on param_2,
 *   param_3, and param_4. It uses a lookup table at 0xfc40a indexed by a counter in
 *   _DAT_0003f5c4. The results are stored in _DAT_0003c830, _DAT_0003c834, and
 *   _DAT_0003c880, each shifted left by 8 bits. It also updates a state flag in
 *   DAT_0003f55e.
 * @end */
void __attribute__((noinline, noipa)) afs_apply_fixed_point_transform(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (param_1 == 0) {
    IO16(0x3f5c4) = 0;
    IO16(0x3f5b8) = IO16(0x3c814);
    IO16(0x3f5ba) = IO16(0x3c816);
    IO16(0x3f5bc) = IO16(0x3c818);
    IO16(0x3f5be) = (short)param_2 - IO16(0x3c814);
    IO16(0x3f5c0) = (short)param_3 - IO16(0x3c816);
    IO16(0x3f5c2) = (short)param_4 - IO16(0x3c818);
    BITS8(0x3f55e).b5 = 1;
  }
  if (IO16(0x3f5c4) < 0x3c) {
    IO16(0x3f5c4) = IO16(0x3f5c4) + IO16(0x3c884);
    iVar1 = (int)*(const short *)(0xfc40a + (uint)IO16(0x3f5c4) * 2);
    param_2 = (int)(short)(IO16(0x3f5b8) +
                          (short)(IO16(0x3f5be) * iVar1 +
                                  ((uint)(IO16(0x3f5be) * iVar1 >> 7) >> 0x18) >> 8));
    param_3 = (int)(short)(IO16(0x3f5ba) +
                          (short)(IO16(0x3f5c0) * iVar1 +
                                  ((uint)(IO16(0x3f5c0) * iVar1 >> 7) >> 0x18) >> 8));
    param_4 = (int)(short)(IO16(0x3f5bc) +
                          (short)(IO16(0x3f5c2) * iVar1 +
                                  ((uint)(IO16(0x3f5c2) * iVar1 >> 7) >> 0x18) >> 8));
  }
  else {
    IO8(0x3f55e) = IO8(0x3f55e) & 0xcf;
  }
  IO32(0x3c830) = param_2 << 8;
  IO32(0x3c834) = param_3 << 8;
  IO32(0x3c880) = param_4 << 8;
  return;
}


/* @k10d step_linear_interpolation @ 0x000dcdfa
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the next point in a linear interpolation sequence and stores the result in
 *   global variables.
 * summary:
 *   The function maintains a state machine in DAT_0003f5d2. On the first call (param_1 ==
 *   0), it initializes the start point from globals and calculates the delta from the
 *   provided end point. On subsequent calls, it increments the step counter and calculates
 *   the current position using fixed-point arithmetic (multiplying the delta by the step
 *   index and dividing by 256). The resulting x, y, and z coordinates are stored in
 *   DAT_0003c830, DAT_0003c834, and DAT_0003c880 with an 8-bit left shift.
 * @end */
void __attribute__((noinline, noipa)) afs_step_linear_interpolation(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  
  if (param_1 == 0) {
    IO8(0x3f5d2) = 0;
    IO16(0x3f5c6) = IO16(0x3c814);
    IO16(0x3f5c8) = IO16(0x3c816);
    IO16(0x3f5ca) = IO16(0x3c818);
    IO16(0x3f5cc) = (short)param_2 - IO16(0x3c814);
    IO16(0x3f5ce) = (short)param_3 - IO16(0x3c816);
    IO16(0x3f5d0) = (short)param_4 - IO16(0x3c818);
  }
  if (IO8(0x3f5d2) < 0x22) {
    iVar1 = (int)(short)(&DAT_000fc484)[IO8(0x3f5d2)];
    param_2 = (int)(short)(IO16(0x3f5c6) +
                          (short)(IO16(0x3f5cc) * iVar1 +
                                  ((uint)(IO16(0x3f5cc) * iVar1 >> 7) >> 0x18) >> 8));
    param_3 = (int)(short)(IO16(0x3f5c8) +
                          (short)(IO16(0x3f5ce) * iVar1 +
                                  ((uint)(IO16(0x3f5ce) * iVar1 >> 7) >> 0x18) >> 8));
    param_4 = (int)(short)(IO16(0x3f5ca) +
                          (short)(IO16(0x3f5d0) * iVar1 +
                                  ((uint)(IO16(0x3f5d0) * iVar1 >> 7) >> 0x18) >> 8));
    IO8(0x3f5d2) = IO8(0x3f5d2) + 1;
  }
  IO32(0x3c830) = param_2 << 8;
  IO32(0x3c834) = param_3 << 8;
  IO32(0x3c880) = param_4 << 8;
  return;
}


/* @k10d compute_scaled_values @ 0x000dcf0c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects a pair of coefficients based on flag bits and computes two scaled products into
 *   global variables.
 * summary:
 *   The function initializes two global variables (_DAT_0003f544, _DAT_0003f546) to 0x1498,
 *   then conditionally overwrites them with 0xa4c, 0x1ee4, or 0x10d/0x100 based on bits in
 *   DAT_0003c127, DAT_0003c80f, DAT_0003f362, and DAT_0003c805. It then calculates two
 *   8-bit scaled products using DAT_0003c808, DAT_0003f364, and DAT_0003f366, storing the
 *   results in _DAT_0003c860 and _DAT_0003c864. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) afs_compute_scaled_values(void)

{
  IO16(0x3f544) = 0x1498;
  IO16(0x3f546) = 0x1498;
  if ((BITS8(0x3c127).b3 == 0)) {
    if ((IO8(0x3c80f) & 3) == 0) {
      IO16(0x3f544) = 0xa4c;
      IO16(0x3f546) = 0xa4c;
    }
    if ((IO8(0x3c80f) & 3) == 2) {
      IO16(0x3f544) = 0x1ee4;
      IO16(0x3f546) = 0x1ee4;
    }
  }
  if (((BITS8(0x3f362).b4 != 0)) && ((BITS8(0x3c805).b6 != 0))) {
    IO16(0x3f544) = 0x10d;
    IO16(0x3f546) = 0x100;
  }
  IO32(0x3c860) = ((uint)IO16(0x3c808) * (uint)IO16(0x3f544) >> 8) * (uint)IO16(0x3f364) >> 8;
  IO32(0x3c864) = ((uint)IO16(0x3c808) * (uint)IO16(0x3f546) >> 8) * (uint)IO16(0x3f366) >> 8;
  return;
}


/* @k10d clamp_and_store_short_value @ 0x000dcfac
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads a value, transforms it, clamps it to [10, 800], and stores the result as a short
 *   in DAT_0003c808.
 * summary:
 *   Calls ae_compute_value_from_flag_bits to get an initial value, adds 4, and passes the
 *   result with a second argument of 8 to divide_two_integers. The return value is clamped
 *   to a minimum of 10 and a maximum of 800. The final clamped value is truncated to a
 *   short and written to the global variable DAT_0003c808. The specific meaning of the
 *   value or the global variable is not determinable from the provided pseudocode and
 *   callees.
 * @end */
void __attribute__((noinline, noipa)) afs_clamp_and_store_short_value(void)

{
  int iVar1;
  
  iVar1 = ae_compute_value_from_flag_bits();
  iVar1 = divide_two_integers(iVar1 + 4,8);
  if (800 < iVar1) {
    iVar1 = 800;
  }
  if (iVar1 < 10) {
    iVar1 = 10;
  }
  IO16(0x3c808) = (short)iVar1;
  return;
}


/* @k10d return_zero_stub_000dcfda @ 0x000dcfda
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the constant value 0 with no side effects.
 * summary:
 *   The function contains only a return statement that yields 0. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is a trivial stub or
 *   placeholder.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_return_zero_stub(void)

{
  return 0;
}


/* @k10d update_flag_and_counters @ 0x000dcfde
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets bits 4 and 5 in a status word based on paired bit conditions and threshold
 *   comparisons.
 * summary:
 *   The function checks if specific pairs of bits (0,1 and 2,3) are set in DAT_0003c805 and
 *   sets bit 4 (0x10) if so. It then compares ae_values in DAT_0003f36e against differences of
 *   other globals, incrementing counters (DAT_0003c88a-d) and setting bit 5 (0x20) if the
 *   counter exceeds DAT_0003f36f. Finally, it updates two global pointers/ae_values.
 * @end */
void __attribute__((noinline, noipa)) afs_update_flag_and_counters(void)

{
  if (((BITS8(0x3c805).b0 != 0)) && ((BITS8(0x3c805).b1 != 0))) {
    BITS8(0x3c805).b4 = 1;
  }
  if (((BITS8(0x3c805).b2 != 0)) && ((BITS8(0x3c805).b3 != 0))) {
    BITS8(0x3c805).b4 = 1;
  }
  if (((short)(ushort)IO8(0x3f36e) < (short)(IO16(0x3c814) - IO16(0x3c890))) &&
     (IO8(0x3c88b) = IO8(0x3c88b) + 1, IO8(0x3f36f) < IO8(0x3c88b))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(IO16(0x3c814) - IO16(0x3c890)) < (short)-(ushort)IO8(0x3f36e)) &&
     (IO8(0x3c88a) = IO8(0x3c88a) + 1, IO8(0x3f36f) < IO8(0x3c88a))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(ushort)IO8(0x3f36e) < (short)(IO16(0x3c816) - IO16(0x3c892))) &&
     (IO8(0x3c88d) = IO8(0x3c88d) + 1, IO8(0x3f36f) < IO8(0x3c88d))) {
    BITS8(0x3c805).b5 = 1;
  }
  if (((short)(IO16(0x3c816) - IO16(0x3c892)) < (short)-(ushort)IO8(0x3f36e)) &&
     (IO8(0x3c88c) = IO8(0x3c88c) + 1, IO8(0x3f36f) < IO8(0x3c88c))) {
    BITS8(0x3c805).b5 = 1;
  }
  IO16(0x3c890) = IO16(0x3c814);
  IO16(0x3c892) = IO16(0x3c816);
  return;
}


/* @k10d update_range_overflow_flags @ 0x000dd0c6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits 0x40 and 0x80 in a status word if input ae_values exceed signed bounds, and
 *   toggles a related flag based on those results.
 * summary:
 *   The function compares two signed ae_values (_DAT_0003f36a) against upper and lower bounds
 *   (_DAT_0003c820, _DAT_0003c824). If the value is outside the range, it sets bit 0x40 or
 *   0x80 in DAT_0003c80f. It then checks bit 0x10 of DAT_0003f362; if set, it sets or
 *   clears bit 0x40 of DAT_0003c805 depending on whether the overflow flags were triggered.
 *   No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_update_range_overflow_flags(void)

{
  if ((unsigned long)IO16(0x3f36a) < IO32(0x3c820)) {
    BITS8(0x3c80f).b6 = 1;
  }
  if (IO32(0x3c820) < -(unsigned long)IO16(0x3f36a)) {
    BITS8(0x3c80f).b6 = 1;
  }
  if ((unsigned long)IO16(0x3f36a) < IO32(0x3c824)) {
    BITS8(0x3c80f).b7 = 1;
  }
  if (IO32(0x3c824) < -(unsigned long)IO16(0x3f36a)) {
    BITS8(0x3c80f).b7 = 1;
  }
  if ((BITS8(0x3f362).b4 != 0)) {
    if (((BITS8(0x3c80f).b6 == 0)) && ((BITS8(0x3c80f).b7 == 0))) {
      BITS8(0x3c805).b6 = 1;
    }
    else {
      BITS8(0x3c805).b6 = 0;
    }
  }
  return;
}


/* @k10d update_status_byte_from_flags @ 0x000dd122
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Maps bits from DAT_0003c805 and DAT_0003c804 into a status byte at DAT_0003f568.
 * summary:
 *   The function reads a flag byte at DAT_0003c805 and a bit from DAT_0003c804, then sets
 *   or clears corresponding bits in DAT_0003f568. It also stores a clamped value derived
 *   from DAT_0003c80c into DAT_0003f56a and calls ae_clamp_and_scale_byte with DAT_0003c808 to
 *   store the result in DAT_0003f56b. The specific meaning of the flags and the target
 *   status byte is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_update_status_byte_from_flags(void)

{
  uint uVar1;
  
  if ((BITS8(0x3c805).b6 == 0)) {
    BITS8(0x3f568).b6 = 0;
  }
  else {
    BITS8(0x3f568).b6 = 1;
  }
  if ((BITS8(0x3c805).b5 == 0)) {
    BITS8(0x3f568).b5 = 0;
  }
  else {
    BITS8(0x3f568).b5 = 1;
  }
  if ((BITS8(0x3c805).b1 == 0)) {
    BITS8(0x3f568).b4 = 0;
  }
  else {
    BITS8(0x3f568).b4 = 1;
  }
  if ((BITS8(0x3c805).b0 == 0)) {
    BITS8(0x3f568).b3 = 0;
  }
  else {
    BITS8(0x3f568).b3 = 1;
  }
  if ((BITS8(0x3c805).b3 == 0)) {
    BITS8(0x3f568).b2 = 0;
  }
  else {
    BITS8(0x3f568).b2 = 1;
  }
  if ((BITS8(0x3c805).b2 == 0)) {
    BITS8(0x3f568).b1 = 0;
  }
  else {
    BITS8(0x3f568).b1 = 1;
  }
  if (((IO8(0x3c804) & 1 ^ 0xff) & 1) == 0) {
    BITS8(0x3f568).b0 = 0;
  }
  else {
    BITS8(0x3f568).b0 = 1;
  }
  uVar1 = (int)(uint)IO16(0x3c80c) >> 4;
  if (0xff < uVar1) {
    uVar1 = 0xff;
  }
  IO8(0x3f56a) = (undefined1)uVar1;
  IO8(0x3f56b) = ae_clamp_and_scale_byte(IO16(0x3c808));
  return;
}


/* @k10d write_config_constants_and_call_helper @ 0x000dd1b4
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * purpose:
 *   Writes a set of constant ae_values to global data structures and conditionally calls a
 *   helper function.
 * summary:
 *   The function sets multiple global variables (DAT_0003f540 through DAT_0003f54f) to
 *   specific constant ae_values. It modifies a flag in DAT_0003c80f. If a specific condition
 *   on DAT_0003f360 is met, it initializes a larger block of parameters in the
 *   0x0003f360-0x0003f3bb range and calls initialize_dat_0003f368_block. It calls
 *   initialize_dat_0003f368_block again if a specific bit in DAT_0003f362 is clear.
 * @end */
void __attribute__((noinline, noipa)) afs_write_config_constants_and_call_helper(void)

{
  IO8(0x3f540) = 7;
  IO8(0x3f541) = 3;
  IO8(0x3f542) = 0x28;
  IO8(0x3f543) = 1;
  IO16(0x3f544) = 0x1498;
  IO16(0x3f546) = 0x1498;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xfc | 1;
  IO8(0x3f54f) = 0xf;
  if (IO16(0x3f360) != 0x618) {
    IO8(0x3f369) = 1;
    IO8(0x3f362) = 0x14;
    IO8(0x3f363) = 0xe0;
    IO16(0x3f370) = 0x194;
    IO16(0x3f372) = 0x1a6;
    IO16(0x3f378) = 0x200;
    IO16(0x3f37a) = 0x200;
    IO16(0x3f37c) = 0x200;
    IO16(0x3f380) = 0xff80;
    IO16(0x3f382) = 0x80;
    IO16(0x3f384) = 0xff80;
    IO16(0x3f386) = 0x80;
    IO8(0x3f388) = 0x10;
    IO8(0x3f389) = 0x80;
    IO8(0x3f38a) = 0x10;
    IO8(0x3f38b) = 0x80;
    IO8(0x3f38c) = 0x10;
    IO8(0x3f38d) = 0x80;
    IO16(0x3f3a0) = 0x900;
    IO16(0x3f3a2) = 0x1e00;
    IO16(0x3f3a4) = 0x133;
    IO16(0x3f3a6) = 0x900;
    IO16(0x3f3a8) = 0x1e00;
    IO16(0x3f3aa) = 0x166;
    IO16(0x3f3ac) = 0xa00;
    IO16(0x3f3ae) = 0x1e00;
    IO16(0x3f38e) = 0x166;
    IO16(0x3f364) = 0x100;
    IO16(0x3f366) = 0x100;
    IO16(0x3f374) = 0;
    IO16(0x3f376) = 0;
    IO8(0x3f3b0) = 1;
    IO8(0x3f3b1) = 0;
    IO8(0x3f3ba) = 1;
    IO8(0x3f3bb) = 0;
    IO8(0x3f36d) = 0;
    afs_initialize_dat_0003f368_block();
  }
  if ((BITS8(0x3f362).b3 == 0)) {
    afs_initialize_dat_0003f368_block();
  }
  return;
}


/* @k10d initialize_dat_0003f368_block @ 0x000dd36c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a fixed set of constant ae_values to a contiguous block of DAT_0003f3xx globals.
 * summary:
 *   The function performs a series of direct stores to globals in the 0x0003f368-0x0003f3bf
 *   range, setting specific byte, short, and word ae_values. It has no callees and no
 *   parameters, acting as a pure initialization routine for this memory region. The caller
 *   is write_config_constants_and_call_helper, but the specific role of these globals is
 *   not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_initialize_dat_0003f368_block(void)

{
  IO8(0x3f368) = 0x40;
  IO16(0x3f37e) = 0x219;
  IO16(0x3f390) = 0x40;
  IO16(0x3f392) = 0x80;
  IO16(0x3f394) = 0x100;
  IO16(0x3f396) = 0x40;
  IO16(0x3f398) = 0x80;
  IO16(0x3f39a) = 0x100;
  IO16(0x3f39c) = 0x200;
  IO16(0x3f39e) = 0x400;
  IO16(0x3f3b6) = 2000;
  IO16(0x3f3b8) = 0x23a;
  IO16(0x3f3b2) = 0x800;
  IO16(0x3f3b4) = 0x800;
  IO8(0x3f36e) = 0x3c;
  IO8(0x3f36f) = 5;
  IO16(0x3f36a) = 0xd00;
  IO8(0x3f3bc) = 0;
  IO8(0x3f3bd) = 0x16;
  IO8(0x3f3be) = 0;
  IO8(0x3f3bf) = 0x12;
  return;
}


/* @k10d write_three_pair_values_to_dat_block @ 0x000dd42a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes three 16-bit value pairs into DAT_0003f3a0..0x3f3ac based on the low two bits of
 *   DAT_0003f362.
 * summary:
 *   The function branches on (DAT_0003f362 & 3). When the value is 0, it stores fixed
 *   constants (0x900/0x1e00, 0x900/0x1e00, 0xa00/0x1e00) into three consecutive 16-bit
 *   slots. When the value is 2, it derives the first element of each pair from bytes at
 *   DAT_0003f548..0x3f54a (masked with 0xf8 and shifted left 4) while keeping the second
 *   element at 0x1e00. No callees are invoked and no MMIO addresses are touched.
 * @end */
void __attribute__((noinline, noipa)) afs_write_three_pair_values_to_dat_block(void)

{
  if ((IO8(0x3f362) & 3) == 0) {
    IO16(0x3f3a0) = 0x900;
    IO16(0x3f3a2) = 0x1e00;
    IO16(0x3f3a4) = 0x133;
    IO16(0x3f3a6) = 0x900;
    IO16(0x3f3a8) = 0x1e00;
    IO16(0x3f3aa) = 0x166;
    IO16(0x3f3ac) = 0xa00;
    IO16(0x3f3ae) = 0x1e00;
    IO16(0x3f38e) = 0x166;
  }
  if ((IO8(0x3f362) & 3) == 2) {
    IO16(0x3f3a0) = (IO8(0x3f548) & 0xf8) << 4;
    IO16(0x3f3a6) = (IO8(0x3f549) & 0xf8) << 4;
    IO16(0x3f3ac) = (IO8(0x3f54a) & 0xf8) << 4;
    IO16(0x3f3a2) = 0x1e00;
    IO16(0x3f3a4) = 0x133;
    IO16(0x3f3a8) = 0x1e00;
    IO16(0x3f3aa) = 0x166;
    IO16(0x3f3ae) = 0x1e00;
    IO16(0x3f38e) = 0x166;
  }
  return;
}


/* @k10d clear_flags_and_set_bits @ 0x000dd500
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Zeros eight global variables and sets specific bits in three other global variables.
 * summary:
 *   The function performs a series of direct memory writes to global variables. It clears
 *   eight 16-bit or 32-bit ae_values at addresses 0x122 through 0x136. It then modifies three
 *   other globals by setting bits: ORing 7 into DAT_00000424, ANDing 0xc6 into DAT_00000008
 *   (clearing bits 0, 1, 5, 6), and ORing 0x39 into DAT_00000408. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_flags_and_set_bits(void)

{
  byte bVar1;
  
  IO16(0x122) = 0x300;
  IO16(0x124) = 0;
  IO16(0x126) = 0x9200;
  IO16(0x12a) = 0x300;
  IO16(0x12c) = 0;
  IO16(0x12e) = 0x9200;
  IO16(0x132) = 0x300;
  IO16(0x134) = 0;
  IO16(0x136) = 0x9200;
  bVar1 = IO8(0x424);
  IO8(0x424) = bVar1 | 7;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 199;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 0x38;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 0xfe;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 1;
  return;
}


/* @k10d FUN_000dd578 @ 0x000dd578
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_update_bitmask_and_notify(void)

{
  IO8(0x3c802) = 0x96;
  afs_update_bitmask_from_params(0,7,0x96);
  afs_update_bitmask_from_params(0,1,IO8(0x3f38b));
  afs_update_bitmask_from_params(0,3,IO8(0x3f38d));
  afs_update_bitmask_from_params(1,1,IO8(0x3f389));
  afs_update_bitmask_from_params(0,2,IO8(0x3f38a));
  afs_update_bitmask_from_params(0,4,IO8(0x3f38c));
  afs_update_bitmask_from_params(1,2,IO8(0x3f388));
  IO8(0x3c803) = 0x96;
  afs_update_bitmask_from_params(1,7,0x96);
  afs_update_bitmask_from_params(1,3,0x80);
  afs_update_bitmask_from_params(1,4,0);
  afs_update_bitmask_from_params(0,0,0);
  afs_update_bitmask_from_params(1,0,0);
  return;
}


/* @k10d clear_bit7_and_notify @ 0x000dd606
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 7 of DAT_0003c802 and passes the result to update_bitmask_from_params with
 *   fixed arguments 0 and 7.
 * summary:
 *   The function masks off bit 7 (0x80) of the global DAT_0003c802, leaving bits 0-6
 *   intact. It then calls update_bitmask_from_params with the first argument 0, the second
 *   argument 7, and the third argument being the modified value of DAT_0003c802. The role
 *   of DAT_0003c802 and update_bitmask_from_params is not determinable from the provided
 *   context.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_bit7_and_notify(void)

{
  IO8(0x3c802) = IO8(0x3c802) & 0x7f;
  afs_update_bitmask_from_params(0,7,IO8(0x3c802));
  return;
}


/* @k10d set_bit7_and_notify @ 0x000dd620
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 7 of DAT_0003c802 and calls update_bitmask_from_params with arguments 0, 7,
 *   and the updated value.
 * summary:
 *   The function performs a read-modify-write on the global byte DAT_0003c802, setting bit
 *   7 (0x80). It then invokes update_bitmask_from_params, passing 0, 7, and the new value
 *   of DAT_0003c802. The role of DAT_0003c802 and update_bitmask_from_params is not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_set_bit7_and_notify(void)

{
  IO8(0x3c802) = IO8(0x3c802) | 0x80;
  afs_update_bitmask_from_params(0,7,IO8(0x3c802));
  return;
}

