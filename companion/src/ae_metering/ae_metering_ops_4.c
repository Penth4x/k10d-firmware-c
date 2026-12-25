/* ae_metering_ops_4.c - Consolidated from 57 single-function .c files.
 * VA range: 0x000c39c0..0x000c4a5f. Arithmetic/flag-focused names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6b. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d compute_two_derived_values_000c39d0 @ 0x000c39d0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Stores two computed ae_values into adjacent globals based on a flag and a pointer check.
 * summary:
 *   Calls ae_clamp_value_to_max with DAT_0003c47d and stores the result in DAT_0003c564. Then,
 *   if bit 1 of DAT_0003c004 is clear or DAT_0003c57a is zero, it calls ae_clamp_value_with_flags with
 *   the first result; otherwise, it calls ae_compute_and_check_range. The second result is
 *   stored in DAT_0003c565. No specific subsystem or hardware role is evident from the
 *   code.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_two_derived_values_a(void)

{
  undefined4 uVar1;
  
  IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c47d));
  if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
    uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
    IO8(0x3c565) = (signed char)uVar1;
  }
  else {
    IO8(0x3c565) = ae_compute_and_check_range();
  }
  return;
}

/* @k10d compute_two_derived_values_000c3a0e @ 0x000c3a0e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Stores results of two conditional helper calls into adjacent globals.
 * summary:
 *   Calls ae_clamp_value_to_max with DAT_0003c47d and stores the result in DAT_0003c564. Then,
 *   based on bit 1 of DAT_0003c004 and the value of _DAT_0003c57a, it calls either
 *   ae_clamp_value_with_flags (passing the first result) or ae_compute_and_check_range, storing the outcome
 *   in DAT_0003c565. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_two_derived_values_b(void)

{
  undefined4 uVar1;
  
  IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c47d));
  if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
    uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
    IO8(0x3c565) = (signed char)uVar1;
  }
  else {
    IO8(0x3c565) = ae_compute_and_check_range();
  }
  return;
}

/* @k10d copy_or_compute_state_word @ 0x000c3a4c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a source value to a destination, optionally replacing it with a computed result
 *   if a flag bit is set.
 * summary:
 *   The function unconditionally assigns DAT_0003c480 to DAT_0003c565 and DAT_0003c571 to
 *   DAT_0003c564. If bit 3 of DAT_0003c127 is set, it calls
 *   ae_clamp_value_and_set_flags_a with three arguments and overwrites DAT_0003c564
 *   with the return value. The specific roles of the data globals and the callee are not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_copy_or_compute_state_word(void)

{
  IO8(0x3c565) = IO8(0x3c480);
  IO8(0x3c564) = IO8(0x3c571);
  if ((BITS8(0x3c127).b3 != 0)) {
    IO8(0x3c564) = ae_clamp_value_and_set_flags_a(IO8(0x3c480),IO8(0x3c570),IO8(0x3c571));
  }
  return;
}

/* @k10d copy_two_globals_conditionally @ 0x000c3a88
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Copies two global ae_values into other globals, optionally replacing one via a conditional
 *   call.
 * summary:
 *   Writes DAT_0003c480 to DAT_0003c565 and DAT_0003c571 to DAT_0003c564. If bit 3 of
 *   DAT_0003c127 is set, it calls ae_clamp_value_and_set_flags_a with DAT_0003c480,
 *   DAT_0003c570, and DAT_0003c571, storing the result into DAT_0003c564. No MMIO or known
 *   subsystem primitives are touched.
 * @end */
void __attribute__((noinline, noipa)) ae_copy_two_globals_conditionally(void)

{
  IO8(0x3c565) = IO8(0x3c480);
  IO8(0x3c564) = IO8(0x3c571);
  if ((BITS8(0x3c127).b3 != 0)) {
    IO8(0x3c564) = ae_clamp_value_and_set_flags_a(IO8(0x3c480),IO8(0x3c570),IO8(0x3c571));
  }
  return;
}

/* @k10d update_dat_0003c564 @ 0x000c3ac4
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Copies DAT_0003c571 into DAT_0003c564, or recomputes it via two callees when bit 3 of
 *   DAT_0003c127 is set.
 * summary:
 *   Unconditionally assigns DAT_0003c571 to DAT_0003c564. If bit 3 of DAT_0003c127 is set,
 *   it calls ae_compute_signed_offset_value_b(1) and then
 *   ae_clamp_value_and_set_flags_a with that result plus DAT_0003c570 and DAT_0003c571,
 *   storing the final value into DAT_0003c564. No MMIO or known kernel primitives are
 *   touched; the role of the DAT globals is not revealed by this code.
 * @end */
void __attribute__((noinline, noipa)) ae_update_dat(void)

{
  undefined4 uVar1;
  
  IO8(0x3c564) = IO8(0x3c571);
  if ((BITS8(0x3c127).b3 != 0)) {
    uVar1 = ae_compute_signed_offset_value_b(1);
    IO8(0x3c564) = ae_clamp_value_and_set_flags_a(uVar1,IO8(0x3c570),IO8(0x3c571));
  }
  return;
}

/* @k10d update_pair_from_flagged_source @ 0x000c3afa
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Selects a source pair based on flag bits, computes or defaults a value, and
 *   conditionally stores a combined result.
 * summary:
 *   The function branches on bit 5 of DAT_0003c4d0 to choose between two source pairs
 *   (DAT_0003c47d/0x480 or DAT_0003c496/0x497). It calls ae_clamp_value_to_max on the first
 *   element of the chosen pair unless bit 3 of DAT_0003c4df is set, in which case it uses
 *   0x80. The result is stored in DAT_0003c564, and the second element in DAT_0003c565. It
 *   then conditionally calls ae_dispatch_state_transition_low or ae_update_range_clamp_state
 *   based on other flag bits, and may store the sum of the two result bytes into
 *   DAT_0003c58e.
 * @end */
void __attribute__((noinline, noipa)) ae_update_pair_from_flagged_source_b(void)

{
  undefined2 uVar1;
  
  if ((BITS8(0x3c4d0).b5 == 0)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c47d));
    }
    else {
      IO8(0x3c564) = 0x80;
    }
    IO8(0x3c565) = IO8(0x3c480);
  }
  else {
    if ((BITS8(0x3c4df).b3 == 0)) {
      IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c496));
    }
    else {
      IO8(0x3c564) = 0x80;
    }
    IO8(0x3c565) = IO8(0x3c497);
  }
  uVar1 = IO16(0x3c562);
  if ((IO8(0x3c4d2) & 0x10) == 0) {
    IO16(0x3c562) = uVar1;
    if ((BITS8(0x3c4d3).b2 != 0)) {
      IO16(0x3c562) = IO16(0x3c58e);
      ae_update_range_clamp_state();
      IO16(0x3c562) = uVar1;
    }
  }
  else {
    ae_dispatch_state_transition_low();
    if ((BITS8(0x3c4d3).b2 != 0)) {
      IO16(0x3c58e) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
    }
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xef;
  }
  return;
}

