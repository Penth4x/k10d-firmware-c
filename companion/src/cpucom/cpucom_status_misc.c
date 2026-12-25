/* cpucom_status_misc.c - Consolidated from 31 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x000f0000..0x000f1fff. Factual/hardware-grounded names only.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S5c1. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000f002a @ 0x000f002a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
bool __attribute__((noinline, noipa)) cc_write_masked_fields_and_check_flags(void)

{
  byte bVar1;
  undefined1 uVar2;
  bool bVar3;
  
  uVar2 = IO8(0x3c007);
  write_masked_field_and_call_two_routines(6,1);
  cc_call_d5678_with_0x14();
  write_nibble_to_ram_region(0);
  write_masked_field_and_call_two_routines(6,uVar2);
  bVar1 = IO8(0x1);
  bVar3 = (bVar1 & 4) != 0;
  if (((BITS8(0x3c391).b2 == 0)) && ((BITS8(0x3c000).b3 == 0))) {
    bVar3 = true;
  }
  if ((BITS8(0x3c32c).b1 != 0)) {
    bVar3 = true;
  }
  return bVar3;
}

/* @k10d FUN_000f0086 @ 0x000f0086
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_conditional_power_read_shifted(uint param_1)

{
  if ((((IO8(0x3c3a9) == '\0') && ((BITS8(0x3c396).b0 == 0))) && (IO8(0x3c447) != '\x05')) ||
     (((IO8(0x3c3aa) == '\0' && ((BITS8(0x3c396).b0 == 0))) &&
      ((IO8(0x3c447) == '\x05' && ((BITS8(0x3c022).b6 != 0))))))) {
    if ((IO8(0x3c447) != '\x02') || (param_1 < 0x10)) {
      param_1 = param_1 << 1;
    }
    pa_read_3c008(param_1 & 2);
  }
  return;
}

/* @k10d dispatch_on_flag_bits_000f00ec @ 0x000f00ec
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Normalizes a flag word and branches to one of two handlers based on its low two bits.
 * summary:
 *   Reads global DAT_0003c447 and the input flag; if the global is not 2 or the input is
 *   below 0x10, it ORs bit 1 into the flag. It then calls pa_write_6_2 when
 *   the low two bits equal 3, otherwise calls pa_write_6_3. No other side
 *   effects are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_on_flag_bits(uint param_1)

{
  if ((IO8(0x3c447) != '\x02') || (param_1 < 0x10)) {
    param_1 = param_1 | 2;
  }
  if ((param_1 & 3) == 3) {
    pa_write_6_2();
  }
  else {
    pa_write_6_3();
  }
  return;
}

/* @k10d conditional_call_sequence @ 0x000f0124
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes a fixed sequence of nine functions if specific bits in two global variables
 *   match a pattern.
 * summary:
 *   Checks if bit 0 of DAT_0003c066 is set, bit 1 is clear, and bit 5 of DAT_0003c395 is
 *   clear. If true, calls call_subroutine_with_0x58 through call_d5afc_with_0x57 in a
 *   specific order. The callees are unnamed, so the specific side effects are unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_conditional_call_sequence(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x58();
    cc_call_subroutine_with_arg_0x4e();
    cc_call_d5afc_with_0x52();
    cc_call_d5afc_with_0x55();
    cc_toggle_bit_and_dispatch_c();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    cc_call_subroutine_with_arg_0x56();
    cc_call_d5afc_with_0x57();
  }
  return;
}

/* @k10d check_and_run_state_transitions_000f0174 @ 0x000f0174
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates specific bit flags in global state variables and conditionally invokes a
 *   series of transition handler functions.
 * summary:
 *   The function checks if bit 0 is set and bit 1 is clear in DAT_0003c066, and if bit 5 is
 *   clear in DAT_0003c395. If these conditions are met, it calls three base functions
 *   (call_subroutine_with_0x40, FUN_000d5fbe, call_subroutine_with_arg_0x42) and then
 *   performs additional conditional actions based on bits in DAT_0003c038, DAT_0003c02f,
 *   and DAT_0003c391. It clears bit 6 of DAT_0003c038 before calling FUN_000d60e0 if that
 *   bit was set.
 * @end */
