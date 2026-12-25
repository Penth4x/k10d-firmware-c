/* ae_metering_ops_7.c - Consolidated from 37 single-function .c files.
 * VA range: 0x000c5e80..0x000c6fff. Arithmetic/flag/state-machine names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6c. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d conditional_param_override @ 0x000c5e86
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns param_2, or the result of ae_call_callee_with_fixed_args if bits 2 or 3 of
 *   DAT_0003c58a are set.
 * summary:
 *   Checks bits 2 and 3 of the global DAT_0003c58a. If either is set, it calls
 *   ae_call_callee_with_fixed_args and returns that value, ignoring param_2. Otherwise, it
 *   returns param_2 directly. The role of DAT_0003c58a and ae_call_callee_with_fixed_args is
 *   not determinable from the provided context.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_conditional_param_override(uint32_t param_1,uint32_t param_2)

{
  if (((BITS8(0x3c58a).b2 != 0)) || ((BITS8(0x3c58a).b3 != 0))) {
    param_2 = ae_call_callee_with_fixed_args(param_1);
  }
  return param_2;
}

/* @k10d advance_buffer_pointer_on_event @ 0x000c5ea2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a pointer and its derived value by adding a signed offset if a specific event
 *   condition is met.
 * summary:
 *   The function checks a state flag (DAT_0003c3c1) and several bitmasks in DAT_0003c410,
 *   DAT_0003c581, and DAT_0003c58a. If conditions are met, it calls
 *   ae_compute_and_flag_delta(1) to retrieve a signed offset. It then adds this offset to
 *   DAT_0003c564, clamps the result using clamp_value_to_range_000d9ac0, and updates
 *   DAT_0003c565 via ae_clamp_value_with_flags. It also clears bits 2 and 3 of DAT_0003c58a and calls
 *   ae_check_counter_delta_and_set_flag(1).
 * @end */
void __attribute__((noinline, noipa)) ae_advance_buffer_pointer_on_event(void)

{
  undefined4 uVar1;
  int iVar2;
  
  IO8(0x3c564) = IO8(0x3c47d);
  uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c47d));
  IO8(0x3c565) = (undefined1)uVar1;
  ae_check_counter_delta_and_set_flag(1);
  if (IO8(0x3c3c1) == '\x01') {
    if (((BITS8(0x3c410).b6 == 0)) || ((BITS8(0x3c581).b4 != 0))) {
      iVar2 = ae_compute_and_flag_delta(1);
      if (iVar2 != 0) {
        IO8(0x3c58a) = IO8(0x3c58a) & 0xf3;
        IO8(0x3c564) = IO8(0x3c564) + (signed char)iVar2;
        IO8(0x3c564) = afs_clamp_value_to_range(IO8(0x3c564),0x1c,0xa4);
        uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
        IO8(0x3c565) = (undefined1)uVar1;
        ae_check_counter_delta_and_set_flag(1);
      }
    }
    else if (((IO8(0x3c58a) & 8) != 0) && (iVar2 = ae_compute_and_flag_delta(1), iVar2 != 0)) {
      IO8(0x3c58a) = IO8(0x3c58a) & 0xf3;
      IO8(0x3c564) = IO8(0x3c564) + (signed char)iVar2;
      IO8(0x3c564) = afs_clamp_value_to_range(IO8(0x3c564),0x1c,0xa4);
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
      IO8(0x3c565) = (undefined1)uVar1;
      ae_check_counter_delta_and_set_flag(1);
    }
  }
  return;
}

/* @k10d adjust_buffer_pointer_and_flags @ 0x000c5f52
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a pointer and associated state variable based on a conditional offset
 *   calculation.
 * summary:
 *   The function copies a value from DAT_0003c47d to DAT_0003c564 and calls ae_clamp_value_with_flags.
 *   If DAT_0003c3c1 is 1, it checks flags in DAT_0003c410 and DAT_0003c581. If conditions
 *   are met, it calls ae_compute_and_flag_delta, adds the result to DAT_0003c564, passes it to
 *   clamp_value_to_range_000d9ac0, and updates DAT_0003c565. It also clears bit 2 of
 *   DAT_0003c58a.
 * @end */
void __attribute__((noinline, noipa)) ae_adjust_buffer_pointer_and_flags(void)

{
  undefined4 uVar1;
  int iVar2;
  
  IO8(0x3c564) = IO8(0x3c47d);
  uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c47d));
  IO8(0x3c565) = (undefined1)uVar1;
  ae_check_counter_delta_and_set_flag(1);
  if (IO8(0x3c3c1) == '\x01') {
    if (((BITS8(0x3c410).b6 == 0)) || ((BITS8(0x3c581).b4 != 0))) {
      iVar2 = ae_compute_and_flag_delta(1);
      if (iVar2 != 0) {
        IO8(0x3c58a) = IO8(0x3c58a) & 0xf3;
        IO8(0x3c564) = IO8(0x3c564) + (signed char)iVar2;
        IO8(0x3c564) = afs_clamp_value_to_range(IO8(0x3c564),0x1c,0xa4);
        uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
        IO8(0x3c565) = (undefined1)uVar1;
        ae_check_counter_delta_and_set_flag(1);
      }
    }
    else if (((IO8(0x3c58a) & 8) != 0) && (iVar2 = ae_compute_and_flag_delta(1), iVar2 != 0)) {
      IO8(0x3c58a) = IO8(0x3c58a) & 0xf3;
      IO8(0x3c564) = IO8(0x3c564) + (signed char)iVar2;
      IO8(0x3c564) = afs_clamp_value_to_range(IO8(0x3c564),0x1c,0xa4);
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
      IO8(0x3c565) = (undefined1)uVar1;
      ae_check_counter_delta_and_set_flag(1);
    }
  }
  return;
}