/* @k10d select_and_store_value_000c3b8e @ 0x000c3b8e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects a source based on a flag bit, processes it, and stores the result in a global
 *   variable.
 * summary:
 *   The function checks bit 5 of DAT_0003c4d0 to choose between DAT_0003c47d and
 *   DAT_0003c496 as an argument to ae_clamp_value_to_max, storing the return value in
 *   DAT_0003c564. It then checks bit 3 of DAT_0003c4d2; if set, it calls
 *   ae_compute_signed_offset_value_b(0) and ae_update_state_pointer, and clears bit 3 of
 *   DAT_0003c4d2. The specific roles of the callees and data globals are unknown.
 * @end */
void __attribute__((noinline, noipa)) ae_select_and_store_value(void)

{
  if ((BITS8(0x3c4d0).b5 == 0)) {
    IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c47d));
  }
  else {
    IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c496));
  }
  if ((IO8(0x3c4d2) & 8) != 0) {
    IO8(0x3c564) = ae_compute_signed_offset_value_b(0);
    ae_update_state_pointer();
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xf7;
  }
  return;
}

/* @k10d dispatch_state_transition_000c3bd4 @ 0x000c3bd4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Routes execution to different handler functions based on the value of a state variable.
 * summary:
 *   The function checks the value of DAT_0003c3ba and a flag in DAT_0003c4df to determine
 *   which code path to take. It calls one of several unverified functions (ae_clamp_value_with_flags,
 *   ae_compute_and_check_range, ae_update_byte_from_two_callees,
 *   ae_clamp_value_and_set_flags_a, ae_update_state_pointer,
 *   ae_compute_and_store_offset_pair, ae_add_offset_by_mode_and_store) depending on the state. It also updates
 *   DAT_0003c564 and DAT_0003c565 with ae_values from other globals or function returns.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_transition_low(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
    if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
      IO8(0x3c565) = (undefined1)uVar1;
    }
    else {
      IO8(0x3c565) = ae_compute_and_check_range();
    }
    ae_update_byte_from_two_callees();
  }
  else if (IO8(0x3c3ba) == '\x01') {
    IO8(0x3c564) = IO8(0x3c571);
    if ((BITS8(0x3c127).b3 != 0)) {
      IO8(0x3c564) = ae_clamp_value_and_set_flags_a(IO8(0x3c565),IO8(0x3c570),IO8(0x3c571));
    }
    ae_update_state_pointer();
  }
  else {
    ae_compute_and_store_offset_pair();
    ae_add_offset_by_mode_and_store();
  }
  return;
}

/* @k10d update_range_clamp_state @ 0x000c3c5a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates state variables by clamping ae_values within bounds and calling helper functions
 *   based on flag bits.
 * summary:
 *   The function branches on bits 1 and 2 of DAT_0003c4df. It performs comparisons between
 *   ae_values stored in DAT_0003c576, DAT_0003c577, and DAT_0003c571, and calls
 *   ae_clamp_value_and_set_flags_a with a constant 0x1c, suggesting a clamp or limit
 *   operation. It updates several state variables (DAT_0003c564, DAT_0003c565,
 *   DAT_0003c47d, DAT_0003c480) and calls ae_update_byte_from_two_callees or
 *   ae_update_state_pointer at the end of each branch.
 * @end */
void __attribute__((noinline, noipa)) ae_update_range_clamp_state(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  if ((BITS8(0x3c4df).b1 == 0)) {
    if ((IO8(0x3c4df) & 4) == 0) {
      IO8(0x3c564) = ae_clamp_value_to_max(IO8(0x3c47d));
      IO8(0x3c565) = IO8(0x3c480);
      if ((IO8(0x3c576) < IO8(0x3c480)) && (IO8(0x3c480) < IO8(0x3c577))) {
        if ((IO8(0x3c564) <= IO8(0x3c571)) || (0x1b < IO8(0x3c564))) {
          uVar2 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
          IO8(0x3c565) = (byte)uVar2;
          ae_check_counter_delta_and_set_flags(1);
          ae_update_byte_from_two_callees();
        }
      }
      else {
        uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c480));
        IO8(0x3c564) = (signed char)uVar1;
        IO8(0x3c564) = ae_clamp_value_to_max(uVar1 & 0xff);
        ae_check_counter_delta_and_set_flags(2);
        ae_update_state_pointer();
      }
    }
    else {
      IO8(0x3c564) = IO8(0x3c571);
      if ((BITS8(0x3c127).b3 != 0)) {
        IO8(0x3c564) = ae_clamp_value_and_set_flags_a(IO8(0x3c565),0x1c,IO8(0x3c571));
      }
      uVar2 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
      IO8(0x3c480) = (byte)uVar2;
      IO8(0x3c481) = IO8(0x3c480);
      IO8(0x3c565) = IO8(0x3c480);
      ae_update_state_pointer();
    }
  }
  else {
    if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
      IO8(0x3c565) = (byte)uVar1;
      if (((uint)IO8(0x3c577) <= (uVar1 & 0xff)) || ((uVar1 & 0xff) <= (uint)IO8(0x3c576))) {
        IO8(0x3c47d) = ae_clamp_value_and_set_flags_a(uVar1 & 0xff,0x1c,IO8(0x3c571));
        IO8(0x3c47e) = IO8(0x3c47d);
        IO8(0x3c564) = IO8(0x3c47d);
      }
    }
    else {
      IO8(0x3c565) = ae_compute_and_check_range();
    }
    ae_update_byte_from_two_callees();
  }
  return;
}