void __attribute__((noinline, noipa)) cc_check_and_run_state_transitions(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    if ((IO8(0x3c038) & 0x40) != 0) {
      IO8(0x3c038) = IO8(0x3c038) & 0xbf;
      cc_toggle_bit_and_dispatch_i();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      cc_toggle_bit_and_dispatch_c();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_subroutine_with_arg_0x56();
      cc_call_d5afc_with_0x57();
      cc_call_d5afc_with_0x51();
    }
  }
  return;
}

/* @k10d dispatch_state_transition_000f01dc @ 0x000f01dc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Stores a parameter in a global and conditionally invokes a sequence of handler
 *   functions based on flag bits in control words.
 * summary:
 *   The function checks specific bit patterns in DAT_0003c066 and DAT_0003c395. If the
 *   conditions are met, it stores param_1 into DAT_0003c085 and calls a series of functions
 *   (call_subroutine_with_0x40 through call_d5afc_with_0x53). It then conditionally clears
 *   bit 6 of DAT_0003c038 and calls FUN_000d60e0, or calls FUN_000d5ff0 if bit 0 of
 *   DAT_0003c02f is set. Finally, it clears DAT_0003c085 to 0.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_state_transition(uint8_t param_1)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c085) = param_1;
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    cc_call_d5afc_with_0x43();
    cc_call_subroutine_with_0x46();
    cc_call_d5afc_with_0x47();
    cc_call_d5afc_with_0x53();
    if ((BITS8(0x3c038).b6 != 0)) {
      BITS8(0x3c038).b6 = 0;
      cc_toggle_bit_and_dispatch_i();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      cc_toggle_bit_and_dispatch_c();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_d5afc_with_0x4d();
      cc_call_d5afc_with_0x4f();
      cc_call_d5afc_with_0x54();
      cc_call_subroutine_with_arg_0x56();
      cc_call_d5afc_with_0x57();
      cc_call_d5afc_with_0x51();
    }
  }
  IO8(0x3c085) = 0;
  return;
}

/* @k10d store_param_and_call_sequence @ 0x000f0284
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Stores param_1 into DAT_0003c085 and calls five functions if specific bits in
 *   DAT_0003c066 and DAT_0003c395 match.
 * summary:
 *   Checks that bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of DAT_0003c395 is
 *   clear. If true, writes param_1 to DAT_0003c085 and invokes call_subroutine_with_0x40,
 *   FUN_000d5fbe, call_subroutine_with_arg_0x42, call_d5afc_with_0x4a, and
 *   call_d5afc_with_0x43. Finally clears DAT_0003c085 to 0.
 * @end */
void __attribute__((noinline, noipa)) cc_store_param_and_call_sequence(uint8_t param_1)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c085) = param_1;
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
    cc_call_subroutine_with_arg_0x42();
    cc_call_d5afc_with_0x4a();
    cc_call_d5afc_with_0x43();
  }
  IO8(0x3c085) = 0;
  return;
}

/* @k10d FUN_000f02d2 @ 0x000f02d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_conditional_af_init(void)

{
  ushort uVar1;
  
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
     (uVar1 = IO16(0xd4), IO32(0x3c268) = (uint)uVar1 << 2, 999 < IO32(0x3c268))) {
    me_write_d7();
    afs_initialize_state_block(IO32(0x3c268));
  }
  return;
}

/* @k10d execute_conditional_init_sequence @ 0x000f030e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Runs a sequence of initialization calls if specific bits in DAT_0003c066 and
 *   DAT_0003c395 are set.
 * summary:
 *   Checks bit 0 of DAT_0003c066, ensures bit 1 is clear, and verifies bit 5 of
 *   DAT_0003c395 is clear. If conditions are met, sets DAT_0003c085 to 3 and calls a series
 *   of functions (FUN_000d602c through call_d5afc_with_0x59) with conditional branches
 *   based on DAT_0003c1ed and DAT_0003c391. Finally calls me_write_db
 *   and cc_busy_wait_on_mode_flag(200), then resets DAT_0003c085 to 0.
 * @end */