/* @k10d FUN_000c6002 @ 0x000c6002
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_update_counter_and_adjust_value(void)

{
  undefined4 uVar1;
  int iVar2;
  
  IO8(0x3c565) = IO8(0x3c480);
  uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c480));
  IO8(0x3c564) = (undefined1)uVar1;
  ae_update_status_flag_bits_c();
  ae_check_counter_delta_and_set_flag(2);
  if (IO8(0x3c3c1) == '\x01') {
    if (((BITS8(0x3c410).b6 == 0)) || ((BITS8(0x3c581).b4 != 0))) {
      iVar2 = ae_compute_and_flag_delta(2);
      if (iVar2 != 0) {
        IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
        IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
        IO8(0x3c565) = afs_clamp_value_to_range(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
        uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (undefined1)uVar1;
        ae_update_status_flag_bits_c();
        ae_check_counter_delta_and_set_flag(2);
      }
    }
    else if (((IO8(0x3c58a) & 0x80) != 0) && (iVar2 = ae_compute_and_flag_delta(1), iVar2 != 0)) {
      IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
      IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
      IO8(0x3c565) = afs_clamp_value_to_range(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
      uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
      IO8(0x3c564) = (undefined1)uVar1;
      ae_update_status_flag_bits_c();
      ae_check_counter_delta_and_set_flag(2);
    }
  }
  return;
}

/* @k10d FUN_000c60c4 @ 0x000c60c4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_update_counter_and_adjust_value_b(void)

{
  undefined4 uVar1;
  int iVar2;
  
  IO8(0x3c565) = IO8(0x3c480);
  uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c480));
  IO8(0x3c564) = (undefined1)uVar1;
  ae_update_status_flag_bits_c();
  ae_check_counter_delta_and_set_flag(2);
  if (IO8(0x3c3c1) == '\x01') {
    if (((BITS8(0x3c410).b6 == 0)) || ((BITS8(0x3c581).b4 != 0))) {
      iVar2 = ae_compute_and_flag_delta(2);
      if (iVar2 != 0) {
        IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
        IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
        IO8(0x3c565) = afs_clamp_value_to_range(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
        uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (undefined1)uVar1;
        ae_update_status_flag_bits_c();
        ae_check_counter_delta_and_set_flag(2);
      }
    }
    else if (((IO8(0x3c58a) & 0x80) != 0) && (iVar2 = ae_compute_and_flag_delta(1), iVar2 != 0)) {
      IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
      IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
      IO8(0x3c565) = afs_clamp_value_to_range(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
      uVar1 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
      IO8(0x3c564) = (undefined1)uVar1;
      ae_update_status_flag_bits_c();
      ae_check_counter_delta_and_set_flag(2);
    }
  }
  return;
}

/* @k10d FUN_000c617a @ 0x000c617a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_compute_offset_and_update_flags(void)

{
  IO8(0x3c564) = ae_compute_signed_offset_value_b(0);
  ae_update_status_flag_bits_c();
  ae_check_counter_delta_and_set_flag(2);
  return;
}

/* @k10d update_pair_with_mode_offsets @ 0x000c6190
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates two byte ae_values in DAT_0003c496/0003c497 based on mode flags and offset
 *   calculations.
 * summary:
 *   The function reads state flags from DAT_0003c4d0, DAT_0003c4d2, and DAT_0003c4d3 to
 *   determine how to process input parameters. It calculates differences between
 *   DAT_0003c47d/0003c480 and the stored ae_values, then applies these offsets to update
 *   DAT_0003c496 and DAT_0003c497. It calls ae_dispatch_mode_change_event with ae_values from
 *   DAT_0003c47d/0003c480 or param_1, and ae_store_and_dispatch_event in one branch, and
 *   clears bit 4 of DAT_0003c4d2 upon completion.
 * @end */
void __attribute__((noinline, noipa)) ae_update_pair_with_mode_offsets(uint32_t param_1,byte param_2)

{
  undefined2 uVar1;
  signed char cVar2;
  signed char cVar3;
  
  uVar1 = IO16(0x3c562);
  cVar3 = '\0';
  cVar2 = '\0';
  if ((BITS8(0x3c4d2).b4 == 0)) {
    if ((BITS8(0x3c4d3).b2 == 0)) {
      IO8(0x3c564) = (byte)param_1;
      IO16(0x3c562) = uVar1;
      IO8(0x3c565) = param_2;
    }
    else {
      if ((BITS8(0x3c4d0).b5 != 0)) {
        if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
          cVar3 = '\0';
          cVar2 = IO8(0x3c480) - IO8(0x3c497);
        }
        else if (IO8(0x3c3ba) == '\x01') {
          cVar3 = IO8(0x3c47d) - IO8(0x3c496);
          cVar2 = '\0';
        }
        else {
          cVar3 = IO8(0x3c47d) - IO8(0x3c496);
          cVar2 = IO8(0x3c480) - IO8(0x3c497);
        }
      }
      IO16(0x3c562) = IO16(0x3c58e);
      ae_store_and_dispatch_event(__frv_reg_unset(4), __frv_reg_unset(5));
      IO16(0x3c562) = uVar1;
      if ((BITS8(0x3c4d0).b5 != 0)) {
        if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
          IO8(0x3c496) = IO8(0x3c564);
          IO8(0x3c497) = IO8(0x3c565) - cVar2;
          IO8(0x3c565) = IO8(0x3c497);
        }
        else if (IO8(0x3c3ba) == '\x01') {
          IO8(0x3c496) = IO8(0x3c564) - cVar3;
          IO8(0x3c497) = IO8(0x3c565);
          IO8(0x3c564) = IO8(0x3c496);
        }
        else {
          IO8(0x3c496) = IO8(0x3c564) - cVar3;
          IO8(0x3c497) = IO8(0x3c565) - cVar2;
          IO8(0x3c564) = IO8(0x3c496);
          IO8(0x3c565) = IO8(0x3c497);
        }
      }
    }
  }
  else {
    if ((BITS8(0x3c4d0).b5 != 0)) {
      if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
        cVar3 = '\0';
        cVar2 = IO8(0x3c480) - IO8(0x3c497);
      }
      else if (IO8(0x3c3ba) == '\x01') {
        cVar3 = IO8(0x3c47d) - IO8(0x3c496);
        cVar2 = '\0';
      }
      else {
        cVar3 = IO8(0x3c47d) - IO8(0x3c496);
        cVar2 = IO8(0x3c480) - IO8(0x3c497);
      }
    }
    if ((BITS8(0x3c4df).b3 == 0)) {
      ae_dispatch_mode_change_event(IO8(0x3c47d),IO8(0x3c480));
    }
    else {
      ae_dispatch_mode_change_event(param_1,IO8(0x3c480));
    }
    if ((BITS8(0x3c4d3).b2 != 0)) {
      IO16(0x3c58e) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
    }
    if ((BITS8(0x3c4d0).b5 != 0)) {
      if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
        IO8(0x3c496) = IO8(0x3c564);
        IO8(0x3c497) = IO8(0x3c565) - cVar2;
        IO8(0x3c565) = IO8(0x3c497);
      }
      else if (IO8(0x3c3ba) == '\x01') {
        IO8(0x3c496) = IO8(0x3c564) - cVar3;
        IO8(0x3c497) = IO8(0x3c565);
        IO8(0x3c564) = IO8(0x3c496);
      }
      else {
        IO8(0x3c496) = IO8(0x3c564) - cVar3;
        IO8(0x3c497) = IO8(0x3c565) - cVar2;
        IO8(0x3c564) = IO8(0x3c496);
        IO8(0x3c565) = IO8(0x3c497);
      }
    }
    BITS8(0x3c4d2).b4 = 0;
  }
  return;
}