/* @k10d FUN_000c3d86 @ 0x000c3d86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_update_status(void)

{
  ae_compute_clamped_offset_value();
  ae_clamp_and_adjust_value();
  ae_update_status_byte_0x3c571();
  ae_compute_clamped_value();
  return;
}

/* @k10d compute_clamped_offset_value_000c3d94 @ 0x000c3d94
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a value from global state, conditionally adjusts it, clamps it, and stores the
 *   result via a helper function.
 * summary:
 *   The function calculates a base value from DAT_0003c566 and DAT_0003c576, passing it
 *   through clamp_value_to_range_000d9ac0. It conditionally adds an offset derived from
 *   ae_update_mode_indexed_state if specific bits in DAT_0003c127 and DAT_0003c101 are set.
 *   The final result is clamped to a maximum of 0x74 and passed again to
 *   clamp_value_to_range_000d9ac0 before being stored in DAT_0003c572.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_offset_value(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  if ((uint)(IO8(0x3c566) + 0x4c) < (uint)IO8(0x3c576)) {
    uVar1 = 0;
  }
  else {
    uVar1 = (IO8(0x3c566) + 0x4c) - (uint)IO8(0x3c576);
  }
  IO8(0x3c572) = (signed char)(uVar1 >> 1) + IO8(0x3c576) + -8;
  IO8(0x3c572) = afs_clamp_value_to_range(IO8(0x3c572),0x58,0x6c);
  if ((((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c101).b5 == 0))) && (0x2f < IO8(0x3c566))) {
    iVar2 = ae_update_mode_indexed_state();
    iVar2 = (0x30 - iVar2) / 2;
    if ((BITS8(0x3c580).b4 == 0)) {
      if (iVar2 < 0) {
        iVar2 = 0;
      }
      else if (0x10 < iVar2) {
        iVar2 = 0x10;
      }
    }
    else {
      iVar2 = 0;
    }
  }
  IO8(0x3c572) = IO8(0x3c572) + (signed char)iVar2;
  if (0x74 < IO8(0x3c572)) {
    IO8(0x3c572) = 0x74;
  }
  IO8(0x3c572) = afs_clamp_value_to_range(IO8(0x3c572),IO8(0x3c576),IO8(0x3c577));
  return;
}

/* @k10d clamp_and_adjust_value @ 0x000c3e42
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clamps a global value to a range, adds a constant, and passes the result to an unknown
 *   function.
 * summary:
 *   The function reads DAT_0003c568, clamps it between 0x51 and 0x70 (defaulting to 0x50 if
 *   below 0x51), stores the result in DAT_0003c573, adds 0x1c to it, and then calls
 *   clamp_value_to_range_000d9ac0 with the adjusted value and two other globals
 *   (DAT_0003c572, DAT_0003c577). The role of the globals and the callee is not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_and_adjust_value(void)

{
  if (IO8(0x3c568) < 0x70) {
    if (IO8(0x3c568) < 0x51) {
      IO8(0x3c573) = 0x50;
    }
    else {
      IO8(0x3c573) = IO8(0x3c568);
    }
  }
  else {
    IO8(0x3c573) = 0x70;
  }
  IO8(0x3c573) = IO8(0x3c573) + 0x1c;
  IO8(0x3c573) = afs_clamp_value_to_range(IO8(0x3c573),IO8(0x3c572),IO8(0x3c577));
  return;
}

/* @k10d update_status_byte_0x3c571 @ 0x000c3e92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets DAT_0x3c571 to 0x80 or 0x78 based on bit tests of DAT_0x3c492, DAT_0x3c181,
 *   DAT_0x3c588, and DAT_0x3c589.
 * summary:
 *   The function initializes DAT_0x3c571 to 0x80. It then evaluates a series of conditional
 *   branches checking specific bits in DAT_0x3c492, DAT_0x3c181, DAT_0x3c588, and
 *   DAT_0x3c589. If certain combinations of bits are set or clear, it overwrites
 *   DAT_0x3c571 with 0x78. No other side effects or memory writes are observed.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_byte_0x3c571(void)

{
  IO8(0x3c571) = 0x80;
  if (((IO8(0x3c492) == '\x05') || ((IO8(0x3c492) == '\x04' && ((BITS8(0x3c181).b7 != 0))))) ||
      (((BITS8(0x3c181).b7 == 0)) &&
       (((BITS8(0x3c588).b5 == 0) && ((BITS8(0x3c588).b6 == 0)))))) {
    if (((BITS8(0x3c181).b6 != 0)) || ((BITS8(0x3c589).b6 != 0))) {
      IO8(0x3c571) = 0x78;
    }
  }
  else {
    IO8(0x3c571) = 0x78;
  }
  return;
}

/* @k10d compute_clamped_value @ 0x000c3ee8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a value based on a flag bit, subtracts 8, and clamps it to a maximum limit.
 * summary:
 *   Checks bit 5 of DAT_0003c589. If clear, calls ae_compute_and_write_scaled_value and
 *   subtracts 8 from the result; otherwise uses 0x1c. The result is stored in DAT_0003c570,
 *   then clamped to be no greater than DAT_0003c571. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_clamped_value(void)

{
  undefined4 uVar1;
  
  if ((BITS8(0x3c589).b5 == 0)) {
    uVar1 = ae_compute_and_write_scaled_value();
    IO8(0x3c570) = (signed char)uVar1 - 8;
  }
  else {
    IO8(0x3c570) = 0x1c;
  }
  if (IO8(0x3c571) < IO8(0x3c570)) {
    IO8(0x3c570) = IO8(0x3c571);
  }
  return;
}

/* @k10d clamp_value_to_max @ 0x000c3f20
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns the input if it is less than or equal to a global limit, otherwise returns the
 *   limit.
 * summary:
 *   Compares param_1 against the global DAT_0003c571 using a signed comparison. If param_1
 *   exceeds the global value, it is replaced with the global value before being returned.
 *   No callees are invoked and no other side effects are visible.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_value_to_max(uint param_1)

{
  if ((int)(uint)IO8(0x3c571) < (int)param_1) {
    param_1 = (uint)IO8(0x3c571);
  }
  return param_1;
}

/* @k10d compute_and_check_range @ 0x000c3f2e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Computes a bit-shifted offset from a global value and checks it against a stored range.
 * summary:
 *   Reads a global value at 0x0003c57a and shifts it left until it reaches 0x100, adjusting
 *   a base offset (DAT_0003c568 + 0x34) by 8 per shift. If the resulting offset falls
 *   outside the bounds defined by DAT_0003c575 and DAT_0003c577, it sets bit 5 (0x20) in
 *   DAT_0003c58b. Finally, it calls clamp_value_to_range_000d9ac0 with the computed offset
 *   and two other globals, returning the result.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_compute_and_check_range(void)

{
  undefined4 uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = 0;
  if (IO16(0x3c57a) != 0) {
    uVar3 = (uint)IO16(0x3c57a);
    uVar2 = IO8(0x3c568) + 0x34;
    if (IO16(0x3c57a) < 0x100) {
      do {
        uVar3 = uVar3 << 1;
        uVar2 = uVar2 - 8;
      } while (uVar3 < 0x100);
    }
    if ((IO8(0x3c577) < uVar2) || (uVar2 < IO8(0x3c575))) {
      BITS8(0x3c58b).b5 = 1;
    }
    uVar1 = afs_clamp_value_to_range((int)(short)uVar2,IO8(0x3c576),IO8(0x3c577));
  }
  return uVar1;
}

/* @k10d update_status_flags_from_byte @ 0x000c3f8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears specific bits in three status words and sets a timeout value and flag bits based
 *   on the value of DAT_0003c46d.
 * summary:
 *   The function first clears bit 1 of DAT_0003c4de, bit 5 of DAT_0003c588, and bit 5 of
 *   DAT_0003c589. It then checks if bit 0 of DAT_0003c198 is set. If so, it branches on the
 *   value of DAT_0003c46d (ae_values 5-8) to set DAT_0003c493 to a specific timeout value (8,
 *   9, 10, or 0x15) and sets specific bits in DAT_0003c4de or DAT_0003c589. If DAT_0003c46d
 *   is not 5-8, it sets DAT_0003c493 to 0x15 or 0 based on bit 0 of DAT_0003c129. No MMIO
 *   writes are observed, only updates to global data variables.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flags_from_byte(void)

{
  IO8(0x3c493) = 0xff;
  BITS8(0x3c4de).b4 = 0;
  BITS8(0x3c588).b5 = 0;
  IO8(0x3c589) = IO8(0x3c589) & 0x9f;
  if ((BITS8(0x3c198).b0 != 0)) {
    if (IO8(0x3c46d) == '\a') {
      IO8(0x3c493) = 10;
      BITS8(0x3c4de).b4 = 1;
    }
    else if (IO8(0x3c46d) == '\x06') {
      IO8(0x3c493) = 8;
      BITS8(0x3c4de).b4 = 1;
    }
    else if (IO8(0x3c46d) == '\x05') {
      IO8(0x3c493) = 9;
      BITS8(0x3c4de).b4 = 1;
    }
    else if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t') {
      IO8(0x3c493) = 0x15;
      BITS8(0x3c589).b5 = 1;
    }
    else if (IO8(0x3c46d) == '\n') {
      IO8(0x3c493) = 0x15;
      IO8(0x3c589) = IO8(0x3c589) | 0x60;
    }
    else if ((BITS8(0x3c129).b0 == 0)) {
      IO8(0x3c493) = 0x15;
    }
    else {
      IO8(0x3c493) = 0;
    }
  }
  return;
}

/* @k10d dispatch_state_machine_000c4020 @ 0x000c4020
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to one of several sub-functions based on a hierarchy of bit flags in
 *   global state variables.
 * summary:
 *   The function initializes several global variables (DAT_0003c492, DAT_0003c567) and
 *   clears specific bits in others. It then evaluates a nested series of conditions on bits
 *   in DAT_0003c129, DAT_0003c589, DAT_0003c193, DAT_0003c004, and DAT_0003c18f to select
 *   one of nine callee functions. Finally, it conditionally clears bit 0 of DAT_0003c589 if
 *   bit 1 of DAT_0003c58b is set. The specific roles of the callees and the meaning of the
 *   state flags are not determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_machine_a(void)

{
  IO8(0x3c492) = 0xff;
  IO8(0x3c567) = 0;
  BITS8(0x3c4de).b3 = 0;
  BITS8(0x3c588).b6 = 0;
  if ((BITS8(0x3c129).b0 == 0)) {
    if ((IO8(0x3c589) & 1) == 0) {
      if ((BITS8(0x3c193).b0 == 0)) {
        if ((BITS8(0x3c004).b1 != 0)) {
          ae_update_flag_bytes_on_state_bit();
        }
      }
      else {
        ae_reset_state_word_and_map_byte();
      }
    }
    else {
      if (((IO8(0x3c18f) & 0x20) == 0) || ((IO8(0x3c18f) & 4) != 0)) {
        if ((IO8(0x3c18f) & 0x10) == 0) {
          if ((((IO8(0x3c18e) & 0x20) == 0) || ((IO8(0x3c18e) & 8) != 0)) ||
             ((IO8(0x3c18f) & 1) != 0)) {
            ae_update_char_flag_bytes();
          }
          else {
            ae_map_state_byte_and_update_flags();
          }
        }
        else {
          ae_set_conditional_flag_bits();
        }
      }
      else {
        ae_update_status_flag_bits();
      }
      ae_compute_offset_from_flag_bits();
      ae_update_clamped_level_byte();
    }
  }
  else {
    ae_update_state_flags_from_globals();
  }
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c589) = IO8(0x3c589) & 0xbf;
  }
  return;
}

/* @k10d update_key_state_flags_000c40ae @ 0x000c40ae
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes key state transitions and updates a status byte based on specific key codes.
 * summary:
 *   Checks a global flag (bit 1 of DAT_0003c58b) to determine if key processing is active.
 *   If active, it resets a counter, handles specific key codes (0x09, 0x08, 0x0a) by
 *   calling ae_set_bit5_and_clear_high_bits or updating state, and modifies bits 5 and 6 of
 *   DAT_0003c589 based on the value of DAT_0003c46d.
 * @end */