void __attribute__((noinline, noipa)) cc_execute_conditional_init_sequence(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c085) = 3;
    cc_toggle_bit_and_dispatch_e();
    cc_toggle_bit_and_dispatch_f();
    cc_call_d5afc_with_0x52();
    cc_toggle_bit_and_dispatch_b();
    cc_call_d5afc_with_0x48();
    cc_call_d5afc_with_0x53();
    cc_call_d5afc_with_0x59();
    if ((IO8(0x3c1ed) & 1) != 0) {
      IO8(0x3c1ed) = IO8(0x3c1ed) & 0xfe;
      cc_toggle_bit_and_dispatch_a();
    }
    if ((BITS8(0x3c391).b1 != 0)) {
      cc_call_d5afc_with_0x4d();
      cc_call_d5afc_with_0x4f();
      cc_call_d5afc_with_0x54();
      cc_call_d5afc_with_0x51();
    }
    cc_toggle_bit_and_dispatch_d();
    me_write_db();
    cc_busy_wait_on_mode_flag(200);
  }
  IO8(0x3c085) = 0;
  return;
}

/* @k10d dispatch_delayed_action @ 0x000f03ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally invokes a no-arg routine or a timed routine based on param_1 after
 *   clearing a flag bit.
 * summary:
 *   Checks three global flag bits (DAT_0003c396 bit 4, DAT_0003f3e1 bit 6, DAT_0000004f bit
 *   2). If the first two are clear and the third is set, it clears bit 2 of DAT_0000004f.
 *   Then it branches on param_1: 1 calls me_write_db, 2 calls
 *   afs_update_global_state_flags(2000), 3 calls afs_update_global_state_flags(3000), otherwise
 *   calls afs_update_global_state_flags(1000). The callees are unnamed, so the specific action
 *   (likely a delay or timer) is inferred from the integer arguments but not confirmed.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_delayed_action(int param_1)

{
  byte bVar1;
  
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
     (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    if (param_1 == 1) {
      me_write_db();
    }
    if (param_1 == 2) {
      afs_update_global_state_flags(2000);
    }
    else if (param_1 == 3) {
      afs_update_global_state_flags(3000);
    }
    else {
      afs_update_global_state_flags(1000);
    }
  }
  return;
}

/* @k10d FUN_000f040e @ 0x000f040e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_camera_state_machine(void)

{
  bool bVar1;
  
  bVar1 = false;
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    if (((BITS8(0x3c330).b1 != 0)) || ((BITS8(0x3c330).b2 != 0))) {
      if ((BITS8(0x3c330).b4 == 0)) {
        IO8(0x3c330) = IO8(0x3c330) & 0xf9;
      }
      bVar1 = true;
    }
    cc_call_subroutine_with_0x40();
    if (bVar1) {
      cc_call_d5afc_with_0x79();
    }
    if ((BITS8(0x3c02f).b0 != 0)) {
      if (IO8(0x3c060) == '\x02') {
        IO8(0x3c064) = 1;
      }
      else {
        IO8(0x3c065) = 1;
      }
      BITS8(0x3c067).b1 = 1;
      IO8(0x3c072) = 0;
      IO8(0x3c073) = 0;
      IO8(0x3c074) = 0;
      cc_toggle_bit_and_dispatch_c();
    }
  }
  else {
    IO8(0x3c330) = IO8(0x3c330) & 200;
    BITS8(0x3c038).b2 = 0;
  }
  return;
}

/* @k10d check_two_flag_conditions_000f04b2 @ 0x000f04b2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Tests two bit flags in DAT_0003c066 and one in DAT_0003c395, calling
 *   call_d5afc_with_0x7a if all match.
 * summary:
 *   The function checks that bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of
 *   DAT_0003c395 is clear. If all three conditions hold, it invokes call_d5afc_with_0x7a.
 *   No other side effects or state modifications are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_check_two_flag_conditions_low(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_d5afc_with_0x7a();
  }
  return;
}

/* @k10d check_two_flag_conditions_000f04d2 @ 0x000f04d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Tests two bit flags in DAT_0003c066 and one in DAT_0003c395, calling
 *   call_subroutine_with_0x40 if all match.
 * summary:
 *   The function checks that bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of
 *   DAT_0003c395 is clear. If all three conditions hold, it invokes
 *   call_subroutine_with_0x40. No other side effects or state changes are visible in the
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_check_two_flag_conditions_high(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
  }
  return;
}

/* @k10d FUN_000f04f2 @ 0x000f04f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_conditional_dispatch_subroutine(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
    cc_toggle_bit_and_dispatch_a();
  }
  return;
}

/* @k10d clear_flags_when_condition_met @ 0x000f0518
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears three adjacent byte flags if a specific bit pattern is present in two control
 *   words.
 * summary:
 *   Checks if bit 0 is set and bit 1 is clear in DAT_0003c066, and bit 5 is clear in
 *   DAT_0003c395. If true, it zeroes DAT_0003c388, DAT_0003c389, and _DAT_0003c38a, then
 *   calls cc_build_status_byte_from_flags and call_d5afc_with_0x48. The role of the flags and
 *   callees is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_flags_when_condition_met(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    IO8(0x3c388) = 0;
    IO16(0x3c38a) = 0;
    IO8(0x3c389) = 0;
    cc_build_status_byte_from_flags();
    cc_call_d5afc_with_0x48();
  }
  return;
}

/* @k10d check_flag_and_call_subroutine_000f0594 @ 0x000f0594
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks specific bit patterns in two global variables and calls a subroutine if
 *   conditions are met.
 * summary:
 *   The function reads two global variables, DAT_0003c066 and DAT_0003c395. It verifies
 *   that bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of DAT_0003c395 is clear.
 *   If all conditions are true, it calls FUN_000d5ff0. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) cc_check_flag_and_call_subroutine_a(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_toggle_bit_and_dispatch_c();
  }
  return;
}

/* @k10d check_two_bit_condition @ 0x000f05b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests two bits in DAT_0003c066 and one bit in DAT_0003c395, calling
 *   call_subroutine_with_0x40 if the pattern matches.
 * summary:
 *   The function checks that bit 1 of DAT_0003c066 is clear, bit 0 is set, and bit 5 of
 *   DAT_0003c395 is clear. If all three conditions hold, it invokes
 *   call_subroutine_with_0x40. No other side effects or state modifications are visible in
 *   the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_check_two_bit_condition(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
  }
  return;
}

/* @k10d check_flag_and_call_subroutine_000f05d4 @ 0x000f05d4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks specific bits in two global variables and calls call_subroutine_with_0x40 if the
 *   conditions are met.
 * summary:
 *   The function reads global variables DAT_0003c066 and DAT_0003c395. It tests if bit 1 of
 *   DAT_0003c066 is clear, bit 0 is set, and bit 5 of DAT_0003c395 is clear. If all
 *   conditions are true, it invokes call_subroutine_with_0x40. The roles of the global
 *   variables and the callee are unknown.
 * @end */