/* @k10d store_value_and_clear_flag @ 0x000c63b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Stores param_1 into DAT_0003c564, and if bit 3 of DAT_0003c4d2 is set, overwrites it
 *   with ae_compute_signed_offset_value_b(0), calls ae_update_state_pointer, and clears
 *   bit 3.
 * summary:
 *   Writes the input byte to global DAT_0003c564. Checks bit 3 (mask 0x8) of global
 *   DAT_0003c4d2; if set, replaces the stored value with the return of
 *   ae_compute_signed_offset_value_b(0), invokes ae_update_state_pointer, and clears bit 3
 *   in DAT_0003c4d2. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_store_value_and_clear_flag(uint8_t param_1)

{
  IO8(0x3c564) = param_1;
  if ((BITS8(0x3c4d2).b3 != 0)) {
    IO8(0x3c564) = ae_compute_signed_offset_value_b(0);
    ae_update_state_pointer();
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xf7;
  }
  return;
}

/* @k10d dispatch_mode_change_event @ 0x000c63d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Routes a mode change event based on a state flag, storing parameters and calling
 *   specific handlers.
 * summary:
 *   Checks DAT_0003c3ba and DAT_0003c4df to determine the current state. If state is 2 or
 *   bit 3 of DAT_0003c4df is set, it processes param_1 via ae_clamp_value_with_flags and calls
 *   ae_update_byte_from_two_callees. If state is 1, it processes param_2 via
 *   ae_call_callee_with_fixed_args and calls ae_update_state_pointer. Otherwise, it calls
 *   ae_compute_and_store_clamped_value and ae_add_offset_by_mode_and_store. It also calls
 *   ae_check_counter_delta_and_set_flag with a mode indicator (1 or 2) in the first two
 *   branches.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_mode_change_event(uint32_t param_1,uint32_t param_2)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
    uVar1 = ae_clamp_value_with_flags(param_1);
    IO8(0x3c565) = (undefined1)uVar1;
    IO8(0x3c564) = (undefined1)param_1;
    ae_update_byte_from_two_callees();
    ae_check_counter_delta_and_set_flag(1);
  }
  else if (IO8(0x3c3ba) == '\x01') {
    uVar1 = ae_call_callee_with_fixed_args(param_2);
    IO8(0x3c564) = (undefined1)uVar1;
    IO8(0x3c565) = (undefined1)param_2;
    ae_update_state_pointer();
    ae_check_counter_delta_and_set_flag(2);
  }
  else {
    ae_compute_and_store_clamped_value();
    ae_add_offset_by_mode_and_store();
  }
  return;
}

/* @k10d store_and_dispatch_event @ 0x000c6430
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Stores two byte parameters into global state variables and calls a dispatch function
 *   with a mode code.
 * summary:
 *   The function writes param_1 and param_2 to DAT_0003c564 and DAT_0003c565, potentially
 *   overwriting them with return ae_values from ae_clamp_value_with_flags or ae_call_callee_with_fixed_args
 *   based on flags in DAT_0003c4df and range checks. It then calls
 *   ae_check_counter_delta_and_set_flags with either 1 or 2, followed by either
 *   ae_update_byte_from_two_callees or ae_update_state_pointer. The specific logic branches on
 *   bit 1 and bit 2 of DAT_0003c4df and compares param_2 against ae_values in DAT_0003c576 and
 *   DAT_0003c577.
 * @end */
void __attribute__((noinline, noipa)) ae_store_and_dispatch_event(uint param_1,uint param_2)

{
  undefined4 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  bVar3 = (byte)param_1;
  if ((BITS8(0x3c4df).b1 == 0)) {
    uVar2 = (undefined1)param_2;
    if ((IO8(0x3c4df) & 4) == 0) {
      if (((uint)IO8(0x3c576) < (param_2 & 0xff)) && ((param_2 & 0xff) < (uint)IO8(0x3c577))) {
        IO8(0x3c564) = bVar3;
        IO8(0x3c565) = uVar2;
        uVar1 = ae_clamp_value_with_flags(param_1 & 0xff);
        IO8(0x3c565) = (undefined1)uVar1;
        ae_check_counter_delta_and_set_flags(1);
        ae_update_byte_from_two_callees();
      }
      else {
        IO8(0x3c564) = bVar3;
        IO8(0x3c565) = uVar2;
        uVar1 = ae_call_callee_with_fixed_args(param_2 & 0xff);
        IO8(0x3c564) = (byte)uVar1;
        ae_check_counter_delta_and_set_flags(2);
        ae_update_state_pointer();
      }
    }
    else {
      uVar1 = ae_call_callee_with_fixed_args(param_2);
      IO8(0x3c564) = (byte)uVar1;
      IO8(0x3c565) = uVar2;
      ae_check_counter_delta_and_set_flags(2);
      ae_update_state_pointer();
    }
  }
  else {
    uVar1 = ae_clamp_value_with_flags(param_1);
    IO8(0x3c565) = (undefined1)uVar1;
    IO8(0x3c564) = bVar3;
    ae_check_counter_delta_and_set_flags(1);
    ae_update_byte_from_two_callees();
  }
  return;
}

/* @k10d FUN_000c64ce @ 0x000c64ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_add_offset_by_mode_and_store(void)

{
  undefined1 uVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = add_signed_offset_by_mode(IO8(0x3c564),0);
    IO8(0x3c480) = add_signed_offset_by_mode(IO8(0x3c565),0);
  }
  else {
    uVar1 = add_byte_offset_by_mode(IO8(0x3c564),0);
    IO8(0x3c480) = add_byte_offset_by_mode(IO8(0x3c565),0);
  }
  IO8(0x3c47d) = uVar1;
  IO8(0x3c47e) = uVar1;
  IO8(0x3c564) = uVar1;
  IO8(0x3c481) = IO8(0x3c480);
  IO8(0x3c565) = IO8(0x3c480);
  return;
}

/* @k10d update_byte_from_two_callees @ 0x000c6534
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls one of two functions based on a flag and stores the result in two byte globals.
 * summary:
 *   Checks the byte at DAT_0003c3ac. If zero, it calls add_signed_offset_by_mode with
 *   DAT_0003c565 and 0; otherwise it calls add_byte_offset_by_mode with the same arguments.
 *   The return value is stored into DAT_0003c480, then copied to DAT_0003c481 and
 *   DAT_0003c565. The specific roles of the callees and the data globals are not
 *   determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) ae_update_byte_from_two_callees(void)

{
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c480) = add_signed_offset_by_mode(IO8(0x3c565),0);
  }
  else {
    IO8(0x3c480) = add_byte_offset_by_mode(IO8(0x3c565),0);
  }
  IO8(0x3c481) = IO8(0x3c480);
  IO8(0x3c565) = IO8(0x3c480);
  return;
}

/* @k10d update_state_pointer @ 0x000c6570
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state pointer by calling one of two helper functions based on a flag.
 * summary:
 *   Checks the flag at DAT_0003c3ac. If zero, calls add_signed_offset_by_mode; otherwise
 *   calls add_byte_offset_by_mode, passing DAT_0003c564 and 0. Stores the result in
 *   DAT_0003c47d, then copies it to DAT_0003c47e and DAT_0003c564. The specific role of the
 *   helper functions and the data structures is not determinable from the provided
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_pointer(void)

{
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c47d) = add_signed_offset_by_mode(IO8(0x3c564),0);
  }
  else {
    IO8(0x3c47d) = add_byte_offset_by_mode(IO8(0x3c564),0);
  }
  IO8(0x3c47e) = IO8(0x3c47d);
  IO8(0x3c564) = IO8(0x3c47d);
  return;
}

/* @k10d compute_and_store_two_byte_result @ 0x000c65ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a value via two helper calls, sets bits in a flag word based on status bits,
 *   and stores the results in two adjacent bytes.
 * summary:
 *   The function selects an input value (0xa4 or DAT_0003c571) based on bit 0 of
 *   DAT_0003c58b. It passes this to ae_clamp_value_with_offset, then the result to
 *   ae_clamp_value_with_flags. Depending on bits 2 and 3 of DAT_0003c58a, it sets bit 6 or 7 of
 *   DAT_0003c4d7 and calls ae_clamp_value_and_set_flags_a with the intermediate results
 *   and constant 0x1c. Finally, it stores the low bytes of the last two return ae_values into
 *   DAT_0003c565 and DAT_0003c564.
 * @end */