void __attribute__((noinline, noipa)) ae_reset_state_word_and_map_byte(void)

{
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c492) = 0;
    if (IO8(0x3c493) == '\t' || IO8(0x3c493) == '\b') {
      ae_set_bit5_and_clear_high_bits();
    }
    else if (IO8(0x3c493) == '\n') {
      IO8(0x3c493) = '\b';
      ae_set_bit5_and_clear_high_bits();
    }
    else {
      IO8(0x3c493) = -1;
    }
    if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
      IO8(0x3c589) = IO8(0x3c589) | 0x20;
    }
    else {
      IO8(0x3c589) = IO8(0x3c589) & 0xdf;
    }
  }
  return;
}

/* @k10d update_state_flags_from_globals @ 0x000c411a
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally updates several global state bytes and calls a helper based on their
 *   current ae_values.
 * summary:
 *   The function checks if bit 1 of DAT_0003c58b is set. If so, it clears DAT_0003c492 and
 *   then sets DAT_0003c493 to a specific value (0, -1, or a character) based on the current
 *   ae_values of DAT_0003c493 and DAT_0003c46e. It calls ae_set_bit5_and_clear_high_bits in some
 *   branches. Finally, it sets or clears bit 5 of DAT_0003c589 based on the value of
 *   DAT_0003c46d.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_from_globals(void)

{
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c492) = 0;
    if (IO8(0x3c493) == '\t' || IO8(0x3c493) == '\b') {
      ae_set_bit5_and_clear_high_bits();
    }
    else if (IO8(0x3c493) == '\n') {
      IO8(0x3c493) = '\b';
      ae_set_bit5_and_clear_high_bits();
    }
    else if (((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) || (IO8(0x3c46e) == '\a')) {
      IO8(0x3c493) = '\0';
    }
    else {
      IO8(0x3c493) = -1;
    }
    if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
      IO8(0x3c589) = IO8(0x3c589) | 0x20;
    }
    else {
      IO8(0x3c589) = IO8(0x3c589) & 0xdf;
    }
  }
  return;
}

/* @k10d update_flag_bytes_on_state_bit @ 0x000c41a2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Conditionally clears and sets bits in several byte globals when bit 1 of a state byte
 *   is set.
 * summary:
 *   Checks bit 1 of DAT_0003c58b. If set, it resets DAT_0003c492, sets DAT_0003c493 to
 *   0xff, and clears specific bits in DAT_0003c4de and DAT_0003c588. It then sets or clears
 *   bit 5 of DAT_0003c589 depending on whether DAT_0003c46d contains a whitespace character
 *   (tab, newline, or backspace). No MMIO writes or function calls are observed.
 * @end */
void __attribute__((noinline, noipa)) ae_update_flag_bytes_on_state_bit(void)

{
  if ((BITS8(0x3c58b).b1 != 0)) {
    IO8(0x3c492) = 0;
    IO8(0x3c493) = 0xff;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xe7;
    IO8(0x3c588) = IO8(0x3c588) & 0x9f;
    if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
      BITS8(0x3c589).b5 = 1;
    }
    else {
      BITS8(0x3c589).b5 = 0;
    }
  }
  return;
}