void __attribute__((noinline, noipa)) cc_check_flag_and_call_subroutine_b(void)

{
  if ((((BITS8(0x3c066).b1 == 0)) && ((BITS8(0x3c066).b0 != 0))) && ((BITS8(0x3c395).b5 == 0))) {
    cc_call_subroutine_with_0x40();
  }
  return;
}

/* @k10d set_bit_six_in_dat_0003c038 @ 0x000f061e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets bit 6 (0x40) of the global variable DAT_0003c038.
 * summary:
 *   The function performs a single read-modify-write operation on the global variable
 *   DAT_0003c038, ORing it with the constant 0x40. This effectively sets bit 6 of the
 *   variable while leaving all other bits unchanged. No other side effects or function
 *   calls are present.
 * @end */
void __attribute__((noinline, noipa)) cc_set_bit_six_in_dat(void)

{
  BITS8(0x3c038).b6 = 1;
  return;
}

/* @k10d copy_16_halfwords_from_0x3c500 @ 0x000f0dcc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies 16 consecutive 16-bit words from 0x3c500 to 0x3c2ca in reverse order.
 * summary:
 *   The function performs a 16-iteration loop that reads a 16-bit value from the source
 *   region starting at 0x3c500 and writes it to the destination region starting at 0x3c2ca.
 *   The loop counter is decremented from 0x10 to 0, and the memory offsets are calculated
 *   using the current counter value, resulting in a reverse-order copy of the 16 halfwords.
 *   No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) cc_copy_16_halfwords_from_0x3c500(void)

{
  uint uVar1;
  
  uVar1 = 0x10;
  do {
    uVar1 = uVar1 - 1 & 0xffff;
    IO16(0x3c2ca + uVar1 * 2) = *(undefined2 *)(uVar1 * 2 + 0x3c500);
  } while (uVar1 != 0);
  return;
}

/* @k10d dispatch_two_bitmask_handler_arrays @ 0x000f0fa4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects and invokes one function from each of two 16-entry and 8-entry pointer arrays
 *   based on the lowest set bit of two global counters.
 * summary:
 *   The function copies two arrays of function pointers (16 and 8 entries) onto the stack.
 *   It then computes the index of the lowest set bit for _DAT_0003c338 and _DAT_0003c33c
 *   using a right-shift loop. If the resulting index is within the array bounds, it calls
 *   the corresponding function pointer. No other side effects or MMIO operations are
 *   visible.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_two_bitmask_handler_arrays(void)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  undefined4 auStack_70 [25];
  
  iVar5 = 0x40;
  do {
    iVar4 = iVar5 + -4;
    bVar1 = 3 < iVar5;
    *(undefined4 *)((int)auStack_70 + iVar5) = *(undefined4 *)((int)TBL_000fc7b8 + iVar5);
    iVar5 = iVar4;
  } while (bVar1 && iVar4 != 0);
  iVar5 = 0x20;
  do {
    iVar4 = iVar5 + -4;
    bVar1 = 3 < iVar5;
    *(undefined4 *)((int)auStack_70 + iVar5 + 0x40) =
         *(undefined4 *)((int)TBL_000fc7f8 + iVar5);
    iVar5 = iVar4;
  } while (bVar1 && iVar4 != 0);
  uVar3 = 0xffffffff;
  uVar2 = (uint)IO16(0x3c338);
  if (IO16(0x3c338) != 0) {
    do {
      uVar3 = uVar3 + 1;
      uVar2 = uVar2 >> 1;
    } while (uVar2 != 0);
  }
  if (uVar3 < 0x10) {
    (*(code *)auStack_70[uVar3 + 1])();
  }
  uVar3 = 0xffffffff;
  uVar2 = (uint)IO16(0x3c33c);
  if (IO16(0x3c33c) != 0) {
    do {
      uVar3 = uVar3 + 1;
      uVar2 = uVar2 >> 1;
    } while (uVar2 != 0);
  }
  if (uVar3 < 8) {
    (*(code *)auStack_70[uVar3 + 0x11])();
  }
  return;
}

/* @k10d read_32bit_from_16bit_array @ 0x000f18a4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads a 32-bit value from a 16-bit array using big-endian byte order.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). It calculates the
 *   address of the lower 16-bit word at `param_1 + param_2 * 2` and the upper 16-bit word
 *   at `param_1 + (param_2 + 1) * 2`. It reads both as unsigned shorts, shifts the upper
 *   word left by 16 bits, and adds the lower word to form a 32-bit integer. This is a
 *   standard big-endian 32-bit read from a 16-bit aligned memory region.
 * @end */