void __attribute__((noinline, noipa)) ae_compute_and_store_two_byte_result(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  
  uVar3 = IO8(0x3c571);
  if ((BITS8(0x3c58b).b0 == 0)) {
    uVar3 = 0xa4;
  }
  uVar1 = ae_clamp_value_with_offset(uVar3);
  uVar2 = ae_clamp_value_with_flags(uVar1);
  if ((BITS8(0x3c58a).b2 == 0)) {
    if ((BITS8(0x3c58a).b3 != 0)) {
      IO8(0x3c4d7) = IO8(0x3c4d7) | 0x40;
      uVar1 = ae_clamp_value_and_set_flags_a(uVar2,0x1c,uVar3);
    }
  }
  else {
    IO8(0x3c4d7) = IO8(0x3c4d7) | 0x80;
    uVar1 = ae_clamp_value_and_set_flags_a(uVar2,0x1c,uVar3);
  }
  IO8(0x3c565) = (signed char)uVar2;
  IO8(0x3c564) = (signed char)uVar1;
  return;
}

/* @k10d clamp_value_with_offset @ 0x000c660e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clamps an input value against a computed limit derived from global state and a lookup
 *   table.
 * summary:
 *   The function calculates a limit value (iVar1) based on the sign of DAT_0003c49a and a
 *   lookup table at 0x000fa098, adding or subtracting from DAT_0003c564. It then clamps
 *   param_1 to this limit if param_1 is smaller, setting bit 7 (0x80) of DAT_0003c4d7. It
 *   further clamps the result to a minimum of 0x1c (28), setting bit 6 (0x40) of
 *   DAT_0003c4d7 if the value was below this minimum. The final clamped value is returned.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_value_with_offset(int param_1)

{
  int iVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    iVar1 = IO8(0x3c49a) * 4 + (uint)IO8(0x3c564);
  }
  else if (IO8(0x3c49a) < '\0') {
    iVar1 = (uint)IO8(0x3c564) - (uint)(byte)((uint8_t *)&DAT_000fa098)[-(int)IO8(0x3c49a)];
  }
  else {
    iVar1 = (uint)IO8(0x3c564) + (uint)(byte)((uint8_t *)&DAT_000fa098)[IO8(0x3c49a)];
  }
  if (param_1 <= iVar1) {
    BITS8(0x3c4d7).b7 = 1;
    iVar1 = param_1;
  }
  if (iVar1 < 0x1d) {
    BITS8(0x3c4d7).b6 = 1;
    iVar1 = 0x1c;
  }
  return iVar1;
}

/* @k10d call_callee_with_fixed_args @ 0x000c6672
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes ae_clamp_value_and_set_flags_a with param_1 and the constants 0x1c and
 *   0xa4.
 * summary:
 *   This function is a thin wrapper that forwards its single argument to
 *   ae_clamp_value_and_set_flags_a along with two fixed integer constants (0x1c and
 *   0xa4). It performs no other operations and returns immediately. The role of
 *   ae_clamp_value_and_set_flags_a is unknown, so the specific behavior of this wrapper
 *   cannot be determined.
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_call_callee_with_fixed_args(uint32_t param_1)

{
  undefined4 uVar1;
  
  uVar1 = ae_clamp_value_and_set_flags_a(param_1,0x1c,0xa4);
  return uVar1;
}

/* @k10d clamp_value_and_set_flags_000c6682 @ 0x000c6682
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a value between two bounds and sets bits 0x40 and 0x80 in a status word when
 *   clamping occurs.
 * summary:
 *   The function takes a value (param_1), a lower bound (param_2), and an upper bound
 *   (param_3). It first clears all bits in DAT_0003c58a except bits 2 and 3 (mask 0xc). It
 *   then compares the value against the lower bound; if the value is below the lower bound,
 *   it sets bit 0x40 in DAT_0003c58a and uses the lower bound as the result. It then
 *   compares the result against the upper bound; if the result is above the upper bound, it
 *   sets bit 0x80 in DAT_0003c58a and uses the upper bound as the result. The function
 *   returns the clamped value. The role of DAT_0003c58a and DAT_0003c562 is not
 *   determinable from the pseudocode alone.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_value_and_set_flags_a(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  IO8(0x3c58a) = IO8(0x3c58a) & 0xc;
  iVar1 = (uint)IO16(0x3c562) - param_1;
  if ((int)((uint)IO16(0x3c562) - param_1) < param_2) {
    BITS8(0x3c58a).b6 = 1;
    iVar1 = param_2;
  }
  if (param_3 < iVar1) {
    BITS8(0x3c58a).b7 = 1;
    iVar1 = param_3;
  }
  return iVar1;
}

/* @k10d FUN_000c66b0 @ 0x000c66b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) ae_clamp_value_with_flags(uint32_t param_1)

{
  undefined4 uVar1;
  
  uVar1 = ae_clamp_value_and_set_flags_b(param_1,IO8(0x3c576),IO8(0x3c577));
  return uVar1;
}

/* @k10d clamp_value_and_set_flags_000c66c8 @ 0x000c66c8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a value between two bounds and sets bits 2 and 3 of a status word when clamping
 *   occurs.
 * summary:
 *   The function takes a value (param_1), a lower bound (param_2), and an upper bound
 *   (param_3). It first clears bits 2 and 3 of the global DAT_0003c58a. If the value is
 *   below the lower bound, it sets bit 2 and uses the lower bound as the result. If the
 *   result is above the upper bound, it sets bit 3 and uses the upper bound as the result.
 *   The final clamped value is returned in r4.
 * @end */
int __attribute__((noinline, noipa)) ae_clamp_value_and_set_flags_b(int param_1,int param_2,int param_3)

{
  int iVar1;
  
  IO8(0x3c58a) = IO8(0x3c58a) & 0xc0;
  iVar1 = (uint)IO16(0x3c562) - param_1;
  if ((int)((uint)IO16(0x3c562) - param_1) < param_2) {
    BITS8(0x3c58a).b2 = 1;
    iVar1 = param_2;
  }
  if (param_3 < iVar1) {
    BITS8(0x3c58a).b3 = 1;
    iVar1 = param_3;
  }
  return iVar1;
}

