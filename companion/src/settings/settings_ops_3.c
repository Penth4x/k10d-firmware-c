/* settings_ops_3.c - Companion Settings Operations Part 3 (0xf3d86..0xf4e16)
 * Consolidated from 27 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d copy_byte_to_two_globals_000f3d86 @ 0x000f3d86
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies the value of DAT_0003c479 into DAT_0003c478 and DAT_0003c477.
 * summary:
 *   The function performs two simple memory assignments, reading from DAT_0003c479 and
 *   writing to DAT_0003c478 and DAT_0003c477. No other operations, branches, or function
 *   calls are present. The roles of these specific data symbols are not determinable from
 *   the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) copy_byte_to_two_globals(void)

{
  IO8(0x3c478) = IO8(0x3c479);
  IO8(0x3c477) = IO8(0x3c479);
  return;
}

/* @k10d copy_byte_to_two_globals_000f3d9c @ 0x000f3d9c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies the value of DAT_0003c47c into DAT_0003c47b and DAT_0003c47a.
 * summary:
 *   The function performs two simple memory assignments, reading from DAT_0003c47c and
 *   writing to DAT_0003c47b and DAT_0003c47a. No other operations, branches, or function
 *   calls are present. The roles of these global variables are not determinable from the
 *   provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) copy_byte_to_two_globals_1(void)

{
  IO8(0x3c47b) = IO8(0x3c47c);
  IO8(0x3c47a) = IO8(0x3c47c);
  return;
}

/* @k10d select_and_store_result @ 0x000f3db2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls one of two functions based on a flag and stores the result in a global variable.
 * summary:
 *   Checks the value of DAT_0003c3ac. If it is zero, it calls add_signed_offset_by_mode
 *   with arguments DAT_0003c48c and 1; otherwise, it calls add_byte_offset_by_mode with the
 *   same arguments. The return value is stored in DAT_0003c48b and then copied to
 *   DAT_0003c48a. The specific roles of the callees and the data globals are unknown.
 * @end */
void __attribute__((noinline, noipa)) select_and_store_result(void)

{
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c48b) = add_signed_offset_by_mode(IO8(0x3c48c),1);
  }
  else {
    IO8(0x3c48b) = add_byte_offset_by_mode(IO8(0x3c48c),1);
  }
  IO8(0x3c48a) = IO8(0x3c48b);
  return;
}

/* @k10d select_and_store_value_000f3df0 @ 0x000f3df0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects a value from one of two functions based on a flag and stores it in multiple
 *   global variables.
 * summary:
 *   Checks the flag at DAT_0003c3ac to decide whether to call add_signed_offset_by_mode or
 *   add_byte_offset_by_mode with arguments DAT_0003c489 and 3. The result is stored in
 *   DAT_0003c488 and copied to DAT_0003c487. If DAT_0003c440 equals 6, the result is also
 *   copied to DAT_0003c483. The specific roles of the callees and the meaning of the global
 *   variables are not determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) select_and_store_value(void)

{
  if (IO8(0x3c3ac) == '\0') {
    IO8(0x3c488) = add_signed_offset_by_mode(IO8(0x3c489),3);
  }
  else {
    IO8(0x3c488) = add_byte_offset_by_mode(IO8(0x3c489),3);
  }
  IO8(0x3c487) = IO8(0x3c488);
  if (IO8(0x3c440) == '\x06') {
    IO8(0x3c483) = IO8(0x3c488);
  }
  return;
}

/* @k10d FUN_000f3e40 @ 0x000f3e40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) dispatch_on_flag_zero_b(void)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((((IO8(0x3c440) != 1) && (IO8(0x3c440) != 2)) && ((IO8(0x3c440) < 9 || (0x10 < IO8(0x3c440))))
      ) && (((IO8(0x3c4de) & 1) == 0 && ((IO8(0x3c4df) & 8) == 0)))) {
    if (((IO8(0x3c4de) & 2) == 0) && ((IO8(0x3c440) != 3 && (IO8(0x3c440) != 5)))) {
      if ((IO8(0x3c440) == 0) || (IO8(0x3c440) == 4)) {
        IO8(0x3c440) = 5;
        IO8(0x3c47e) = IO8(0x3c47f);
      }
    }
    else {
      IO8(0x3c47e) = IO8(0x3c47f);
    }
    if (IO8(0x3c440) == 5) {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c564) = IO8(0x3c47e);
      uVar1 = ae_clamp_value_with_flags((uint)IO8(0x3c47e));
      IO8(0x3c565) = (byte)uVar1;
      ae_check_counter_delta_and_set_flag(1);
      if (((BITS8(0x3c58a).b2 != 0)) || ((BITS8(0x3c58a).b3 != 0))) {
        uVar2 = ae_call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (byte)uVar2;
        uVar2 = dispatch_on_flag_zero(uVar2 & 0xff);
        IO8(0x3c47e) = (byte)uVar2;
        IO8(0x3c47e) = afs_clamp_value_to_range(uVar2 & 0xff,0x1c,IO8(0x3c578));
      }
    }
    else if (((IO8(0x3c440) == 8 || IO8(0x3c440) == 7)) && ((IO8(0x3c4d3) & 4) != 0)) {
      IO8(0x3c47e) = afs_clamp_value_to_range(IO8(0x3c47e),0x1c,IO8(0x3c578));
      IO8(0x3c4df) = IO8(0x3c4df) | 2;
      ae_process_camera_state_flags();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfd;
    }
    else {
      uVar1 = dispatch_on_flag_zero((uint)IO8(0x3c47e));
      IO8(0x3c47e) = (byte)uVar1;
    }
    IO8(0x3c47e) = afs_clamp_value_to_range(IO8(0x3c47e),0x1c,IO8(0x3c578));
  }
  return;
}

/* @k10d dispatch_on_flag_zero_000f3f7a @ 0x000f3f7a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls one of two helper functions based on whether a global flag is zero.
 * summary:
 *   Checks the global DAT_0003c3ac. If it is zero, calls add_signed_offset_by_mode with
 *   param_1 and 0; otherwise calls add_byte_offset_by_mode with param_1 and 0. The callees
 *   are unnamed, so the specific behavior is not determinable.
 * @end */
uint32_t __attribute__((noinline, noipa)) dispatch_on_flag_zero(uint32_t param_1)

{
  undefined4 uVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = add_signed_offset_by_mode(param_1,0);
  }
  else {
    uVar1 = add_byte_offset_by_mode(param_1,0);
  }
  return uVar1;
}