int __attribute__((noinline, noipa)) cc_read_32bit_from_16bit_array(int param_1,int param_2)

{
  return (uint)*(ushort *)((param_2 + 1) * 2 + param_1) +
         (uint)*(ushort *)(param_2 * 2 + param_1) * 0x10000;
}

/* @k10d write_big_endian_short_pair @ 0x000f18e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes a 32-bit value as two big-endian 16-bit halves into a memory buffer at a
 *   computed offset.
 * summary:
 *   The function takes a 32-bit value in param_1 and writes its upper 16 bits to the
 *   address (param_3 * 2 + param_2) and its lower 16 bits to the address ((param_3 + 1) * 2
 *   + param_2). This effectively stores the 32-bit value in big-endian byte order into a
 *   4-byte region starting at offset param_2, where param_3 appears to be an index or
 *   stride multiplier. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_write_big_endian_short_pair(uint32_t param_1,int param_2,int param_3)

{
  *(short *)(param_3 * 2 + param_2) = (short)((uint)param_1 >> 0x10);
  *(short *)((param_3 + 1) * 2 + param_2) = (short)param_1;
  return;
}

/* @k10d run_two_phase_loop @ 0x000f190a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a 1000-iteration loop followed by a 512-iteration loop, calling a fixed
 *   sequence of helper functions in each pass.
 * summary:
 *   The function first calls set_bit_1_and_5_in_three_flags and captures three ae_values from
 *   read_short_from_table_000f2178, read_short_from_table_000f2186, and
 *   read_short_from_table_000f2194. It then runs a loop 1000 times, calling FUN_000d5642,
 *   compute_position_deltas, afs_step_toward_target_values(with different arguments on the
 *   first iteration), clamp_and_flag_range_limits, and call_two_unnamed_helpers. A second
 *   loop runs 512 times, calling FUN_000d5642, compute_position_deltas,
 *   swap_three_short_values, clamp_and_flag_range_limits, call_two_unnamed_helpers, and
 *   write_three_words_to_struct. The function concludes by calling dispatch_three_subcalls.
 *   The specific roles of the callees are unknown, so the overall purpose is limited to
 *   describing the mechanical loop structure.
 * @end */