/* @k10d compute_signed_offset_value_000c66f6 @ 0x000c66f6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects a signed 7-bit value from one of three globals based on mode flags, adds a base
 *   offset, and optionally passes the result through ae_call_callee_with_fixed_args.
 * summary:
 *   The function reads DAT_0003c440 and DAT_0003c127 to choose between DAT_000f9de1,
 *   DAT_000f9de0, or DAT_000f9ddf, sign-extending the lower 7 bits using bit 7 (or bit 3
 *   for DAT_000f9de0). It adds either DAT_0003c576 or the constant 0x4c to this signed
 *   value. If param_1 is not 1, the sum is passed to ae_call_callee_with_fixed_args;
 *   otherwise, the raw sum is returned. The role of the specific globals and the exact
 *   nature of the offset (e.g., exposure, position, or index) is not determinable from the
 *   pseudocode alone.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_signed_offset_value_b(int param_1)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  
  if (IO8(0x3c440) == '\x11') {
    uVar1 = DAT_000f9de1 & 0x7f;
    if ((DAT_000f9de1 & 0x80) != 0) {
      uVar1 = -uVar1;
    }
  }
  else if (((BITS8(0x3c127).b3 == 0)) && ((BITS8(0x3c127).b0 == 0))) {
    if ((BITS8(0x3c127).b2 == 0)) {
      if ((BITS8(0x3c127).b1 == 0)) {
        uVar1 = 0;
      }
      else {
        uVar1 = DAT_000f9de1 & 0x7f;
        if ((DAT_000f9de1 & 0x80) != 0) {
          uVar1 = -uVar1;
        }
      }
    }
    else {
      uVar1 = DAT_000f9de0 & 0x7f;
      if ((DAT_000f9de0 & 8) != 0) {
        uVar1 = -uVar1;
      }
    }
  }
  else {
    uVar1 = DAT_000f9ddf & 0x7f;
    if ((DAT_000f9ddf & 0x80) != 0) {
      uVar1 = -uVar1;
    }
  }
  uVar2 = (uint)IO8(0x3c576);
  if (((BITS8(0x3c127).b1 != 0)) || (IO8(0x3c440) == '\x11')) {
    uVar2 = 0x4c;
  }
  iVar3 = uVar2 + uVar1;
  if (param_1 != 1) {
    iVar3 = ae_call_callee_with_fixed_args(iVar3);
  }
  return iVar3;
}

/* @k10d compute_centered_offset @ 0x000c67be
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Returns a clamped offset value derived from a queried length and a fixed reference
 *   size.
 * summary:
 *   Calls ae_compute_flag_based_value to obtain a value; if positive, calls
 *   divide_two_integers with argument 0x1086 and computes (0x157 - result) / 2. The result
 *   is clamped to a minimum of 0x6c (108). If the initial query is not positive, returns
 *   the default 0x7c (124). No MMIO or global state is touched.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_centered_offset(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x7c;
  iVar1 = ae_compute_flag_based_value();
  if (0 < iVar1) {
    iVar1 = divide_two_integers(0x1086, __frv_reg_unset(5));
    iVar2 = (0x157 - iVar1) / 2;
    if (iVar2 < 0x6c) {
      iVar2 = 0x6c;
    }
  }
  return iVar2;
}

/* @k10d check_counter_delta_and_set_flag @ 0x000c6834
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Compares a computed counter delta against a threshold and sets a bit in a status word
 *   if out of range.
 * summary:
 *   The function selects a value from either DAT_0003c565 or the return of
 *   ae_compute_signed_offset_value_b(1) based on bit 0 of DAT_0003c129. It calculates a
 *   difference involving DAT_0003c562, DAT_0003c564, and the selected value. If the
 *   absolute difference exceeds 2, it sets specific bits (0x4, 0x8, or 0xc) in DAT_0003c580
 *   depending on the value of param_1 (0, 1, or other).
 * @end */
void __attribute__((noinline, noipa)) ae_check_counter_delta_and_set_flag(int param_1)

{
  uint uVar1;
  int iVar2;
  
  if ((BITS8(0x3c129).b0 == 0)) {
    uVar1 = (uint)IO8(0x3c565);
  }
  else {
    uVar1 = ae_compute_signed_offset_value_b(1);
  }
  iVar2 = ((uint)IO16(0x3c562) - (uint)IO8(0x3c564)) - uVar1;
  if ((2 < iVar2) || (iVar2 < -2)) {
    if (param_1 == 0) {
      IO8(0x3c580) = IO8(0x3c580) | 0xc;
    }
    else if (param_1 == 1) {
      IO8(0x3c580) = IO8(0x3c580) | 4;
    }
    else {
      IO8(0x3c580) = IO8(0x3c580) | 8;
    }
  }
  return;
}

/* @k10d compute_and_flag_delta @ 0x000c688c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes the difference between two globals and sets a status flag in a third global
 *   based on the input parameter.
 * summary:
 *   The function first masks the lower 6 bits of DAT_0003c580. It then checks if the
 *   difference between _DAT_0003c562 and DAT_0003c564 is not equal to DAT_0003c565. If they
 *   differ, it sets one of the upper three bits of DAT_0003c580 (0x80, 0x40, or 0xc0)
 *   depending on whether param_1 is 0, 1, or other. Finally, it returns the computed
 *   difference. No callees are invoked.
 * @end */
int __attribute__((noinline, noipa)) ae_compute_and_flag_delta(int param_1)

{
  IO8(0x3c580) = IO8(0x3c580) & 0x3f;
  if ((uint)IO16(0x3c562) - (uint)IO8(0x3c564) != (uint)IO8(0x3c565)) {
    if (param_1 == 0) {
      IO8(0x3c580) = IO8(0x3c580) | 0xc0;
    }
    else if (param_1 == 1) {
      BITS8(0x3c580).b6 = 1;
    }
    else {
      BITS8(0x3c580).b7 = 1;
    }
  }
  return ((uint)IO16(0x3c562) - (uint)IO8(0x3c564)) - (uint)IO8(0x3c565);
}

/* @k10d check_counter_delta_and_set_flags @ 0x000c68ca
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Compares a counter delta against a +/-2 threshold and sets status bits in DAT_0003c580
 *   and DAT_0003c58a based on param_1.
 * summary:
 *   Calculates iVar1 as the difference between DAT_0003c58e and DAT_0003c564 minus
 *   DAT_0003c565. If the magnitude exceeds 2, it sets bits 2-3 in DAT_0003c580 depending on
 *   param_1 (1, 2, or other). It then checks specific bits in DAT_0003c58a (0x8, 0x4 for
 *   param_1==1; 0x80, 0x40 for param_1==2), sets corresponding higher bits, updates
 *   DAT_0003c564 or DAT_0003c565 with the calculated difference, and calls
 *   ae_update_state_pointer or ae_update_byte_from_two_callees respectively.
 * @end */
void __attribute__((noinline, noipa)) ae_check_counter_delta_and_set_flags(int param_1)