/* @k10d compute_offset_from_flag_bits @ 0x000c41f4
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a value from bit fields of two globals and a lookup table, storing the result
 *   in a global.
 * summary:
 *   The function reads DAT_0003c191 and DAT_0003c192. It extracts bits 2-4 and 0-1 from
 *   DAT_0003c191 to index a table at 0x000f9ba0 and perform arithmetic to produce a base
 *   value. If bit 7 of DAT_0003c191 is set and bits 5-6 of DAT_0003c192 are clear, it adds
 *   a similar value derived from DAT_0003c192. The final result is stored in DAT_0003c567.
 *   The specific role of these globals is not determinable from the code alone.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_offset_from_flag_bits(void)

{
  IO8(0x3c567) = ' ' - ((IO8(0x3c191) & 0x1c) * '\x02' + ((uint8_t *)&DAT_000f9ba0)[IO8(0x3c191) & 3]);
  if (((BITS8(0x3c191).b7 != 0)) && ((IO8(0x3c192) & 0x60) == 0)) {
    IO8(0x3c567) = IO8(0x3c567) +
                   (' ' - ((IO8(0x3c192) & 0x1c) * '\x02' + ((uint8_t *)&DAT_000f9ba0)[IO8(0x3c192) & 3]));
  }
  return;
}

/* @k10d update_clamped_level_byte @ 0x000c4268
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a source byte, shifts it right by 6, clamps the result to 0-3, and stores it if
 *   changed.
 * summary:
 *   The function takes the low byte of DAT_0003c190, shifts it right by 6 bits, and clamps
 *   the result to a maximum of 3. It stores this value into DAT_0003c49e and copies it to
 *   DAT_0003c49f. If the new value differs from the previous one, it updates DAT_0003f328
 *   and calls check_and_run_two_routines with arguments 0x394 and the value shifted left by
 *   8. The specific meaning of the data and the callee is not determinable from the
 *   provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_update_clamped_level_byte(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x3c49e);
  IO8(0x3c49f) = IO8(0x3c49e);
  IO8(0x3c49e) = IO8(0x3c190) >> 6;
  if (2 < IO8(0x3c49e)) {
    IO8(0x3c49e) = 3;
  }
  if (IO8(0x3c49e) != bVar1) {
    IO8(0x3f328) = IO8(0x3c49e);
    check_and_run_two_routines(0x394,(uint)IO8(0x3c49e) << 8);
  }
  return;
}

/* @k10d update_status_flag_bits_000c42b4 @ 0x000c42b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Modifies specific bit fields in several global status variables based on a condition
 *   bit.
 * summary:
 *   Checks bit 3 of DAT_0003c18f to determine which branch to execute. In both branches, it
 *   sets bit 3 of DAT_0003c4de and clears bit 0 of DAT_0003c493. The branches differ in how
 *   they modify DAT_0003c588 and DAT_0003c492, with the else branch also conditionally
 *   setting bit 5 of DAT_0003c589 based on the value of DAT_0003c46d.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits(void)

{
  if ((BITS8(0x3c18f).b3 == 0)) {
    BITS8(0x3c588).b5 = 0;
    IO8(0x3c492) = 0x16;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
  }
  else {
    IO8(0x3c492) = 0xf;
    IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
    IO8(0x3c588) = IO8(0x3c588) & 0x9f;
    if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
      BITS8(0x3c589).b5 = 1;
    }
    else {
      BITS8(0x3c589).b5 = 0;
    }
  }
  IO8(0x3c493) = 0xff;
  return;
}

/* @k10d FUN_000c4316 @ 0x000c4316
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_set_conditional_flag_bits(void)

{
  if ((((BITS8(0x3c18e).b5 == 0)) || ((BITS8(0x3c18e).b3 != 0))) || ((BITS8(0x3c18f).b0 != 0))) {
    if ((((IO8(0x3c18e) & 0x10) == 0) || ((IO8(0x3c18e) & 4) != 0)) || ((IO8(0x3c18f) & 2) != 0)) {
      IO8(0x3c492) = 4;
      if (IO8(0x3c493) == '\n') {
        IO8(0x3c493) = '\b';
        BITS8(0x3c4de).b4 = 1;
      }
      if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
        IO8(0x3c589) = IO8(0x3c589) | 0x20;
      }
      else {
        IO8(0x3c589) = IO8(0x3c589) & 0xdf;
      }
    }
    else if ((BITS8(0x3c18f).b3 == 0)) {
      ae_set_three_byte_flags();
    }
    else {
      ae_set_control_bits_and_flag();
    }
  }
  else if ((BITS8(0x3c18f).b3 == 0)) {
    ae_set_three_byte_flags();
  }
  else {
    ae_set_control_bits_and_flag();
  }
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}

/* @k10d set_three_byte_flags_000c43a4 @ 0x000c43a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes 0xff to DAT_0003c493, 0xd to DAT_0003c492, and sets bit 3 of DAT_0003c4de.
 * summary:
 *   The function performs three simple memory writes to consecutive or nearby global
 *   variables. It clears DAT_0003c493 to 0xff, sets DAT_0003c492 to 0xd, and modifies
 *   DAT_0003c4de by clearing bit 1 and setting bit 3 (mask 0xef, OR 8). No other side
 *   effects or function calls are present.
 * @end */
void __attribute__((noinline, noipa)) ae_set_three_byte_flags(void)

{
  IO8(0x3c493) = 0xff;
  IO8(0x3c492) = 0xd;
  IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
  return;
}

/* @k10d set_control_bits_and_flag @ 0x000c43be
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Writes constants to two globals, sets a bit in a third, and sets or clears a bit in a
 *   fourth based on a character code.
 * summary:
 *   Writes 0xff to DAT_0003c493 and 0xc to DAT_0003c492. Sets bit 3 of DAT_0003c4de. Checks
 *   DAT_0003c46d against ae_values 8, 9, and 10; if it matches any, sets bit 5 of
 *   DAT_0003c589, otherwise clears bit 5. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_set_control_bits_and_flag(void)

{
  IO8(0x3c493) = 0xff;
  IO8(0x3c492) = 0xc;
  IO8(0x3c4de) = IO8(0x3c4de) & 0xef | 8;
  if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
    BITS8(0x3c589).b5 = 1;
  }
  else {
    BITS8(0x3c589).b5 = 0;
  }
  return;
}

/* @k10d update_key_state_flags_000c4400 @ 0x000c4400
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates key state flags based on key codes and status bits.
 * summary:
 *   The function checks the value of DAT_0003c493 and DAT_0003c46d, which appear to be key
 *   codes or state indicators. It calls ae_set_state_and_flag_bit, ae_set_state_and_clear_flag,
 *   and ae_update_two_state_flags under specific conditions and modifies the bits in
 *   DAT_0003c588 and DAT_0003c589. The logic branches on various bit fields in
 *   DAT_0003c191, DAT_0003c18f, DAT_0003c181, and DAT_0003c18e to determine the final state
 *   of DAT_0003c492.
 * @end */