/* @k10d FUN_000f3fa0 @ 0x000f3fa0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) clear_flag_bits_if_condition_met_b(void)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (((IO8(0x3c440) != '\x01') && (IO8(0x3c440) != '\x03')) && (IO8(0x3c440) != '\x11')) {
    if (((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x02')) ||
       ((IO8(0x3c440) == '\x04' || (IO8(0x3c440) == '\a')))) {
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    else if ((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x05')) {
      IO8(0x3c440) = '\x04';
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    if (IO8(0x3c576) < IO8(0x3c481)) {
      uVar1 = dispatch_based_on_flag((uint)IO8(0x3c481));
      IO8(0x3c481) = (byte)uVar1;
    }
    IO8(0x3c481) = afs_clamp_value_to_range(IO8(0x3c481),IO8(0x3c576),IO8(0x3c577));
    uVar2 = dispatch_based_on_flag((uint)IO8(0x3c481));
    IO8(0x3c481) = (byte)uVar2;
    if ((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x05')) {
      IO8(0x3c440) = '\x04';
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    else if (IO8(0x3c440) == '\x04') {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c565) = IO8(0x3c481);
      uVar1 = ae_call_callee_with_fixed_args(uVar2 & 0xff);
      IO8(0x3c564) = (byte)uVar1;
      ae_update_status_flag_bits_c();
      ae_check_counter_delta_and_set_flag(2);
      if (((BITS8(0x3c58a).b6 != 0)) || ((BITS8(0x3c58a).b7 != 0))) {
        uVar2 = ae_clamp_value_with_flags((uint)IO8(0x3c564));
        IO8(0x3c565) = (byte)uVar2;
        uVar2 = dispatch_based_on_flag(uVar2 & 0xff);
        IO8(0x3c481) = (byte)uVar2;
        IO8(0x3c481) = afs_clamp_value_to_range(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
      }
    }
    else if (((IO8(0x3c440) == '\b' || IO8(0x3c440) == '\a')) && ((BITS8(0x3c4d3).b2 != 0))) {
      IO8(0x3c481) = afs_clamp_value_to_range(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
      IO8(0x3c4df) = IO8(0x3c4df) | 4;
      ae_process_camera_state_flags();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfb;
    }
    else {
      IO8(0x3c481) = afs_clamp_value_to_range(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
    }
  }
  return;
}

/* @k10d dispatch_based_on_flag @ 0x000f4152
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls one of two functions based on a global flag if a parameter exceeds a threshold.
 * summary:
 *   Checks if param_1 is greater than DAT_0003c576. If so, it branches on DAT_0003c3ac: if
 *   null, it calls add_signed_offset_by_mode(param_1, 0); otherwise, it calls
 *   add_byte_offset_by_mode(param_1, 0). The specific roles of the callees and globals are
 *   unknown.
 * @end */
int __attribute__((noinline, noipa)) dispatch_based_on_flag(int param_1)

{
  if ((int)(uint)IO8(0x3c576) < param_1) {
    if (IO8(0x3c3ac) == '\0') {
      param_1 = add_signed_offset_by_mode(param_1,0);
    }
    else {
      param_1 = add_byte_offset_by_mode(param_1,0);
    }
  }
  return param_1;
}

/* @k10d clear_flag_bits_if_condition_met_000f4184 @ 0x000f4184
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Conditionally clears specific bits in two global byte variables and resets two other
 *   globals.
 * summary:
 *   Checks if bit 4 (0x10) is set in DAT_0003c4df. If so, it clears bit 2 (0xdf mask) in
 *   DAT_0003c4d0 and bit 3 (0xe7 mask) in DAT_0003c4d3, while also zeroing DAT_0003c44a and
 *   DAT_0003c041. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_bits_if_condition_met(void)

{
  if ((BITS8(0x3c4df).b4 != 0)) {
    IO8(0x3c44a) = 0;
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c041) = 0;
    IO8(0x3c4d3) = IO8(0x3c4d3) & 0xe7;
  }
  return;
}

/* @k10d update_status_flags_000f41ac @ 0x000f41ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple byte-level status flags based on current state conditions.
 * summary:
 *   The function clears two flags, then conditionally sets or clears specific bits in
 *   several status bytes (DAT_0003c4d7, DAT_0003c4df, DAT_0003c4d6, DAT_0003c491,
 *   DAT_0003c48b) based on the ae_values of other status registers. It calls
 *   compute_state_and_update_flags and four other functions
 *   (ae_select_table_by_masked_index_b, ae_select_table_entry_by_mask,
 *   ae_select_table_by_masked_index_a, ae_select_indexed_value) at the end.
 * @end */
void __attribute__((noinline, noipa)) update_status_flags_1(void)

{
  byte bVar1;
  
  IO8(0x3c4de) = 0;
  IO8(0x3c4df) = 0;
  if (((BITS8(0x3c4d6).b0 != 0)) && ((BITS8(0x3c412).b0 != 0))) {
    if (IO8(0x3c3a2) == '\0') {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0xef | 0x20;
    }
    else {
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0xdf | 0x10;
    }
  }
  compute_state_and_update_flags();
  if (((BITS8(0x3c036).b7 == 0)) && ((IO8(0x3c393) & 0x10) == 0)) {
    if ((IO8(0x3c440) != '\x01') && ((BITS8(0x3c4de).b0 == 0))) {
      bVar1 = IO8(0x3c4df) | 0x20;
      if ((IO8(0x3c440) == '\x11') && ((IO8(0x3c4df) & 8) != 0)) {
        bVar1 = IO8(0x3c4df) & 0xdf;
      }
    }
    else {
      bVar1 = IO8(0x3c4df) & 0xdf;
    }
    IO8(0x3c4df) = bVar1;
    if (((((IO8(0x3f326) & 0x10) != 0) && ((IO8(0x3c4df) & 0x20) != 0)) &&
        (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))) && ((BITS8(0x3c4d0).b0 == 0))) {
      IO8(0x3c44c) = 0;
      IO8(0x3c450) = 0;
    }
  }
  if ((((((IO8(0x3c4df) & 0x20) == 0) && ((IO8(0x3c393) & 0x10) == 0)) &&
       ((BITS8(0x3c000).b7 == 0))) &&
      (((BITS8(0x3c4de).b5 == 0) && (((BITS8(0x3c000).b1 == 0) || ((BITS8(0x3c410).b2 == 0))))))) &&
     ((IO8(0x3c393) & 0x10) == 0)) {
    IO8(0x3c48b) = 0x40;
  }
  if ((((IO8(0x3f326) & 1) == 0) || ((BITS8(0x3c000).b0 != 0))) || ((BITS8(0x3c035).b3 != 0))) {
    if ((((IO8(0x3f326) & 1) != 0) && ((BITS8(0x3c000).b7 == 0))) && ((BITS8(0x3c035).b2 == 0))) {
      BITS8(0x3c4d6).b3 = 1;
    }
  }
  else {
    BITS8(0x3c491).b0 = 1;
  }
  ae_select_table_by_masked_index_b();
  ae_select_table_entry_by_mask();
  ae_select_table_by_masked_index_a();
  ae_select_indexed_value();
  return;
}