{
  int iVar1;
  
  iVar1 = ((uint)IO16(0x3c58e) - (uint)IO8(0x3c564)) - (uint)IO8(0x3c565);
  if ((2 < iVar1) || (iVar1 < -2)) {
    if (param_1 == 1) {
      BITS8(0x3c580).b2 = 1;
    }
    else if (param_1 == 2) {
      BITS8(0x3c580).b3 = 1;
    }
    else {
      IO8(0x3c580) = IO8(0x3c580) | 0xc;
    }
  }
  if (param_1 == 1) {
    if ((BITS8(0x3c58a).b3 != 0)) {
      BITS8(0x3c58a).b4 = 1;
      IO8(0x3c564) = (signed char)IO16(0x3c58e) - IO8(0x3c565);
      ae_update_state_pointer();
    }
    if ((IO8(0x3c58a) & 4) != 0) {
      IO8(0x3c58a) = IO8(0x3c58a) | 0x20;
      IO8(0x3c564) = (signed char)IO16(0x3c58e) - IO8(0x3c565);
      ae_update_state_pointer();
    }
  }
  else if (param_1 == 2) {
    if ((IO8(0x3c58a) & 0x80) != 0) {
      IO8(0x3c58a) = IO8(0x3c58a) | 1;
      IO8(0x3c565) = (byte)((uint)IO16(0x3c58e) - (uint)IO8(0x3c564));
      ae_update_byte_from_two_callees();
    }
    if ((IO8(0x3c58a) & 0x40) != 0) {
      IO8(0x3c58a) = IO8(0x3c58a) | 2;
      IO8(0x3c565) = (signed char)IO16(0x3c58e) - IO8(0x3c564);
      ae_update_byte_from_two_callees();
    }
  }
  return;
}

/* @k10d update_status_flag_bits_000c6958 @ 0x000c6958
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets or clears bits 4 and 5 of a status word based on a counter threshold and a mode
 *   byte.
 * summary:
 *   Calls ae_compute_adjusted_byte_value to get a value, compares it against a masked counter
 *   in DAT_0003c564. If the counter is below the value and under 0x80, it sets bits 4 and 5
 *   (0x30) in DAT_0003c58c. It then clears those same bits if DAT_0003c440 is 0x08, 0x11,
 *   or 0x07. The role of the specific status bits and mode ae_values is not determinable from
 *   the code alone.
 * @end */
void __attribute__((noinline, noipa)) ae_update_status_flag_bits_c(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = ae_compute_adjusted_byte_value();
  uVar2 = IO8(0x3c564) + 1 & 0xfc;
  if ((uVar2 < uVar1) && (uVar2 < 0x80)) {
    IO8(0x3c58c) = IO8(0x3c58c) | 0x30;
  }
  if (((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) || (IO8(0x3c440) == '\a')) {
    IO8(0x3c58c) = IO8(0x3c58c) & 0xcf;
  }
  return;
}

/* @k10d compute_adjusted_byte_value @ 0x000c69a0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a byte value derived from DAT_000f9ddd, conditionally adjusted by a call to
 *   ae_compute_and_write_scaled_value.
 * summary:
 *   The function initializes a return value to 0x70. If bit 3 of DAT_0003c127 is set, it
 *   extracts the lower 3 bits of DAT_000f9ddd, negates the value if bit 7 of DAT_000f9ddd
 *   is set, calls ae_compute_and_write_scaled_value with argument 0x70, and combines the
 *   result with the extracted value using a bitwise AND with 0xfc. The final byte is
 *   returned in r4.
 * @end */
uint __attribute__((noinline, noipa)) ae_compute_adjusted_byte_value(void)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = 0x70;
  if ((BITS8(0x3c127).b3 != 0)) {
    uVar1 = DAT_000f9ddd & 7;
    if ((DAT_000f9ddd & 0x80) != 0) {
      uVar1 = -uVar1;
    }
    iVar2 = ae_compute_and_write_scaled_value();
    uVar1 = iVar2 + uVar1 & 0xfc;
  }
  return uVar1;
}