void __attribute__((noinline, noipa)) ae_map_state_byte_and_update_flags(void)

{
  if (IO8(0x3c493) == '\b' || IO8(0x3c493) == '\t') {
    ae_set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if (IO8(0x3c493) == '\n') {
    IO8(0x3c493) = '\b';
    ae_set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if ((IO8(0x3c191) & 0x60) == 0) {
    IO8(0x3c492) = 0;
  }
  else if ((IO8(0x3c18f) & 8) == 0) {
    ae_set_state_and_clear_flag();
    if (IO8(0x3c493) == '\x15') {
      IO8(0x3c492) = 4;
    }
  }
  else if ((BITS8(0x3c181).b6 == 0)) {
    if ((((IO8(0x3c18e) & 0x10) == 0) || ((IO8(0x3c18e) & 4) != 0)) || ((IO8(0x3c18f) & 2) != 0)) {
      IO8(0x3c492) = 4;
    }
    else {
      ae_update_two_state_flags();
    }
  }
  else {
    IO8(0x3c492) = 4;
  }
  if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
    IO8(0x3c589) = IO8(0x3c589) | 0x20;
  }
  else {
    IO8(0x3c589) = IO8(0x3c589) & 0xdf;
  }
  return;
}

/* @k10d set_state_and_clear_flag @ 0x000c44c0
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets a global counter to 6 and clears bit 3 of another global byte.
 * summary:
 *   The function writes the constant 6 to DAT_0003c492 and performs a bitwise AND with 0xdf
 *   on DAT_0003c589, which clears bit 3 (value 0x08). No other operations or memory
 *   accesses are performed.
 * @end */
void __attribute__((noinline, noipa)) ae_set_state_and_clear_flag(void)

{
  IO8(0x3c492) = 6;
  BITS8(0x3c589).b5 = 0;
  return;
}

/* @k10d update_two_state_flags @ 0x000c44d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets two byte flags based on bit 7 of DAT_0003c181 and the value of DAT_0003c46d.
 * summary:
 *   Writes 4 or 5 to DAT_0003c492 depending on whether bit 7 of DAT_0003c181 is clear or
 *   set. Then sets or clears bit 5 (0x20) of DAT_0003c589 based on whether DAT_0003c46d
 *   equals 8, 9, or 10. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_update_two_state_flags(void)

{
  if ((BITS8(0x3c181).b7 == 0)) {
    IO8(0x3c492) = 4;
  }
  else {
    IO8(0x3c492) = 5;
  }
  if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
    BITS8(0x3c589).b5 = 1;
  }
  else {
    BITS8(0x3c589).b5 = 0;
  }
  return;
}

/* @k10d update_char_flag_bytes @ 0x000c4510
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets or clears bit 5 of two flag bytes based on character codes and a status register.
 * summary:
 *   Checks DAT_0003c493 for specific ASCII ae_values (tab, backspace, newline) and calls
 *   ae_set_state_and_flag_bit to clear bit 5 of DAT_0003c588. Sets DAT_0003c492 to 0 or 4
 *   based on bits 5-6 of DAT_0003c191. Sets or clears bit 5 of DAT_0003c589 based on
 *   DAT_0003c46d matching the same character codes.
 * @end */
void __attribute__((noinline, noipa)) ae_update_char_flag_bytes(void)

{
  if (IO8(0x3c493) == '\t' || IO8(0x3c493) == '\b' || IO8(0x3c493) == '\n') {
    ae_set_state_and_flag_bit();
    IO8(0x3c588) = IO8(0x3c588) & 0xdf;
  }
  else if ((IO8(0x3c191) & 0x60) == 0) {
    IO8(0x3c492) = 0;
  }
  else {
    IO8(0x3c492) = 4;
  }
  if (IO8(0x3c46d) == '\b' || IO8(0x3c46d) == '\t' || IO8(0x3c46d) == '\n') {
    IO8(0x3c589) = IO8(0x3c589) | 0x20;
  }
  else {
    IO8(0x3c589) = IO8(0x3c589) & 0xdf;
  }
  return;
}

/* @k10d set_bit5_and_clear_high_bits @ 0x000c458a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 5 of DAT_0003c588 and clears bits 6-7 of DAT_0003c181.
 * summary:
 *   The function performs two independent bitwise operations on global variables. It sets
 *   bit 5 (0x20) of DAT_0003c588 while preserving other bits, and masks DAT_0003c181 to
 *   keep only the lower 6 bits. No callees are invoked, and the roles of these specific
 *   global variables are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_set_bit5_and_clear_high_bits(void)

{
  IO8(0x3c588) = IO8(0x3c588) & 0xbf | 0x20;
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}

/* @k10d set_state_and_flag_bit @ 0x000c459c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a state variable to 4, sets bit 5 of a flag word, and calls a helper function.
 * summary:
 *   The function writes the value 4 to DAT_0003c492. It then modifies DAT_0003c588 by
 *   clearing bit 6 and setting bit 5 (mask 0xbf, set 0x20). Finally, it calls
 *   ae_mask_low_six_bits. The specific roles of the data variables and the callee are not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_set_state_and_flag_bit(void)

{
  IO8(0x3c492) = 4;
  IO8(0x3c588) = IO8(0x3c588) & 0xbf | 0x20;
  ae_mask_low_six_bits();
  return;
}

/* @k10d mask_low_six_bits @ 0x000c45b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears the upper 26 bits of the global variable at 0x0003c181, retaining only the low 6
 *   bits.
 * summary:
 *   The function performs a bitwise AND operation on the global variable DAT_0003c181 with
 *   the mask 0x3f. This effectively truncates the value to its lowest 6 bits. No other side
 *   effects or function calls are present.
 * @end */
void __attribute__((noinline, noipa)) ae_mask_low_six_bits(void)

{
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}

/* @k10d dispatch_on_flag_and_index @ 0x000c45be
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects and calls one of three routines based on two flag bits and an index value.
 * summary:
 *   Checks bit 0 of DAT_0003c588 and bit 0 of DAT_0003c589. If the first flag is clear and
 *   the second is set, it either calls ae_empty_stub when DAT_0003c492 is 0xff, or
 *   calls ae_update_status_byte_bits followed by a function pointer from the table at
 *   PTR_FUN_000f9ba4 indexed by DAT_0003c492. If the first flag is set, it only calls
 *   ae_update_status_byte_bits. The role of the flags and index is not determinable from the
 *   pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_on_flag_and_index(void)

{
  if ((BITS8(0x3c588).b0 == 0)) {
    if ((BITS8(0x3c589).b0 != 0)) {
      if (IO8(0x3c492) == 0xff) {
        ae_empty_stub();
      }
      else {
        ae_update_status_byte_bits();
        (*(code *)TBL_000f9ba4[IO8(0x3c492)])();
      }
    }
  }
  else {
    ae_update_status_byte_bits();
  }
  return;
}

/* @k10d set_two_flag_bits_if_enabled @ 0x000c45fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Conditionally sets bit 4 of DAT_0003c185 and bits 0,1,3 of DAT_0003c186 when bit 0 of
 *   DAT_0003c589 is set.
 * summary:
 *   Checks bit 0 of the global DAT_0003c589. If set, it ORs 0x10 into DAT_0003c185
 *   (preserving lower nibble) and ORs 0xb into DAT_0003c186. No callees are invoked. The
 *   roles of these three globals are not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_set_two_flag_bits_if_enabled(void)

{
  if ((BITS8(0x3c589).b0 != 0)) {
    IO8(0x3c185) = IO8(0x3c185) & 0xf | 0x10;
    IO8(0x3c186) = IO8(0x3c186) | 0xb;
  }
  return;
}

/* @k10d empty_stub_000c4620 @ 0x000c4620
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Returns immediately with no side effects.
 * summary:
 *   The function body consists solely of a return statement. It performs no memory
 *   accesses, calls no other functions, and modifies no state. It is likely a placeholder
 *   or a no-op hook.
 * @end */
void __attribute__((noinline, noipa)) ae_empty_stub(void)

{
  return;
}

/* @k10d FUN_000c462e @ 0x000c462e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_b5_and_conditional_or(void)

{
  BITS8(0x3c184).b5 = 1;
  if (((BITS8(0x3c588).b1 != 0)) && ((BITS8(0x3c588).b7 != 0))) {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d FUN_000c464e @ 0x000c464e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_clear_b5_and_conditional_or(void)

{
  BITS8(0x3c184).b5 = 0;
  if (((BITS8(0x3c588).b1 != 0)) && ((BITS8(0x3c588).b7 != 0))) {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d FUN_000c466e @ 0x000c466e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_b5_clamp_and_store(void)

{
  BITS8(0x3c184).b5 = 1;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 100;
      ae_clamp_and_store_byte();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x44;
  }
  return;
}

/* @k10d FUN_000c46a2 @ 0x000c46a2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_clear_b5_set_flag_and_store(void)

{
  BITS8(0x3c184).b5 = 0;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      ae_set_flag_and_store_clamped_value();
      IO8(0x3c185) = IO8(0x3c185) | 0xc;
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x4c;
  }
  return;
}

/* @k10d FUN_000c46da @ 0x000c46da
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_b6_map_and_store(void)

{
  BITS8(0x3c184).b6 = 1;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 == 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 0x20;
      IO8(0x3c187) = ae_map_global_value_to_char();
    }
    else {
      IO8(0x3c185) = IO8(0x3c185) | 0x60;
      ae_clamp_and_store_byte();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d FUN_000c4720 @ 0x000c4720
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_or_0x80_into_status_byte(void)

{
  IO8(0x3c185) = IO8(0x3c185) | 0x80;
  return;
}

/* @k10d FUN_000c472e @ 0x000c472e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_bit7_conditional_store(void)

{
  IO8(0x3c184) = IO8(0x3c184) & 0xdf | 0x80;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      ae_set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x44;
  }
  return;
}

/* @k10d FUN_000c475c @ 0x000c475c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_or_0xc0_conditional_set(void)

{
  IO8(0x3c184) = IO8(0x3c184) | 0xc0;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 == 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 0x20;
      IO8(0x3c187) = ae_map_global_value_to_char();
    }
    else {
      ae_set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d FUN_000c479c @ 0x000c479c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_b7_or_b4_and_or_0x80(void)

{
  if (((BITS8(0x3c18f).b5 == 0)) || ((BITS8(0x3c18f).b2 != 0))) {
    BITS8(0x3c184).b7 = 1;
  }
  else {
    BITS8(0x3c184).b4 = 1;
  }
  IO8(0x3c185) = IO8(0x3c185) | 0x80;
  return;
}

/* @k10d FUN_000c47c0 @ 0x000c47c0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_bit4_conditional_store(void)

{
  IO8(0x3c184) = IO8(0x3c184) & 0xdf | 0x10;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      ae_set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d FUN_000c47ee @ 0x000c47ee
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_or_0xa0_into_flag_byte(void)

{
  IO8(0x3c185) = IO8(0x3c185) | 0xa0;
  return;
}

/* @k10d FUN_000c47fc @ 0x000c47fc
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_set_b7_or_b4_and_or_0xa0(void)

{
  if (((BITS8(0x3c18f).b5 == 0)) || ((BITS8(0x3c18f).b2 != 0))) {
    BITS8(0x3c184).b7 = 1;
  }
  else {
    BITS8(0x3c184).b4 = 1;
  }
  IO8(0x3c185) = IO8(0x3c185) | 0xa0;
  return;
}

/* @k10d FUN_000c4820 @ 0x000c4820
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) ae_or_0x50_conditional_store(void)

{
  IO8(0x3c184) = IO8(0x3c184) | 0x50;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 == 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 0x20;
      IO8(0x3c187) = ae_map_global_value_to_char();
    }
    else {
      ae_set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}

/* @k10d set_flag_and_store_clamped_value @ 0x000c4860
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets bits 5-6 in DAT_0003c185, calls two helpers, and stores a clamped computed value
 *   into DAT_0003c18a.
 * summary:
 *   The function ORs 0x60 into the global DAT_0003c185, then calls
 *   ae_clamp_and_store_byte. It calls compute_clamped_offset_value_000d8a3a with
 *   argument 2, adds 0x50 to the result, multiplies by 2, and clamps the outcome to the
 *   range [0, 0xff] before storing it as a byte in DAT_0003c18a. The roles of the two
 *   callees and the specific meaning of the globals are not determinable from the provided
 *   information.
 * @end */
void __attribute__((noinline, noipa)) ae_set_flag_and_store_clamped_value(void)

{
  short sVar1;
  
  IO8(0x3c185) = IO8(0x3c185) | 0x60;
  ae_clamp_and_store_byte();
  sVar1 = afs_compute_clamped_offset_value(2);
  sVar1 = (sVar1 + 0x50) * 2;
  if (sVar1 < 0) {
    sVar1 = 0;
  }
  if (0xff < sVar1) {
    sVar1 = 0xff;
  }
  IO8(0x3c18a) = (signed char)sVar1;
  return;
}

/* @k10d clamp_and_store_byte_000c4898 @ 0x000c4898
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a value, applies an offset and scale, clamps it to 0-255, and stores it in a
 *   global byte.
 * summary:
 *   Calls compute_clamped_offset_value_000d8a3a with argument 1 to get a short value. Adds
 *   0x50, multiplies by 2, and clamps the result between 0 and 0xff. Stores the final byte
 *   value into DAT_0003c189. The specific meaning of the offset, scale, or the destination
 *   global is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_clamp_and_store_byte(void)

{
  short sVar1;
  
  sVar1 = afs_compute_clamped_offset_value(1);
  sVar1 = (sVar1 + 0x50) * 2;
  if (sVar1 < 0) {
    sVar1 = 0;
  }
  if (0xff < sVar1) {
    sVar1 = 0xff;
  }
  IO8(0x3c189) = (signed char)sVar1;
  return;
}

/* @k10d update_status_byte_bits @ 0x000c48c2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates specific bits of DAT_0003c184 and sets bits in DAT_0003c185/186 based on
 *   various flag conditions.
 * summary:
 *   The function conditionally sets or clears bits 0-7 of the 16-bit value at DAT_0003c184
 *   based on the state of several other global variables (DAT_0003c588, DAT_0003c18f,
 *   DAT_0003c127, DAT_0003c492, DAT_0003c191, DAT_0003c440, DAT_0003c190, DAT_0003c4d2). It
 *   calls ae_compute_signed_fixed_point_value to obtain a value used to set bits 1 and 2 of
 *   DAT_0003c184. Finally, it sets bits 0 and 1 of DAT_0003c185 and bits 0, 1, and 3 of
 *   DAT_0003c186 unconditionally.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_byte_bits(void)

{
  ushort uVar1;
  
  if ((BITS8(0x3c588).b0 != 0)) {
    if ((BITS8(0x3c18f).b4 == 0)) {
      BITS8(0x3c184).b7 = 0;
    }
    else {
      BITS8(0x3c184).b7 = 1;
    }
  }
  if ((BITS8(0x3c127).b3 == 0)) {
    IO8(0x3c184) = IO8(0x3c184) & 0xf9;
  }
  else {
    uVar1 = ae_compute_signed_fixed_point_value();
    if (uVar1 < 0x51) {
      IO8(0x3c184) = IO8(0x3c184) | 6;
    }
    else if (uVar1 < 0x60) {
      IO8(0x3c184) = IO8(0x3c184) & 0xfd | 4;
    }
    else if (uVar1 < 0x7e) {
      IO8(0x3c184) = IO8(0x3c184) & 0xfb | 2;
    }
    else {
      IO8(0x3c184) = IO8(0x3c184) & 0xf9;
    }
  }
  if (((((IO8(0x3c492) != 0) && (IO8(0x3c492) < 7)) || ((10 < IO8(0x3c492) && (IO8(0x3c492) < 0xf)))
       ) || (IO8(0x3c492) == 0x10)) && ((IO8(0x3c191) & 0x60) == 0x20)) {
    if ((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) {
      if ((IO8(0x3c492) == 1) ||
          (((IO8(0x3c492) == 4) && ((IO8(0x3c181) & 0x40) == 0)) && ((IO8(0x3c181) & 0x80) == 0)) ||
          (BITS8(0x3c191).b5 == 0)) {
        IO8(0x3c184) = IO8(0x3c184) & 0xf7;
      }
      else {
        IO8(0x3c184) = IO8(0x3c184) | 8;
      }
    }
    else if ((BITS8(0x3c191).b5 == 0)) {
      IO8(0x3c184) = IO8(0x3c184) & 0xf7;
    }
    else {
      IO8(0x3c184) = IO8(0x3c184) | 8;
    }
  }
  if (((BITS8(0x3c190).b5 != 0)) || ((BITS8(0x3c4d2).b7 != 0))) {
    IO8(0x3c184) = IO8(0x3c184) | 1;
  }
  IO8(0x3c185) = IO8(0x3c185) | 3;
  IO8(0x3c186) = IO8(0x3c186) | 0xb;
  return;
}

/* @k10d map_global_value_to_char @ 0x000c49d2
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Returns a character derived from a global value via a lookup table or fixed fallbacks.
 * summary:
 *   The function reads the global DAT_0003c564 and compares it against 0xa4. If the value
 *   is below 0xa4 and within a 0x29 range, it indexes into the string at 0x000f9c88;
 *   otherwise it uses a space or a 0x01 placeholder. The result is offset by DAT_000f9df0
 *   and 0x0f before being returned. No callees are invoked.
 * @end */
signed char __attribute__((noinline, noipa)) ae_map_global_value_to_char(void)

{
  signed char cVar1;
  
  if (IO8(0x3c564) < 0xa4) {
    if (-(uint)IO8(0x3c564) + 0xa4 < 0x29) {
      cVar1 = s_0000000000000000_000f9c88[-(uint)IO8(0x3c564) + 0x1c];
    }
    else {
      cVar1 = ' ';
    }
  }
  else {
    cVar1 = '\x01';
  }
  return cVar1 + DAT_000f9df0 + '\x0f';
}

/* @k10d compute_clamped_index_000c4a06 @ 0x000c4a06
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a value, clamps it to a maximum, and returns a scaled offset.
 * summary:
 *   Calls ae_map_global_value_to_char to get a value. It adds 1, shifts right by 1 (integer
 *   divide by 2), and masks to 16 bits. If the result is greater than 0x3d (61), it is
 *   clamped to 0x3e (62). Finally, it multiplies by 0x20 (32) and adds 0x7bc, returning the
 *   result masked to 16 bits. The specific meaning of the input value and the resulting
 *   offset is not determinable from the pseudocode alone.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_clamped_index(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = ae_map_global_value_to_char();
  uVar2 = iVar1 + 1U >> 1 & 0xffff;
  if (0x3d < uVar2) {
    uVar2 = 0x3e;
  }
  return uVar2 * 0x20 + 0x7bc & 0xffff;
}

/* @k10d clamp_and_scale_value_000c4a26 @ 0x000c4a26
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads a short value, clamps it to 0-125, scales by 16, and adds 0x7bc.
 * summary:
 *   Calls compute_clamped_offset_value_000d8a3a to get a short value. Adds 0x4c, clamps the
 *   result to the range [0, 0x7d] (125), multiplies by 0x10 (16), and adds 0x7bc. Returns
 *   the final 16-bit result.
 * @end */
uint __attribute__((noinline, noipa)) ae_clamp_and_scale_value(uint32_t param_x0)

{
  short sVar2;
  uint uVar1;
  
  sVar2 = afs_compute_clamped_offset_value(param_x0);
  uVar1 = (uint)(short)(sVar2 + 0x4c);
  if ((int)uVar1 < 0) {
    uVar1 = 0;
  }
  if (0x7d < (int)uVar1) {
    uVar1 = 0x7d;
  }
  return (uVar1 & 0xffff) * 0x10 + 0x7bc & 0xffff;
}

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
void __attribute__((noinline, noipa)) ae_process_camera_state_flags(void)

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
  ae_clamp_value_to_range_low();
  ae_clamp_min_to_28();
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
  ae_dispatch_state_machine_b();
  if (((BITS8(0x3c127).b3 != 0)) && (IO8(0x3c565) <= IO8(0x3c576))) {
    BITS8(0x3c582).b2 = 1;
    IO16(0x3c57c) = ae_quantize_value_to_steps();
    ae_dispatch_state_machine_b();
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
  ae_initialize_status_flags();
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