/* @k10d compute_state_and_update_flags @ 0x000f42e4
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a state value from global flags and updates associated status bits and
 *   counters.
 * summary:
 *   The function reads several global flag variables (DAT_0003c412, DAT_0003c4d7,
 *   DAT_0003c036) to determine a state value stored in DAT_0003c440. It updates status bits
 *   in DAT_0003c4de and DAT_0003c4df based on the computed state and other conditions.
 *   Depending on the final state value, it calls one of three sub-functions
 *   (select_and_store_mode_value, update_state_flag_based_on_mode_000f4694,
 *   update_state_flag_based_on_mode_000f46f2) and sets additional flags in DAT_0003c4db.
 * @end */
void __attribute__((noinline, noipa)) compute_state_and_update_flags(void)

{
  bool bVar1;
  bool bVar2;
  uint uVar3;
  
  bVar1 = false;
  bVar2 = false;
  if ((BITS8(0x3c412).b1 == 0)) {
    if (((BITS8(0x3c4d7).b4 == 0)) && ((BITS8(0x3c4d7).b5 != 0))) {
      if ((IO8(0x3c036) & 0x1f) >> 1 == 9) {
        uVar3 = (uint)IO8(0x3c441);
        if ((BITS8(0x3c4d7).b2 == 0)) {
          BITS8(0x3c4de).b0 = 0;
        }
        else {
          BITS8(0x3c4de).b0 = 1;
        }
        if ((BITS8(0x3c4d7).b3 == 0)) {
          BITS8(0x3c4df).b3 = 0;
        }
        else {
          BITS8(0x3c4df).b3 = 1;
        }
      }
      else {
        uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc890)[(IO8(0x3c036) & 0x1f) >> 1];
        if ((BITS8(0x3c129).b0 != 0)) {
          uVar3 = uVar3 + 9;
        }
      }
    }
    else {
      uVar3 = (uint)IO8(0x3c441);
      if (((BITS8(0x3c129).b0 == 0)) || (8 < uVar3)) {
        if (((BITS8(0x3c129).b0 == 0)) && (8 < uVar3)) {
          uVar3 = uVar3 - 9;
        }
      }
      else {
        uVar3 = uVar3 + 9;
      }
      if ((uVar3 == 4) || (uVar3 == 5)) {
        uVar3 = 0;
      }
      if ((BITS8(0x3c4d7).b2 == 0)) {
        BITS8(0x3c4de).b0 = 0;
      }
      else {
        BITS8(0x3c4de).b0 = 1;
      }
      if ((BITS8(0x3c4d7).b3 == 0)) {
        BITS8(0x3c4df).b3 = 0;
      }
      else {
        BITS8(0x3c4df).b3 = 1;
      }
    }
  }
  else {
    if ((BITS8(0x3c129).b0 == 0)) {
      uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc86c)[IO8(0x3c442)];
      if ((IO8(0x3c442) == 9) || (IO8(0x3c442) == 0xc)) {
        bVar1 = true;
      }
      else if ((IO8(0x3c442) == 0x10) || (IO8(0x3c442) == 0x11)) {
        bVar2 = true;
      }
    }
    else {
      uVar3 = (uint)(byte)((uint8_t *)&DAT_000fc87e)[IO8(0x3c442)];
      if ((IO8(0x3c442) == 9) || (IO8(0x3c442) == 0xc)) {
        bVar1 = true;
      }
      else if ((IO8(0x3c442) == 0x10) || (IO8(0x3c442) == 0x11)) {
        bVar2 = true;
      }
    }
    BITS8(0x3c412).b1 = 0;
  }
  IO8(0x3c440) = (byte)uVar3;
  if ((((uVar3 == 0) && (IO8(0x3c3bd) != '\0')) && (IO8(0x3c3bd) != '\x04')) ||
     (uVar3 != 0)) {
    if ((BITS8(0x3c393).b4 == 0)) {
      if (IO8(0x3c498) != '\0') {
        BITS8(0x3c4df).b1 = 1;
      }
      if (IO8(0x3c499) != '\0') {
        BITS8(0x3c4df).b2 = 1;
      }
    }
    if ((IO8(0x3c440) == 0) && ((BITS8(0x3c4d2).b1 != 0))) {
      IO8(0x3c49a) = 0;
    }
  }
  else {
    if (((((BITS8(0x3c036).b7 != 0)) && ((BITS8(0x3c000).b7 != 0))) &&
        ((BITS8(0x3c035).b4 != 0))) && ((IO8(0x3c3bd) == '\0' || (IO8(0x3c3bd) == '\x04')))) {
      if (IO8(0x3c498) != '\0') {
        BITS8(0x3c4df).b1 = 1;
      }
      if (IO8(0x3c499) != '\0') {
        BITS8(0x3c4df).b2 = 1;
      }
    }
    if (((IO8(0x3c441) == 0) || (IO8(0x3c441) == 4)) || (IO8(0x3c441) == 5)) {
      IO8(0x3c440) = IO8(0x3c441);
    }
    if (IO8(0x3c440) == 0) {
      select_and_store_mode_value();
    }
    else if (IO8(0x3c440) == 5) {
      update_state_flag_based_on_mode();
    }
    else if (IO8(0x3c440) == 4) {
      update_state_flag_based_on_mode_1();
    }
  }
  IO8(0x3c444) = IO8(0x3c3bc);
  switch(IO8(0x3c440)) {
  case 0:
    IO8(0x3c4de) = IO8(0x3c4de) | 4;
    break;
  case 1:
    IO8(0x3c444) = '\0';
    IO8(0x3c4df) = IO8(0x3c4df) | 0x10;
    IO8(0x3c4de) = IO8(0x3c4de) | 100;
    break;
  case 6:
    IO8(0x3c4de) = IO8(0x3c4de) | 4;
    if ((BITS8(0x3c4d2).b1 != 0)) {
      IO8(0x3c49a) = 0;
      IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
    }
    break;
  case 7:
    IO8(0x3c4de) = IO8(0x3c4de) | 2;
    break;
  case 8:
  case 0x11:
    if (((IO8(0x3c036) & 0x1f) >> 1 == 0xe) || (bVar1)) {
      BITS8(0x3c4de).b0 = 1;
    }
    else if ((((IO8(0x3c036) & 0x1f) >> 1 == 0xc) || ((IO8(0x3c036) & 0x1f) >> 1 == 0xd)) || (bVar2)
            ) {
      BITS8(0x3c4df).b3 = 1;
    }
    IO8(0x3c4de) = IO8(0x3c4de) | 0x22;
  }
  if ((IO8(0x3c440) != IO8(0x3c441)) || (IO8(0x3c444) != IO8(0x3c445))) {
    IO8(0x3c49a) = 0;
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
  }
  BITS8(0x3c4db).b5 = 0;
  if ((((IO8(0x3c440) == 3) && ((IO8(0x3c3c0) == '\x03' || (IO8(0x3c3c0) == '\x04')))) ||
      ((IO8(0x3c440) == 2 && ((IO8(0x3c3bf) == '\x03' || (IO8(0x3c3bf) == '\x04')))))) ||
     ((8 < IO8(0x3c440) &&
      (((IO8(0x3c440) < 0x11 && (IO8(0x3c3bf) == '\x03')) ||
       ((8 < IO8(0x3c440) && ((IO8(0x3c440) < 0x11 && (IO8(0x3c3bf) == '\x04')))))))))) {
    BITS8(0x3c4db).b5 = 1;
  }
  return;
}