void __attribute__((noinline, noipa)) cc_run_two_phase_loop(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  short sVar5;
  int iVar4;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar1 = read_short_from_table(0);
  uVar2 = read_short_from_table_1(0);
  uVar3 = read_short_from_table_2(0);
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (sVar5 == 0) {
      afs_step_toward_target_values(0,0,0,0);
    }
    else {
      afs_step_toward_target_values(1,uVar1,uVar2,uVar3);
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    sVar5 = sVar5 + 1;
  } while (sVar5 < 1000);
  iVar4 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    swap_three_short_values(iVar4);
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    write_three_words_to_struct(iVar4);
    iVar4 = (int)(short)((short)iVar4 + 1);
  } while (iVar4 < 0x200);
  afs_dispatch_three_subcalls(0,0,0);
  return;
}

/* @k10d FUN_000f19be @ 0x000f19be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_afs_step_position_with_table(void)

{
  short sVar3;
  undefined4 uVar1;
  undefined4 uVar2;
  short sVar5;
  int iVar4;
  ushort uVar6;
  
  afs_set_bit_1_and_5_in_three_flags();
  sVar3 = read_short_from_table_3(0);
  uVar1 = read_short_from_table_4(0);
  uVar2 = read_short_from_table_4(0);
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (sVar5 == 0) {
      afs_step_toward_target_values(0,0,0,0);
    }
    else {
      afs_step_toward_target_values(1,(int)sVar3,uVar1,uVar2);
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    sVar5 = sVar5 + 1;
  } while (sVar5 < 1000);
  uVar6 = 0;
  if (IO16(0x3c8c4) != 0) {
    do {
      iVar4 = 0;
      if (IO16(0x3c8c2) != 0) {
        do {
          cc_wait_for_mode_flag_and_toggle(1);
          afs_compute_position_deltas();
          copy_two_shorts_to_globals(iVar4);
          afs_clamp_and_flag_range_limits();
          afs_call_two_unnamed_helpers();
          iVar4 = (int)(short)((short)iVar4 + 1);
        } while (iVar4 < (int)(uint)IO16(0x3c8c2));
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < IO16(0x3c8c4));
  }
  afs_dispatch_three_subcalls(0,0,0);
  return;
}

/* @k10d FUN_000f1a96 @ 0x000f1a96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_afs_step_position_clear_state(void)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar2 = set_read_halfword_from_table(0);
  uVar4 = 0;
  if (IO16(0x3c8c4) != 0) {
    do {
      afs_clear_state_block();
      afs_clear_six_word_globals();
      afs_clear_tenth_global_words();
      bVar1 = false;
      uVar3 = 0;
      if (IO16(0x3c8c0) != 0) {
        do {
          cc_wait_for_mode_flag_and_toggle(1);
          afs_compute_position_deltas();
          if (bVar1) {
            afs_step_3d_offset_by_table(1,0,0,0);
          }
          else {
            afs_step_3d_offset_by_table(0,0,0,0);
            bVar1 = true;
          }
          afs_clamp_and_flag_range_limits();
          afs_call_two_unnamed_helpers();
          uVar3 = uVar3 + 1;
        } while (uVar3 < IO16(0x3c8c0));
      }
      uVar3 = 0;
      if (IO16(0x3c8c2) != 0) {
        do {
          cc_wait_for_mode_flag_and_toggle(1);
          afs_compute_position_deltas();
          set_three_word_pattern((int)(short)uVar3,uVar2);
          afs_clamp_and_flag_range_limits();
          afs_call_two_unnamed_helpers();
          uVar3 = uVar3 + 1;
        } while (uVar3 < IO16(0x3c8c2));
      }
      afs_dispatch_three_subcalls(0,0,0);
      cc_wait_for_mode_flag_and_toggle(IO16(0x3c8c6));
      if (uVar2 == 7) {
        uVar2 = 0;
      }
      else {
        uVar2 = uVar2 + 1 & 0xffff;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < IO16(0x3c8c4));
  }
  write_halfword_to_array(0,uVar2);
  afs_dispatch_three_subcalls(0,0,0);
  return;
}

/* @k10d execute_sequential_delay_loops @ 0x000f1ba4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Runs five sequential loops, each calling a distinct delay routine and a status update
 *   function a configurable number of times.
 * summary:
 *   The function reads five 16-bit counters from DAT_0003c8a0 through DAT_0003c8a8. For
 *   each non-zero counter, it executes a loop that calls a specific delay function
 *   (FUN_000ddf3a, update_state_flags_and_status_byte, initialize_state_block,
 *   update_status_flags_and_counters_000de274, or update_global_state_flags) with a fixed
 *   timeout argument, followed by FUN_000d5642 with a corresponding small integer. The
 *   loops execute in a fixed order, and the function returns after all configured loops
 *   have completed.
 * @end */