/* @k10d toggle_bit7_and_count @ 0x000c69dc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Toggles bit 7 of DAT_0003c4d5 based on bit 7 of DAT_0003c000 and increments a counter
 *   if conditions are met.
 * summary:
 *   The function checks bit 7 of DAT_0003c000. If clear, it sets bit 7 of DAT_0003c4d5 if
 *   it was clear, and if DAT_0003c491 bit 0 is set, it increments DAT_0003c4a2, resetting
 *   it to 0 if it exceeds 3. If bit 7 of DAT_0003c000 is set, it clears bit 7 of
 *   DAT_0003c4d5. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_toggle_bit7_and_count(void)

{
  if ((BITS8(0x3c000).b7 == 0)) {
    if ((((BITS8(0x3c4d5).b7 == 0)) &&
        (IO8(0x3c4d5) = IO8(0x3c4d5) | 0x80, (BITS8(0x3c491).b0 != 0))) &&
       (IO8(0x3c4a2) = IO8(0x3c4a2) + 1, 3 < IO8(0x3c4a2))) {
      IO8(0x3c4a2) = 0;
    }
  }
  else {
    BITS8(0x3c4d5).b7 = 0;
  }
  return;
}

/* @k10d process_key_event_flags @ 0x000c6a10
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates key state and mode flags to update event status bits and trigger a handler.
 * summary:
 *   The function reads a status byte (DAT_0003c4d2) and clears bit 0 if specific mode
 *   conditions are met. It then branches on a mode identifier (DAT_0003c440) and other
 *   flags to set various status bits (e.g., 0x40 in DAT_0003c410) and call
 *   pa_set_3c021_b2_2. The logic appears to manage state transitions for
 *   input events or mode changes.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_and_set_flag_bits_by_mode(void)

{
  byte bVar1;
  byte bVar2;
  bool bVar3;
  
  bVar1 = IO8(0x3c4d2) & 0xfd;
  if (((BITS8(0x3c000).b1 == 0)) || ((BITS8(0x3c410).b2 == 0))) {
    bVar2 = IO8(0x3c4d2) & 1;
    IO8(0x3c4d2) = bVar1;
    if ((bVar2 == 0) && (IO8(0x3c4d2) = bVar1 | 1, (BITS8(0x3c036).b7 != 0))) {
      if ((BITS8(0x3c035).b4 == 0)) {
        if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) != 6)) && (IO8(0x3c440) != 7)) {
          bVar3 = false;
          if ((IO8(0x3c440) == 3) && ((IO8(0x3c3c0) == '\x03' || (IO8(0x3c3c0) == '\x04')))) {
            bVar3 = true;
          }
          if (!bVar3) {
            bVar3 = false;
            if ((IO8(0x3c440) == 2) && ((IO8(0x3c3bf) == '\x04' || (IO8(0x3c3bf) == '\x03')))) {
              bVar3 = true;
            }
            if (((!bVar3) && (IO8(0x3c440) != 8)) && (IO8(0x3c440) != 0x11)) {
              IO8(0x3c410) = IO8(0x3c410) | 0x40;
              IO8(0x3c486) = 0xff;
              IO8(0x3c485) = IO8(0x3c3ad);
              IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
              IO8(0x3c4a6) = 0;
            }
          }
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 4)) || (IO8(0x3c440) == 5) ||
              ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 0)) &&
               ((IO8(0x3c3bd) != '\0' && (IO8(0x3c3bd) != '\x04')))) ||
              ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 6)) &&
               ((IO8(0x3c3be) == '\x01' || (IO8(0x3c3be) == '\x02'))))) {
        IO8(0x3c4d2) = bVar1 | 3;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          pa_set_3c021_b2_2();
        }
      }
      else if (((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 8)) {
        if ((((BITS8(0x3c4de).b0 == 0)) && (IO8(0x3c4d2) = bVar1 | 0x11, (IO8(0x3f326) & 2) != 0)) &&
           ((IO8(0x3c023) & 1) == 0)) {
          pa_set_3c021_b2_2();
        }
      }
      else if (IO8(0x3c440) == 0x11) {
        if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
          if (((BITS8(0x3c1eb).b5 == 0)) || ((BITS8(0x3c038).b1 != 0))) {
            if ((((BITS8(0x3c038).b1 != 0)) && (IO8(0x3c4d2) = bVar1 | 9, (IO8(0x3f326) & 2) != 0))
               && ((IO8(0x3c023) & 1) == 0)) {
              pa_set_3c021_b2_2();
            }
          }
          else {
            IO8(0x3c4d2) = bVar1 | 9;
            if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
              pa_set_3c021_b2_2();
            }
          }
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 7)) && ((BITS8(0x3c000).b7 != 0))
              ) {
        IO8(0x3c4d2) = bVar1 | 0x11;
        if (((IO8(0x3f326) & 2) != 0) && ((IO8(0x3c023) & 1) == 0)) {
          pa_set_3c021_b2_2();
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 3)) && ((BITS8(0x3c000).b7 != 0))
              ) {
        if ((IO8(0x3c3c0) == '\x03') || (IO8(0x3c3c0) == '\x04')) {
          IO8(0x3c410) = IO8(0x3c410) | 0x40;
          IO8(0x3c486) = 0xff;
          IO8(0x3c485) = IO8(0x3c3ad);
          IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
          IO8(0x3c4a6) = 0;
        }
      }
      else if ((((IO8(0x3c393) & 0x10) == 0) && (IO8(0x3c440) == 2)) && ((BITS8(0x3c000).b7 != 0))
              ) {
        if ((IO8(0x3c3bf) == '\x03') || (IO8(0x3c3bf) == '\x04')) {
          IO8(0x3c410) = IO8(0x3c410) | 0x40;
          IO8(0x3c486) = 0xff;
          IO8(0x3c485) = IO8(0x3c3ad);
          IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
          IO8(0x3c4a6) = 0;
        }
      }
      else if ((((((IO8(0x3c393) & 0x10) == 0) && (8 < IO8(0x3c440))) && (IO8(0x3c440) < 0x11)) &&
               ((BITS8(0x3c000).b7 != 0))) &&
              ((IO8(0x3c3bf) == '\x03' || (IO8(0x3c3bf) == '\x04')))) {
        IO8(0x3c410) = IO8(0x3c410) | 0x40;
        IO8(0x3c486) = 0xff;
        IO8(0x3c485) = IO8(0x3c3ad);
        IO8(0x3c4db) = IO8(0x3c4db) | 0x12;
        IO8(0x3c4a6) = 0;
      }
    }
  }
  else {
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0xfc;
  }
  return;
}

/* @k10d select_table_by_masked_index_000c6d4a @ 0x000c6d4a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a pointer from a table using a masked and shifted value from a global variable.
 * summary:
 *   The function reads the global variable DAT_0003c036, masks it with 0x7f, and shifts it
 *   right by 5 bits to create an index. It then uses this index to select a pointer from
 *   the table starting at DAT_000fa104 and stores the result in DAT_0003c471. No other side
 *   effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_select_table_by_masked_index_a(void)

{
  IO8(0x3c471) = ((uint8_t *)&DAT_000fa104)[(IO8(0x3c036) & 0x7f) >> 5];
  return;
}

/* @k10d select_table_entry_by_mask @ 0x000c6d62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects an entry from a table at 0x000fa108 using bits 4-5 of a global index and stores
 *   the pointer in a global.
 * summary:
 *   The function reads the global DAT_0003c037, masks it with 0x3f, and shifts right by 4
 *   to extract a 2-bit index (0-3). It uses this index to select one of four pointers from
 *   the table starting at 0x000fa108 and stores the result in DAT_0003c461. No other side
 *   effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_select_table_entry_by_mask(void)

{
  IO8(0x3c461) = ((uint8_t *)&DAT_000fa108)[(IO8(0x3c037) & 0x3f) >> 4];
  return;
}

/* @k10d select_table_by_masked_index_000c6d7a @ 0x000c6d7a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a pointer from a table using a masked and shifted value from a global variable.
 * summary:
 *   The function reads the global variable DAT_0003c035, masks it with 0x7f, and shifts it
 *   right by 5 bits to create an index. It then uses this index to select a pointer from
 *   the table starting at DAT_000fa10c and stores the result in DAT_0003c464. No other side
 *   effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) ae_select_table_by_masked_index_b(void)

{
  IO8(0x3c464) = ((uint8_t *)&DAT_000fa10c)[(IO8(0x3c035) & 0x7f) >> 5];
  return;
}

/* @k10d select_indexed_value @ 0x000c6d92
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a value from one of two 16-entry tables based on two flag bits and stores it in
 *   a global variable.
 * summary:
 *   The function checks bit 0 of DAT_0003c022 and bit 1 of DAT_0003f327. If the first flag
 *   is clear, it writes 0 to DAT_0003c4a3. Otherwise, it uses the lower 4 bits of
 *   DAT_0003c080 as an index to select a value from either the table at 0x000fa110 or
 *   0x000fa120, depending on the second flag, and stores the result in DAT_0003c4a3. No
 *   other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) ae_select_indexed_value(void)

{
  if ((BITS8(0x3c022).b0 == 0)) {
    IO8(0x3c4a3) = 0;
  }
  else if ((BITS8(0x3f327).b1 == 0)) {
    IO8(0x3c4a3) = ((uint8_t *)&DAT_000fa120)[IO8(0x3c080) & 0xf];
  }
  else {
    IO8(0x3c4a3) = ((uint8_t *)&DAT_000fa110)[IO8(0x3c080) & 0xf];
  }
  return;
}

/* @k10d update_state_flags_000c6dd0 @ 0x000c6dd0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple state flag bytes based on complex conditional logic and calls four
 *   helper functions.
 * summary:
 *   The function evaluates a series of bit flags in DAT_0003ce06, DAT_0003ce08, and
 *   DAT_0003c035 to determine control flow. Depending on the state, it modifies bits in
 *   DAT_0003c4d5 and DAT_0003c4de, and conditionally invokes
 *   ae_update_state_flags_and_value_a, ae_update_state_flags_and_value_b,
 *   ae_update_state_flags_and_value_c, and ae_update_state_flags_and_value_d. It
 *   also sets DAT_0003c468 to 6 and updates DAT_0003ce09 under specific conditions.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_a(void)

{
  if ((((BITS8(0x3ce06).b5 == 0)) || ((BITS8(0x3ce06).b6 == 0))) || ((BITS8(0x3ce08).b3 != 0))) {
    if ((BITS8(0x3c035).b4 == 0)) {
      IO8(0x3c4d5) = IO8(0x3c4d5) & 0xb0;
    }
    else {
      if (IO8(0x3c464) == '\x02') {
        if ((BITS8(0x3c4dd).b0 == 0)) {
          if ((((IO8(0x3c127) & 2) == 0) && ((IO8(0x3c127) & 4) == 0)) &&
             ((((IO8(0x3c127) & 0x10) == 0 &&
               (((IO8(0x3c127) & 0x40) == 0 && ((IO8(0x3c127) & 0x80) == 0)))) ||
              ((BITS8(0x3c114).b0 != 0))))) {
            ae_update_state_flags_and_value_a();
            ae_update_state_flags_and_value_b();
            ae_update_state_flags_and_value_c();
            ae_update_state_flags_and_value_d();
            if (((IO8(0x3c3b3) == '\x02') && ((BITS8(0x3c030).b3 == 0))) &&
               ((BITS8(0x3c393).b4 == 0))) {
              IO8(0x3c468) = 6;
              if ((IO8(0x3c4d5) & 0x40) == 0) {
                IO8(0x3c4de) = IO8(0x3c4de) | 0x80;
              }
              IO8(0x3c4d5) = IO8(0x3c4d5) | 0x40;
            }
            else {
              BITS8(0x3c4d5).b6 = 0;
            }
          }
        }
        else {
          ae_update_state_flags_and_value_a();
          ae_update_state_flags_and_value_b();
          ae_update_state_flags_and_value_c();
          ae_update_state_flags_and_value_d();
        }
      }
      else {
        BITS8(0x3c4d5).b6 = 0;
      }
      if ((IO8(0x3ce00) & 0xe0) != 0) {
        if ((IO8(0x3c4de) & 0x80) != 0) {
          BITS8(0x3ce09).b3 = 1;
        }
        IO8(0x3c4de) = IO8(0x3c4de) & 0x7f;
      }
    }
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xb0;
  }
  return;
}

/* @k10d update_state_flags_and_value_000c6ea2 @ 0x000c6ea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies a 12-byte table to the stack, updates bit flags in DAT_0003c4d5, and stores a
 *   computed value to DAT_0003c468.
 * summary:
 *   The function initializes a local array by copying 12 bytes from PTR_LAB_000fa138. It
 *   then manipulates bit flags in DAT_0003c4d5 based on the state of DAT_0003c035 and
 *   DAT_0003c3b8. Finally, it selects a value from the local array (or a default) and
 *   writes it to DAT_0003c468 if the value is not 0xff. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_and_value_a(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint auStack_34 [12];
  int iVar4;
  
  iVar4 = 0x2c;
  do {
    iVar3 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&PTR_LAB_000fa138 + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((BITS8(0x3c035).b3 == 0)) {
    if ((BITS8(0x3c4d5).b0 == 0)) {
      BITS8(0x3c4d5).b0 = 1;
      if (IO8(0x3c3b8) == '\0') {
        BITS8(0x3c4de).b7 = 1;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x4e;
  }
  else {
    BITS8(0x3c4d5).b0 = 0;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}

/* @k10d update_state_flags_and_value_000c6f10 @ 0x000c6f10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a 12-byte block from DAT_000fa164 to the stack and updates flags in DAT_0003c4d5
 *   and DAT_0003c4de based on DAT_0003c035 and DAT_0003c3b8.
 * summary:
 *   The function first copies 12 bytes (0x2c down to 0) from DAT_000fa164 into a local
 *   stack array. It then checks bit 2 of DAT_0003c035. If clear, it sets bits 2, 3, and 6
 *   of DAT_0003c4d5 (and bit 7 of DAT_0003c4de if DAT_0003c3b8 is zero), and selects a
 *   value from the stack array or a default of 6. If bit 2 of DAT_0003c035 is set, it
 *   clears bit 2 of DAT_0003c4d5. Finally, it stores the selected value into DAT_0003c468
 *   if it is not 0xff. No MMIO or known peripheral registers are accessed.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_and_value_b(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint auStack_34 [12];
  int iVar4;
  
  iVar4 = 0x2c;
  do {
    iVar3 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&DAT_000fa164 + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((BITS8(0x3c035).b2 == 0)) {
    if ((BITS8(0x3c4d5).b1 == 0)) {
      BITS8(0x3c4d5).b1 = 1;
      if (IO8(0x3c3b8) == '\0') {
        BITS8(0x3c4de).b7 = 1;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x4c;
  }
  else {
    BITS8(0x3c4d5).b1 = 0;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}

/* @k10d update_state_flags_and_value_000c6f7c @ 0x000c6f7c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a 12-byte block from DAT_000fa190 to the stack and updates flags in DAT_0003c4d5
 *   and DAT_0003c4de based on DAT_0003c035 and DAT_0003c3b8.
 * summary:
 *   The function first copies 12 bytes (0x2c down to 0) from DAT_000fa190 into a local
 *   stack array. It then checks bit 0 of DAT_0003c035. If clear, it sets bits 2, 3, and 5
 *   of DAT_0003c4d5 (and bit 7 of DAT_0003c4de if DAT_0003c3b8 is zero), and selects a
 *   value from the stack array or a default of 6. If bit 0 of DAT_0003c035 is set, it
 *   clears bit 2 of DAT_0003c4d5. Finally, it stores the selected value into DAT_0003c468
 *   if it is not 0xff. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_and_value_c(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint auStack_34 [12];
  int iVar4;
  
  iVar4 = 0x2c;
  do {
    iVar3 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&DAT_000fa190 + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((BITS8(0x3c035).b0 == 0)) {
    if ((BITS8(0x3c4d5).b2 == 0)) {
      BITS8(0x3c4d5).b2 = 1;
      if (IO8(0x3c3b8) == '\0') {
        BITS8(0x3c4de).b7 = 1;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x48;
  }
  else {
    BITS8(0x3c4d5).b2 = 0;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}

/* @k10d update_state_flags_and_value_000c6fe6 @ 0x000c6fe6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a 12-byte block from DAT_000fa1bc to the stack and updates flags in DAT_0003c4d5
 *   based on DAT_0003c035 and DAT_0003c3b8.
 * summary:
 *   The function first copies 12 bytes (0x2c down to 0) from DAT_000fa1bc into a local
 *   stack array. It then checks bit 1 of DAT_0003c035; if clear, it sets bit 3 of
 *   DAT_0003c4d5 (and bit 7 if DAT_0003c3b8 is zero) and bit 6, then selects a value from
 *   the stack array based on DAT_0003c468. If bit 1 of DAT_0003c035 is set, it clears bit 3
 *   of DAT_0003c4d5. Finally, it stores the selected value into DAT_0003c468 if it is not
 *   0xff. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_flags_and_value_d(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint auStack_34 [12];
  int iVar4;
  
  iVar4 = 0x2c;
  do {
    iVar3 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&DAT_000fa1bc + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((BITS8(0x3c035).b1 == 0)) {
    if ((BITS8(0x3c4d5).b3 == 0)) {
      BITS8(0x3c4d5).b3 = 1;
      if (IO8(0x3c3b8) == '\0') {
        BITS8(0x3c4de).b7 = 1;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    BITS8(0x3c4d5).b6 = 1;
  }
  else {
    BITS8(0x3c4d5).b3 = 0;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}