/* @k10d select_and_store_mode_value @ 0x000f4614
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Selects between two helper functions based on state flags and stores the result in a
 *   mode variable.
 * summary:
 *   The function checks the value of DAT_0003c3bd (0 or 4) and bits 1 and 2 of DAT_0003c4df
 *   to determine a branch. It sets DAT_0003c440 to either 4 or 5. Depending on the branch,
 *   it calls either dispatch_based_on_flag or dispatch_on_flag_zero_000f3f7a with arguments
 *   from DAT_0003c565 or DAT_0003c564, respectively, and stores the return value in
 *   DAT_0003c480/DAT_0003c481 or DAT_0003c47e. The specific meaning of the state variables
 *   and helper functions is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) select_and_store_mode_value(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3bd) == '\0') || (IO8(0x3c3bd) == '\x04')) {
    if ((BITS8(0x3c4df).b1 == 0)) {
      if ((IO8(0x3c4df) & 4) != 0) {
        if (IO8(0x3c3bd) == '\0') {
          IO8(0x3c440) = 4;
          uVar1 = dispatch_based_on_flag((uint)IO8(0x3c565));
          IO8(0x3c480) = (undefined1)uVar1;
          IO8(0x3c481) = IO8(0x3c480);
        }
        else {
          IO8(0x3c440) = 5;
          uVar1 = dispatch_on_flag_zero((uint)IO8(0x3c564));
          IO8(0x3c47e) = (undefined1)uVar1;
        }
      }
    }
    else if (IO8(0x3c3bd) == '\0') {
      IO8(0x3c440) = 5;
      uVar1 = dispatch_on_flag_zero((uint)IO8(0x3c564));
      IO8(0x3c47e) = (undefined1)uVar1;
    }
    else {
      IO8(0x3c440) = 4;
      uVar1 = dispatch_based_on_flag((uint)IO8(0x3c565));
      IO8(0x3c480) = (undefined1)uVar1;
      IO8(0x3c481) = IO8(0x3c480);
    }
  }
  return;
}

/* @k10d update_state_flag_based_on_mode_000f4694 @ 0x000f4694
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets DAT_0003c440 to 4 or 0 based on the ae_values of DAT_0003c3bd and DAT_0003c4d2.
 * summary:
 *   Checks if DAT_0003c3bd is 0 or 4. If so, it checks bit 1 of DAT_0003c4d2. If bit 1 is
 *   clear, it further checks bits in DAT_0003c4df against the value of DAT_0003c3bd. If the
 *   conditions match, it sets DAT_0003c440 to 4 and calls dispatch_based_on_flag, storing
 *   the result in DAT_0003c480 and DAT_0003c481. If bit 1 of DAT_0003c4d2 is set, it sets
 *   DAT_0003c440 to 0.
 * @end */
void __attribute__((noinline, noipa)) update_state_flag_based_on_mode(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3bd) == '\0') || (IO8(0x3c3bd) == '\x04')) {
    if ((BITS8(0x3c4d2).b1 == 0)) {
      if ((((BITS8(0x3c4df).b2 != 0)) && (IO8(0x3c3bd) == '\0')) ||
         (((BITS8(0x3c4df).b1 != 0) && (IO8(0x3c3bd) == '\x04')))) {
        IO8(0x3c440) = 4;
        uVar1 = dispatch_based_on_flag((uint)IO8(0x3c565));
        IO8(0x3c480) = (undefined1)uVar1;
        IO8(0x3c481) = IO8(0x3c480);
      }
    }
    else {
      IO8(0x3c440) = 0;
    }
  }
  return;
}

/* @k10d update_state_flag_based_on_mode_000f46f2 @ 0x000f46f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets DAT_0003c440 to 5 or 0 based on the ae_values of DAT_0003c3bd and bit flags in
 *   DAT_0003c4d2 and DAT_0003c4df.
 * summary:
 *   The function checks if DAT_0003c3bd is 0 or 4. If so, it inspects bit 1 of
 *   DAT_0003c4d2. If that bit is clear, it further checks specific combinations of bits in
 *   DAT_0003c4df and the value of DAT_0003c3bd. If the conditions match, it sets
 *   DAT_0003c440 to 5 and calls dispatch_on_flag_zero_000f3f7a with DAT_0003c564 as an
 *   argument. If bit 1 of DAT_0003c4d2 is set, it sets DAT_0003c440 to 0. The role of the
 *   specific data globals is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) update_state_flag_based_on_mode_1(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3bd) == '\0') || (IO8(0x3c3bd) == '\x04')) {
    if ((BITS8(0x3c4d2).b1 == 0)) {
      if ((((BITS8(0x3c4df).b2 != 0)) && (IO8(0x3c3bd) == '\x04')) ||
         (((BITS8(0x3c4df).b1 != 0) && (IO8(0x3c3bd) == '\0')))) {
        IO8(0x3c440) = 5;
        uVar1 = dispatch_on_flag_zero((uint)IO8(0x3c564));
        IO8(0x3c47e) = (undefined1)uVar1;
      }
    }
    else {
      IO8(0x3c440) = 0;
    }
  }
  return;
}

/* @k10d compute_and_apply_state_params @ 0x000f4744
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a state index from flags, looks up two parameter sets, and passes them to an
 *   apply routine.
 * summary:
 *   The function clears bit 2 of DAT_0003c4d0 and sets bit 4 of DAT_0003c4b6. It determines
 *   an index (uVar1) based on the state of DAT_0003c126 and DAT_0003c4d4. It calls either
 *   select_status_code_by_param or dispatch_state_update_by_param to get an offset (iVar2).
 *   Using this offset, it indexes into three different lookup tables to extract two 4-bit
 *   indices (uVar3, uVar4). Finally, it calls or_bytes_into_four_globals twice
 *   with 4-byte ae_values retrieved from arrays at these indices.
 * @end */