void __attribute__((noinline, noipa)) cc_execute_sequential_delay_loops(void)

{
  uint uVar1;
  
  IO8(0x3c108) = IO8(0x3c8aa);
  uVar1 = 0;
  if (0 < IO16(0x3c8a0)) {
    do {
      afs_dispatch_mode_machine_and_toggle(30000);
      cc_wait_for_mode_flag_and_toggle(0x1e);
      uVar1 = uVar1 + 1 & 0xffff;
    } while ((int)uVar1 < (int)IO16(0x3c8a0));
  }
  uVar1 = 0;
  if (0 < IO16(0x3c8a2)) {
    do {
      afs_update_state_flags_and_status_byte(30000);
      cc_wait_for_mode_flag_and_toggle(0x1e);
      uVar1 = uVar1 + 1 & 0xffff;
    } while ((int)uVar1 < (int)IO16(0x3c8a2));
  }
  uVar1 = 0;
  if (0 < IO16(0x3c8a4)) {
    do {
      afs_initialize_state_block(10000);
      cc_wait_for_mode_flag_and_toggle(10);
      uVar1 = uVar1 + 1 & 0xffff;
    } while ((int)uVar1 < (int)IO16(0x3c8a4));
  }
  uVar1 = 0;
  if (0 < IO16(0x3c8a6)) {
    do {
      afs_update_status_flags_and_counters(1000);
      cc_wait_for_mode_flag_and_toggle(1);
      uVar1 = uVar1 + 1 & 0xffff;
    } while ((int)uVar1 < (int)IO16(0x3c8a6));
  }
  uVar1 = 0;
  if (0 < IO16(0x3c8a8)) {
    do {
      afs_update_global_state_flags(1000);
      cc_wait_for_mode_flag_and_toggle(1);
      uVar1 = uVar1 + 1 & 0xffff;
    } while ((int)uVar1 < (int)IO16(0x3c8a8));
  }
  return;
}

/* @k10d iterate_over_counted_items @ 0x000f1c9e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Loops a counter from 0 to _DAT_0003c8c0-1, calling a fixed sequence of helper functions
 *   each iteration.
 * summary:
 *   Calls set_bit_1_and_5_in_three_flags once, then if _DAT_0003c8c0 is non-zero, iterates
 *   that many times. Each iteration calls cc_wait_for_mode_flag_and_toggle(1), compute_position_deltas,
 *   afs_step_toward_target_values(with first arg 0 on first iteration, 1 otherwise),
 *   clamp_and_flag_range_limits, and call_two_unnamed_helpers. Finally calls
 *   afs_dispatch_three_subcalls(0,0,0). No MMIO or known subsystem registers are touched
 *   directly.
 * @end */
void __attribute__((noinline, noipa)) cc_iterate_over_counted_items(void)

{
  ushort uVar1;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar1 = 0;
  if (IO16(0x3c8c0) != 0) {
    do {
      cc_wait_for_mode_flag_and_toggle(1);
      afs_compute_position_deltas();
      if (uVar1 == 0) {
        afs_step_toward_target_values(0,0,0,0);
      }
      else {
        afs_step_toward_target_values(1,0,0,0);
      }
      afs_clamp_and_flag_range_limits();
      afs_call_two_unnamed_helpers();
      uVar1 = uVar1 + 1;
    } while (uVar1 < IO16(0x3c8c0));
  }
  afs_dispatch_three_subcalls(0,0,0);
  return;
}