void __attribute__((noinline, noipa)) compute_and_apply_state_params(void)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  
  BITS8(0x3c4d0).b2 = 0;
  if (IO16(0x3c126) == 0) {
    iVar1 = 4;
  }
  else if ((BITS8(0x3c4d4).b6 == 0)) {
    if ((IO16(0x3c126) & 1) == 0) {
      if ((BITS8(0x3c4d4).b5 == 0)) {
        if (((IO16(0x3c126) & 8) == 0) && ((IO16(0x3c126) & 4) == 0)) {
          iVar1 = 4;
        }
        else {
          iVar1 = 0;
          if ((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\a')) {
            iVar1 = 1;
          }
          else if ((((IO8(0x3c440) == '\x02') || (IO8(0x3c440) == '\x04')) &&
                   (iVar1 = 1, (BITS8(0x3c580).b7 != 0))) && ((BITS8(0x3c030).b0 == 0))) {
            iVar1 = 0;
          }
        }
      }
      else {
        iVar1 = 3;
      }
    }
    else {
      iVar1 = 4;
    }
  }
  else {
    iVar1 = 2;
  }
  BITS8(0x3c4b6).b4 = 1;
  if ((BITS8(0x3c022).b0 == 0)) {
    IO8(0x3c4d4) = IO8(0x3c4d4) & 0x6f;
    iVar1 = select_status_code_by_param(__frv_reg_unset(4));
  }
  else {
    IO8(0x3c4d4) = IO8(0x3c4d4) & 0x6f;
    iVar1 = dispatch_state_update_by_param(iVar1);
  }
  if ((IO8(0x3c4d4) & 0x10) == 0) {
    if ((IO8(0x3c3ac) == '\0') || ((IO8(0x3c4d0) & 4) != 0)) {
      uVar2 = (byte)((uint8_t *)&DAT_000fa7f4)[iVar1] & 0xf;
      uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa7f4)[iVar1] >> 4);
      if (iVar1 < 0xe) {
        IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
      }
    }
    else {
      uVar2 = (byte)((uint8_t *)&DAT_000fa811)[iVar1] & 0xf;
      uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa811)[iVar1] >> 4);
      if (iVar1 < 0x14) {
        IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
      }
    }
  }
  else {
    uVar2 = (byte)((uint8_t *)&DAT_000fa7c0)[iVar1] & 0xf;
    uVar3 = (uint)((byte)((uint8_t *)&DAT_000fa7c0)[iVar1] >> 4);
    if (iVar1 != 0x33) {
      IO8(0x3c4ba) = IO8(0x3c4ba) | 0x40;
    }
  }
  or_bytes_into_four_globals(((uint8_t *)&DAT_000faa1a)[uVar2],((uint8_t *)&DAT_000faa27)[uVar2],((uint8_t *)&DAT_000faa34)[uVar2],
               ((uint8_t *)&DAT_000faa41)[uVar2]);
  or_bytes_into_four_globals(((uint8_t *)&DAT_000faa4e)[uVar3],((uint8_t *)&DAT_000faa5b)[uVar3],((uint8_t *)&DAT_000faa68)[uVar3],
               ((uint8_t *)&DAT_000faa75)[uVar3]);
  return;
}

/* @k10d dispatch_state_update_by_param @ 0x000f4872
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Branches on param_1 to compute a value and call state-update helpers, then passes the
 *   result to a final handler.
 * summary:
 *   The function selects a code path based on param_1 (0, 1, 2, or other). For param_1 0
 *   and 1, it calls clamp_value_and_set_flag with a global pointer and
 *   clamp_value_with_flags to retrieve a value. For param_1 2 and others, it sets the value
 *   to constants (0x1b, 0x1c, 0x28, 0x29) based on flags in DAT_0003c3ac and DAT_0003c028,
 *   and modifies DAT_0003c4b6. Finally, it calls select_status_code_by_flags with the
 *   computed value. The specific meaning of the ae_values and flags is not determinable from
 *   the pseudocode.
 * @end */