/* @k10d FUN_000f1d0c @ 0x000f1d0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_afs_run_pid_loop(void)

{
  ushort uVar1;
  
  afs_set_bit7_and_notify();
  afs_clear_state_block();
  afs_clear_six_word_globals();
  IO32(0x3c828) = 0;
  IO32(0x3c82c) = 0;
  IO16(0x3c884) = 1;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xfc | 1;
  afs_compute_scaled_values();
  uVar1 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    uVar1 = uVar1 + 1;
  } while (uVar1 < 1000);
  afs_clear_bit7_and_notify();
  afs_clear_state_block();
  afs_clear_six_word_globals();
  IO32(0x3c828) = 0;
  IO32(0x3c82c) = 0;
  uVar1 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    uVar1 = uVar1 + 1;
  } while (uVar1 < 5000);
  uVar1 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    clamp_and_store_two_values((int)(short)uVar1);
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x400);
  return;
}

/* @k10d FUN_000f1dfc @ 0x000f1dfc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_afs_step_position_io_read(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar3 = IO8(0x401);
  uVar5 = IO8(0x501);
  uVar4 = IO8(0x421);
  bVar2 = IO8(0x421);
  IO8(0x421) = bVar2 & 0xfe;
  bVar2 = IO8(0x401);
  IO8(0x401) = bVar2 & 0xfe;
  bVar2 = IO8(0x501);
  IO8(0x501) = bVar2 | 1;
  cc_wait_for_mode_flag_and_toggle(10);
  bVar1 = false;
  while (bVar2 = IO8(0x1), (bVar2 & 1) != 0) {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
  }
  afs_dispatch_three_subcalls(0,0,0);
  IO8(0x421) = uVar4;
  IO8(0x501) = uVar5;
  IO8(0x401) = uVar3;
  return;
}

/* @k10d run_timed_flag_toggle_sequence @ 0x000f1eac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Saves and modifies global flags, runs a 60-iteration loop toggling a local flag, then
 *   waits on a global bit before restoring state.
 * summary:
 *   The function saves and modifies several global flags (clearing bit 0 of
 *   DAT_00000421/0401, setting bit 0 of DAT_00000501) and sets _DAT_0003f370/72 to 0x200.
 *   It runs a do-while loop 60 times (0x3c), calling cc_wait_for_mode_flag_and_toggle(1),
 *   compute_position_deltas, and alternating step_3d_offset_by_table calls based on a local
 *   flag. It then waits in a while loop on DAT_00000001 bit 0, calling a sequence of
 *   functions including store_shifted_params_to_globals with parameters from
 *   _DAT_0003c810/12. Finally, it restores the saved global ae_values and calls
 *   dispatch_three_subcalls.
 * @end */
void __attribute__((noinline, noipa)) cc_run_timed_flag_toggle_sequence(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  bVar1 = false;
  afs_set_bit_1_and_5_in_three_flags();
  uVar7 = IO16(0x3f372);
  uVar6 = IO16(0x3f370);
  uVar3 = IO8(0x401);
  uVar5 = IO8(0x501);
  uVar4 = IO8(0x421);
  bVar2 = IO8(0x421);
  IO8(0x421) = bVar2 & 0xfe;
  bVar2 = IO8(0x401);
  IO8(0x401) = bVar2 & 0xfe;
  bVar2 = IO8(0x501);
  IO8(0x501) = bVar2 | 1;
  IO16(0x3f370) = 0x200;
  IO16(0x3f372) = 0x200;
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  cc_wait_for_mode_flag_and_toggle(10);
  uVar8 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    uVar8 = uVar8 + 1;
  } while (uVar8 < 0x3c);
  while (bVar2 = IO8(0x1), (bVar2 & 1) != 0) {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    afs_store_shifted_params_to_globals((int)IO16(0x3c810),(int)IO16(0x3c812),(int)IO16(0x3c812));
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
  }
  afs_dispatch_three_subcalls(0,0,0);
  IO16(0x3f370) = uVar6;
  IO16(0x3f372) = uVar7;
  IO8(0x421) = uVar4;
  IO8(0x501) = uVar5;
  IO8(0x401) = uVar3;
  return;
}