uint32_t __attribute__((noinline, noipa)) dispatch_state_update_by_param(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    clamp_value_and_set_flag(IO8(0x3c565));
    uVar1 = clamp_value_with_flags(__frv_reg_unset(4));
  }
  else if (param_1 == 1) {
    if ((((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\a')) && ((IO8(0x3c4d0) & 0x20) != 0)) && ((IO8(0x3c58b) & 1) == 0)) {
      clamp_value_and_set_flag(IO8(0x3c565));
    }
    else {
      clamp_value_and_set_flag(IO8(0x3c480));
    }
    uVar1 = clamp_value_with_flags(__frv_reg_unset(4));
  }
  else if (param_1 == 2) {
    if (IO8(0x3c3ac) == '\0') {
      uVar1 = 0x1b;
      if ((IO8(0x3c028) & 2) == 0) {
        uVar1 = 0x1c;
        IO8(0x3c4b6) = IO8(0x3c4b6) & 0xef;
      }
    }
    else if ((IO8(0x3c028) & 2) == 0) {
      uVar1 = 0x29;
      IO8(0x3c4b6) = IO8(0x3c4b6) & 0xef;
    }
    else {
      uVar1 = 0x28;
    }
  }
  else if (IO8(0x3c3ac) == '\0') {
    uVar1 = 0x1b;
  }
  else {
    uVar1 = 0x28;
  }
  uVar1 = select_status_code_by_flags(uVar1);
  return uVar1;
}

/* @k10d select_status_code_by_param @ 0x000f4912
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a small integer code (0x1b-0x29) based on param_1 and two global flags.
 * summary:
 *   The function branches on param_1 (0,1,2,4) and the ae_values of DAT_0003c3ac and
 *   DAT_0003c028 to select a return value. For param_1 0 or 4, it clears bit 4 of
 *   DAT_0003c4b6 and returns 0x1c or 0x29. For param_1 1, it calls clamp_value_and_set_flag
 *   and clamp_value_with_flags. For other ae_values, it returns 0x1b or 0x28, with conditional
 *   adjustments if param_1 is 2 and bit 1 of DAT_0003c028 is clear.
 * @end */
uint32_t __attribute__((noinline, noipa)) select_status_code_by_param(int param_1)

{
  undefined4 uVar1;
  
  if ((param_1 == 0) || (param_1 == 4)) {
    BITS8(0x3c4b6).b4 = 0;
    if (IO8(0x3c3ac) == '\0') {
      uVar1 = 0x1c;
    }
    else {
      uVar1 = 0x29;
    }
  }
  else if (param_1 == 1) {
    uVar1 = clamp_value_and_set_flag(IO8(0x3c480));
    uVar1 = clamp_value_with_flags(uVar1);
  }
  else if (IO8(0x3c3ac) == '\0') {
    uVar1 = 0x1b;
    if ((param_1 == 2) && ((IO8(0x3c028) & 2) == 0)) {
      uVar1 = 0x1c;
      BITS8(0x3c4b6).b4 = 0;
    }
  }
  else {
    uVar1 = 0x28;
    if ((param_1 == 2) && ((IO8(0x3c028) & 2) == 0)) {
      uVar1 = 0x29;
      BITS8(0x3c4b6).b4 = 0;
    }
  }
  return uVar1;
}

/* @k10d clamp_value_and_set_flag @ 0x000f497c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clamps an input value against a stored limit and conditionally sets bit 4 of a status
 *   word.
 * summary:
 *   The function compares param_1 against the maximum of two byte globals (DAT_0003c575,
 *   DAT_0003c576). If param_1 is less than or equal to that limit, it checks a combination
 *   of flags in DAT_0003c118, DAT_0003c565, and DAT_0003c582; if the condition is met, it
 *   sets bit 4 (0x10) in DAT_0003c4d4. It then returns the minimum of param_1 and
 *   DAT_0003c575. No callees are invoked.
 * @end */
uint __attribute__((noinline, noipa)) clamp_value_and_set_flag(uint param_1)

{
  byte bVar1;
  
  bVar1 = IO8(0x3c575);
  if (IO8(0x3c575) < IO8(0x3c576)) {
    bVar1 = IO8(0x3c576);
  }
  if ((int)param_1 <= (int)(uint)bVar1) {
    if (((((IO8(0x3c118) & 0x20) == 0x20) && (IO8(0x3c565) < 0x75)) || ((BITS8(0x3c582).b0 != 0))) ||
       ((BITS8(0x3c582).b1 != 0))) {
      BITS8(0x3c4d4).b4 = 1;
    }
    param_1 = (uint)IO8(0x3c575);
  }
  return param_1;
}

/* @k10d clamp_value_with_flags @ 0x000f49ca
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Returns a clamped or adjusted value based on global flag and bound checks.
 * summary:
 *   Checks bit 4 of DAT_0003c4d4. If clear, it branches on DAT_0003c3ac and compares
 *   param_1 against bounds in DAT_0003c575/576, setting bit 2 of DAT_0003c4d0 and calling
 *   clamp_value_to_range_000f4a34 or clamp_index_with_overflow_flag. If bit 4 is set, it
 *   subtracts 0x44 from param_1 and clamps the result to 0.
 * @end */
int __attribute__((noinline, noipa)) clamp_value_with_flags(int param_1)

{
  int iVar1;
  
  if ((BITS8(0x3c4d4).b4 == 0)) {
    if (IO8(0x3c3ac) == '\0') {
      iVar1 = clamp_value_to_range(__frv_reg_unset(4));
    }
    else if (((IO8(0x3c575) < IO8(0x3c576)) && (param_1 <= (int)(uint)IO8(0x3c576))) ||
            ((IO8(0x3c576) <= IO8(0x3c575) && (param_1 <= (int)(uint)IO8(0x3c575))))) {
      BITS8(0x3c4d0).b2 = 1;
      iVar1 = clamp_value_to_range(IO8(0x3c575));
    }
    else {
      iVar1 = clamp_index_with_overflow_flag(__frv_reg_unset(4));
    }
  }
  else {
    iVar1 = param_1 + -0x44;
    if (param_1 < 0x44) {
      iVar1 = 0;
    }
  }
  return iVar1;
}

/* @k10d clamp_value_to_range_000f4a34 @ 0x000f4a34
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clamps a computed value between 0 and 0x1a, setting a flag in DAT_0003c4d4 if the upper
 *   bound is hit.
 * summary:
 *   Calls divide_two_integers with param_1+1 and 4, subtracts 0x11 from the result. If the
 *   result exceeds 0x1a, it is clamped to 0x1a and bit 7 of DAT_0003c4d4 is set. If the
 *   result is negative, it is clamped to 0. Returns the clamped value.
 * @end */
int __attribute__((noinline, noipa)) clamp_value_to_range(int param_1)

{
  int iVar1;
  
  iVar1 = divide_two_integers(param_1 + 1,4);
  iVar1 = iVar1 + -0x11;
  if (0x1a < iVar1) {
    iVar1 = 0x1a;
    BITS8(0x3c4d4).b7 = 1;
  }
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d clamp_index_with_overflow_flag @ 0x000f4a60
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a scaled index from param_1, clamps it to 0x27, and sets a high bit in
 *   DAT_0003c4d4 when clamping occurs.
 * summary:
 *   Calls divide_two_integers(param_1, 8) to get a base value, multiplies by 3, adds a per-
 *   lane offset from DAT_000fc8e8 indexed by param_1 & 7, and subtracts 0x1a. If the result
 *   exceeds 0x27, it is clamped to 0x27 and bit 7 of DAT_0003c4d4 is set. The clamped value
 *   is returned.
 * @end */
int __attribute__((noinline, noipa)) clamp_index_with_overflow_flag(uint param_1)

{
  int iVar1;
  
  iVar1 = divide_two_integers(param_1,8);
  iVar1 = iVar1 * 3 + (uint)(byte)((uint8_t *)&DAT_000fc8e8)[param_1 & 7] + -0x1a;
  if (0x27 < iVar1) {
    iVar1 = 0x27;
    BITS8(0x3c4d4).b7 = 1;
  }
  return iVar1;
}

/* @k10d select_status_code_by_flags @ 0x000f4aa0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Returns a status code (0x1c, 0x29, or 0x33) based on specific bit patterns in global
 *   flag bytes.
 * summary:
 *   The function checks a complex combination of bits in DAT_0003c58b, DAT_0003c580,
 *   DAT_0003c581, and DAT_0003c4d4. If these conditions are met and bit 1 of DAT_0003c028
 *   is clear, it clears bit 4 of DAT_0003c4b6 and returns one of three hardcoded ae_values
 *   depending on bits in DAT_0003c4d4 and DAT_0003c3ac. Otherwise, it returns the input
 *   parameter unchanged.
 * @end */
uint32_t __attribute__((noinline, noipa)) select_status_code_by_flags(uint32_t param_1)

{
  if (((((((BITS8(0x3c58b).b5 != 0)) || ((BITS8(0x3c580).b2 != 0))) || ((BITS8(0x3c581).b2 != 0)))
       || (((BITS8(0x3c581).b3 != 0) || ((BITS8(0x3c581).b1 != 0))))) ||
      (((BITS8(0x3c581).b0 != 0) || ((BITS8(0x3c4d4).b7 != 0))))) && ((BITS8(0x3c028).b1 == 0))) {
    if ((BITS8(0x3c4d4).b4 == 0)) {
      if ((IO8(0x3c3ac) == '\0') || ((BITS8(0x3c4d0).b2 != 0))) {
        param_1 = 0x1c;
        BITS8(0x3c4b6).b4 = 0;
      }
      else {
        param_1 = 0x29;
        BITS8(0x3c4b6).b4 = 0;
      }
    }
    else {
      param_1 = 0x33;
      BITS8(0x3c4b6).b4 = 0;
    }
  }
  return param_1;
}

/* @k10d select_and_apply_nibble_pattern @ 0x000f4b00
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Selects a 16-bit pattern index based on state flags and applies it via three helper
 *   calls.
 * summary:
 *   The function computes an index (iVar3) from several DAT_0003cxxx state variables and a
 *   key-like value (DAT_0003c440). It then reads a 16-bit value from a table at 0xfa85c or
 *   0xfa8a8, decomposes it into four 4-bit nibbles, and passes them to
 *   or_bytes_into_four_globals and set_four_flag_bytes. It also sets bits in
 *   DAT_0003c4b6 and DAT_0003c4b3 based on the selected index.
 * @end */
void __attribute__((noinline, noipa)) select_and_apply_nibble_pattern(void)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  ushort uVar4;
  bool bVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  
  bVar5 = false;
  uVar2 = 0;
  if (IO16(0x3c126) == 0) {
    uVar2 = 2;
  }
  else if ((IO16(0x3c126) & 1) == 0) {
    if ((BITS8(0x3c4d4).b5 == 0)) {
      if ((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\a')) {
        uVar2 = 1;
      }
      else if ((((IO8(0x3c440) == '\x03') || (IO8(0x3c440) == '\x05')) &&
               (uVar2 = 1, (BITS8(0x3c580).b6 != 0))) && ((BITS8(0x3c030).b0 == 0))) {
        uVar2 = 0;
      }
    }
    else if (IO8(0x3c3b5) == '\x01') {
      if (IO8(0x3c440) == '\x11') {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = 2;
      if (IO8(0x3c440) == '\x11') {
        bVar5 = true;
      }
    }
  }
  else if (IO8(0x3c440) == '\x11') {
    uVar2 = 1;
  }
  if (((BITS8(0x3c4de).b0 == 0)) || (bVar5)) {
    if ((BITS8(0x3c4df).b3 == 0)) {
      if ((BITS8(0x3c022).b0 == 0)) {
        iVar3 = select_value_by_param_and_flag(uVar2);
      }
      else {
        iVar3 = compute_clamped_index_b(__frv_reg_unset(4));
      }
    }
    else if (IO8(0x3c3ac) == '\0') {
      iVar3 = 0x25;
    }
    else {
      iVar3 = 0x36;
    }
  }
  else if (IO8(0x3c3ac) == '\0') {
    iVar3 = 0x23;
  }
  else {
    iVar3 = 0x34;
  }
  if (IO8(0x3c3ac) == '\0') {
    uVar1 = *(const ushort *)(0xfa85c + iVar3 * 2);
    uVar4 = uVar1 & 0xf;
    uVar6 = uVar1 >> 4 & 0xf;
    uVar8 = uVar1 >> 8 & 0xf;
    uVar7 = (uint)(uVar1 >> 0xc);
    if (((iVar3 == 9) || (iVar3 == 0xb)) || ((iVar3 == 0xc || (iVar3 == 0xd)))) {
      IO8(0x3c4b6) = IO8(0x3c4b6) | 2;
    }
    if (iVar3 < 0xe) {
      IO8(0x3c4b3) = IO8(0x3c4b3) | 0x10;
    }
  }
  else {
    uVar1 = *(ushort *)(iVar3 * 2 + 0xfa8a8);
    uVar4 = uVar1 & 0xf;
    uVar6 = uVar1 >> 4 & 0xf;
    uVar8 = uVar1 >> 8 & 0xf;
    uVar7 = (uint)(uVar1 >> 0xc);
    if ((((iVar3 == 0xb) || (iVar3 == 0xd)) ||
        ((iVar3 == 0xe || (((iVar3 == 0x10 || (iVar3 == 0x11)) || (iVar3 == 0x12)))))) ||
       ((iVar3 == 0x13 || (iVar3 == 0x14)))) {
      IO8(0x3c4b6) = IO8(0x3c4b6) | 2;
    }
    if (iVar3 < 0x15) {
      IO8(0x3c4b3) = IO8(0x3c4b3) | 0x10;
    }
  }
  if (uVar4 == 0) {
    IO8(0x3c4b6) = IO8(0x3c4b6) | 8;
  }
  or_bytes_into_four_globals(*(undefined1 *)(uVar6 + 0xfa96a),*(undefined1 *)(uVar6 + 0xfa979),
               *(undefined1 *)(uVar6 + 0xfa988),*(undefined1 *)(uVar6 + 0xfa997));
  or_bytes_into_four_globals(*(undefined1 *)(uVar8 + 0xfa9a6),*(undefined1 *)(uVar8 + 0xfa9b5),
               *(undefined1 *)(uVar8 + 0xfa9c4),*(undefined1 *)(uVar8 + 0xfa9d3));
  set_four_flag_bytes((&DAT_000fa9e2)[uVar7],(&DAT_000fa9f0)[uVar7],(&DAT_000fa9fe)[uVar7],
               (&DAT_000faa0c)[uVar7]);
  return;
}

/* @k10d FUN_000f4cd2 @ 0x000f4cd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) compute_clamped_index_b(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 2) {
    if (IO8(0x3c3ac) == '\0') {
      return 0x24;
    }
    return 0x35;
  }
  if (((BITS8(0x3c58b).b0 == 0)) || (IO8(0x3c564) != 0x80)) {
LAB_000f4d28:
    if (param_1 == 1) {
      if ((BITS8(0x3c58b).b0 == 0)) {
        if (((BITS8(0x3c4de).b1 == 0)) || ((BITS8(0x3c4d0).b5 == 0))) {
          uVar1 = compute_clamped_index(IO8(0x3c47d));
        }
        else {
          uVar1 = compute_clamped_index(IO8(0x3c496));
        }
      }
      else {
        uVar1 = compute_clamped_index(IO8(0x3c564));
      }
    }
    else {
LAB_000f4d56:
      uVar1 = compute_clamped_index(IO8(0x3c564));
    }
    if ((((((BITS8(0x3c580).b3 != 0)) || ((IO8(0x3c581) & 4) != 0)) || ((IO8(0x3c581) & 8) != 0)) ||
        (((IO8(0x3c581) & 2) != 0 || ((IO8(0x3c581) & 1) != 0)))) && ((BITS8(0x3c028).b1 == 0))) {
      if (IO8(0x3c3ac) == '\0') {
        uVar1 = 0x24;
      }
      else {
        uVar1 = 0x35;
      }
    }
  }
  else {
    if (param_1 != 0) {
      if (param_1 != 1) goto LAB_000f4d56;
      if (IO8(0x3c47d) < 0x80) goto LAB_000f4d28;
    }
    if (IO8(0x3c3ac) == '\0') {
      uVar1 = 0x25;
    }
    else {
      uVar1 = 0x36;
    }
  }
  return uVar1;
}

/* @k10d select_value_by_param_and_flag @ 0x000f4d8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns a value based on param_1 and the state of DAT_0003c3ac.
 * summary:
 *   If param_1 is 1, it calls compute_clamped_index_000f4db6 with DAT_0003c47d as an
 *   argument and returns the result. Otherwise, it returns 0x24 if DAT_0003c3ac is zero, or
 *   0x35 if it is non-zero. The function acts as a simple selector or getter for a
 *   configuration value or state code.
 * @end */
uint32_t __attribute__((noinline, noipa)) select_value_by_param_and_flag(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 1) {
    uVar1 = compute_clamped_index(IO8(0x3c47d));
  }
  else if (IO8(0x3c3ac) == '\0') {
    uVar1 = 0x24;
  }
  else {
    uVar1 = 0x35;
  }
  return uVar1;
}

/* @k10d compute_clamped_index_000f4db6 @ 0x000f4db6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a clamped integer value based on param_1 and a flag, using divide_two_integers
 *   and a lookup table.
 * summary:
 *   Checks DAT_0003c3ac to select between two calculation paths. In the first path, it
 *   calls divide_two_integers(param_1 + 1, 4), subtracts 7, and clamps the result to a
 *   minimum of 0x22. In the second path, it calls divide_two_integers(param_1, 8),
 *   multiplies by 3, adds a byte from a table at DAT_000fc8e8 indexed by param_1 & 7,
 *   subtracts 0xb, and clamps to a minimum of 0x33. Finally, it clamps the result to be
 *   non-negative and returns it.
 * @end */
int __attribute__((noinline, noipa)) compute_clamped_index(uint param_1)

{
  int iVar1;
  
  if (IO8(0x3c3ac) == '\0') {
    iVar1 = divide_two_integers(param_1 + 1,4);
    iVar1 = iVar1 + -7;
    if (0x22 < iVar1) {
      iVar1 = 0x22;
    }
  }
  else {
    iVar1 = divide_two_integers(param_1,8);
    iVar1 = iVar1 * 3 + (uint)(byte)((uint8_t *)&DAT_000fc8e8)[param_1 & 7] + -0xb;
    if (0x33 < iVar1) {
      iVar1 = 0x33;
    }
  }
  if (iVar1 < 0) {
    iVar1 = 0;
  }
  return iVar1;
}

/* @k10d set_state_flag_0x40 @ 0x000f4e16
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Sets bit 0x40 in two state variables based on multiple conditional checks of other
 *   state variables.
 * summary:
 *   The function reads two ae_values from compute_clamped_value_from_ram and compute_and_dispatch_value. It then
 *   performs a series of checks on various DAT_0003cxxx globals. Depending on the state, it
 *   sets bit 0x40 in DAT_0003c4bd and/or DAT_0003c4b1. It conditionally calls
 *   decode_two_nibble_indices, set_flags_and_call_handler, compute_and_emit_indexed_values,
 *   or compute_indexed_lookup_or with the retrieved ae_values.
 * @end */
void __attribute__((noinline, noipa)) set_state_flag_0x40(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  
  uVar1 = compute_clamped_value_from_ram();
  uVar2 = compute_and_dispatch_value();
  if (((((BITS8(0x3c393).b4 == 0)) && ((BITS8(0x3c1eb).b1 == 0))) && ((BITS8(0x3c4d4).b6 == 0)))
     && (((BITS8(0x3c000).b7 == 0) && ((BITS8(0x3c4de).b5 == 0))))) {
    decode_two_nibble_indices(uVar1);
  }
  if (((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x11')) || ((BITS8(0x3c4d4).b6 != 0))) {
    if ((BITS8(0x3c4d4).b6 == 0)) {
      if ((BITS8(0x3c4de).b5 == 0)) {
        if (IO8(0x3c48a) != '@') {
          IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        }
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
        if (((BITS8(0x3c393).b4 == 0)) && ((BITS8(0x3c000).b7 == 0))) {
          IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
          set_flags_and_call_handler(uVar1,0);
        }
      }
      else if (IO8(0x3c48d) != '\0') {
        IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
      }
    }
  }
  else if ((BITS8(0x3c4d0).b5 == 0)) {
    if ((BITS8(0x3c4de).b5 == 0)) {
      if ((BITS8(0x3c000).b7 == 0)) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
      }
      else if (((IO8(0x3c440) == '\0') && ((IO8(0x3c3bd) == '\x01' || (IO8(0x3c3bd) == '\x02')))) ||
              ((IO8(0x3c440) == '\x03') && ((IO8(0x3c3c0) == '\x01' || (IO8(0x3c3c0) == '\x02')))) ||
              ((IO8(0x3c440) == '\x02') && ((IO8(0x3c3bf) == '\x01' || (IO8(0x3c3bf) == '\x02'))))) {
        IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
        set_flags_and_call_handler(uVar1,0);
        if (IO8(0x3c48d) != '\0') {
          IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
        }
      }
      else if (IO8(0x3c48a) == '@') {
        if ((IO8(0x3c48d) != '\0') &&
           (IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40, (BITS8(0x3f326).b7 != 0))) {
          set_flags_and_call_handler(uVar2,1);
        }
      }
    }
    else if ((((BITS8(0x3c4de).b6 == 0)) && (IO8(0x3c48d) != '\0')) &&
            (IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40, (BITS8(0x3f326).b7 != 0))) {
      set_flags_and_call_handler(uVar2,1);
    }
  }
  else {
    if (IO8(0x3c48a) != '@') {
      IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
    }
    if (IO8(0x3c48d) != '\0') {
      IO8(0x3c4b1) = IO8(0x3c4b1) | 0x40;
    }
    if (IO8(0x3c44a) == '\x01') {
      compute_and_emit_indexed_values(uVar1);
    }
    else if (IO8(0x3c44a) == '\x02') {
      compute_indexed_lookup_or(uVar1);
    }
  }
  return;
}
