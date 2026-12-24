/* lens_ops_1.c - Companion Lens Operations Part 1 (0xe00cc..0xe074e)
 * Consolidated from 21 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d lens_clear_set_flag_403_b4 @ 0x000e00cc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears specific bits in two memory locations and sets bits in a third.
 * summary:
 *   The function performs bitwise operations on three global variables. It clears bits 0x90
 *   from DAT_00000003 and DAT_00000503, and sets bits 0x90 in DAT_00000403. No other side
 *   effects or callees are present.
 * @end */
void lens_clear_set_flag_403_b4(void)

{
  byte bVar1;
  
  BITS8(0x3).b4 = 0;
  BITS8(0x3).b7 = 0;
  BITS8(0x403).b4 = 1;
  BITS8(0x403).b7 = 1;
  BITS8(0x503).b4 = 0;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 & 0x7f;
  return;
}

/* @k10d lens_dispatch_status_branch @ 0x000e00e6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Routes execution to one of several handler functions based on bit flags in DAT_0003c126
 *   and DAT_0003c127.
 * summary:
 *   The function checks specific bits in two global byte variables (DAT_0003c126 and
 *   DAT_0003c127) to determine which of four code paths to execute. It calls different
 *   combinations of subroutines (lens_update_state_machine_flags, check_flag_and_dispatch,
 *   check_and_run_gated_sequence, lens_read_bytes_if_enabled, check_and_update_status_flags,
 *   check_bit_and_set_flag) depending on the flag states. The specific meaning of the flags
 *   and the roles of the callees are not determinable from the provided context.
 * @end */
void lens_dispatch_status_branch(void)

{
  if ((BITS8(0x3c127).b7 == 0)) {
    if (((BITS8(0x3c126).b5 == 0)) || ((BITS8(0x3c143).b6 == 0))) {
      if ((IO8(0x3c127) & 0x20) == 0) {
        lens_update_state_machine_flags();
      }
      else {
        check_flag_and_dispatch();
        check_and_run_gated_sequence();
        lens_read_bytes_if_enabled(100,(volatile void *)&DAT_0003c119,2);
        lens_read_bytes_if_enabled(0x39,(volatile void *)&DAT_0003c115,4);
        check_and_run_gated_sequence();
        lens_read_bytes_if_enabled((uint)(0x3a),(uint8_t *)(0x3c11b),(short)(4));
        lens_read_bytes_if_enabled(0x3b,(volatile void *)&DAT_0003c11f,1);
      }
    }
    else {
      check_and_update_status_flags();
    }
  }
  else {
    check_bit_and_set_flag();
  }
  return;
}

/* @k10d lens_handler_0e016a @ 0x000e016a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_handler_0e016a(int param_1)

{
  if (param_1 != 0) {
    if ((param_1 == 2) || ((BITS8(0x3c127).b5 == 0))) {
      lens_dispatch_status_branch();
    }
    else {
      lens_read_bytes_if_enabled(0x31,(volatile void *)&DAT_0003c100,8);
      lens_read_bytes_if_enabled(0x3b,(volatile void *)&DAT_0003c11f,1);
    }
  }
  return;
}

/* @k10d lens_handler_0e01a4 @ 0x000e01a4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void lens_handler_0e01a4(void)
{
  lens_check_set_state_flag();
  lens_check_two_state_flags();
  lens_clear_flag_set_bit();
  return;
}

/* @k10d lens_check_set_state_flag @ 0x000e01b0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates multiple bit flags in global state variables and conditionally sets a
 *   specific bit in DAT_0003c123.
 * summary:
 *   The function checks a combination of bits in DAT_0003c127, DAT_0003c128, DAT_0003c023,
 *   and DAT_0003c12c. If the initial conditions are met and DAT_0003c12c bit 5 is set, it
 *   calls check_and_dispatch_state_flags. If that returns 1 and DAT_0003c123 bit 6 is
 *   clear, it calls dispatch_event_if_enabled_000e1470, lens_wait_status_bit_clear,
 *   and clear_bit2_and_bit7_flags, then sets bit 6 of DAT_0003c123. Otherwise, if
 *   DAT_0003c12c bit 5 is clear, it clears bit 6 of DAT_0003c123.
 * @end */
void lens_check_set_state_flag(void)

{
  int iVar1;
  
  if ((((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c023).b0 == 0))) {
    if ((BITS8(0x3c12c).b5 == 0)) {
      IO8(0x3c123) = IO8(0x3c123) & 0xbf;
    }
    else if (((BITS8(0x3c123).b6 == 0)) && (iVar1 = check_and_dispatch_state_flags(), iVar1 == 1)) {
      dispatch_event_if_enabled_000e1470(199);
      lens_wait_status_bit_clear();
      clear_bit2_and_bit7_flags();
      IO8(0x3c123) = IO8(0x3c123) | 0x40;
    }
  }
  return;
}

/* @k10d lens_clear_flag_set_bit @ 0x000e0202
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 5 of DAT_00000403 and sets bit 4 of DAT_00000503 when two specific bits in
 *   DAT_0003c126 and DAT_0003c143 are set.
 * summary:
 *   The function checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are both set. If
 *   so, it clears bit 5 of DAT_00000403 and sets bit 4 of DAT_00000503. It then checks bit
 *   1 of DAT_00000008; if set, it sets bit 7 of DAT_0003c130 and calls
 *   update_status_byte_and_send_000e1af0. The roles of the DAT globals are unknown.
 * @end */
void lens_clear_flag_set_bit(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    BITS8(0x403).b4 = 0;
    BITS8(0x503).b4 = 1;
    bVar1 = IO8(0x8);
    if ((bVar1 & 2) != 0) {
      BITS8(0x3c130).b7 = 1;
      update_status_byte_and_send_000e1af0();
    }
  }
  return;
}

/* @k10d lens_check_two_state_flags @ 0x000e0238
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Evaluates two independent bit-flag conditions and calls associated handlers if they are
 *   newly satisfied.
 * summary:
 *   The function checks a primary gate condition involving DAT_0003c127, DAT_0003c114, and
 *   DAT_0003c023. If passed, it tests two sub-conditions: one involving DAT_0003c130 and
 *   another involving DAT_0003c128 and DAT_0003c12d. For each sub-condition that is met and
 *   not already flagged, it calls clear_bit7_and_call_helper, sets a specific bit in a
 *   state variable (DAT_0003c130 or DAT_0003c123), and calls a secondary handler
 *   (update_status_byte_and_send_000e1b62 or check_key_enabled_and_dispatch). Finally, it
 *   calls lens_wait_flag_clear_timeout or lens_wait_status_bit_clear based on
 *   which sub-condition was triggered.
 * @end */
void lens_check_two_state_flags(void)

{
  bool bVar1;
  bool bVar2;
  
  if ((((BITS8(0x3c127).b7 != 0)) && ((BITS8(0x3c114).b6 != 0))) && ((BITS8(0x3c023).b0 == 0))) {
    bVar1 = false;
    if (((BITS8(0x3c130).b7 == 0)) && ((BITS8(0x3c02f).b0 == 0))) {
      clear_bit7_and_call_helper();
      IO8(0x3c130) = IO8(0x3c130) | 0x80;
      update_status_byte_and_send_000e1b62();
      bVar1 = true;
    }
    bVar2 = false;
    if ((BITS8(0x3c128).b7 != 0)) {
      if ((BITS8(0x3c12d).b2 == 0)) {
        IO8(0x3c123) = IO8(0x3c123) & 0xbf;
      }
      else if (((IO8(0x3c123) & 0x40) == 0) && ((BITS8(0x3c02f).b0 == 0))) {
        clear_bit7_and_call_helper();
        check_key_enabled_and_dispatch(0xda);
        IO8(0x3c123) = IO8(0x3c123) | 0x40;
        bVar2 = true;
      }
    }
    if (bVar1) {
      lens_wait_flag_clear_timeout();
    }
    if (bVar2) {
      lens_wait_status_bit_clear();
    }
  }
  return;
}

/* @k10d lens_dispatch_pending_status @ 0x000e02bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a set of global status flags and conditionally invokes handler functions based
 *   on their state.
 * summary:
 *   The function evaluates multiple bit flags in global variables (DAT_0003c127,
 *   DAT_0003c128, etc.) to determine which of several handler functions
 *   (check_key_enabled_and_dispatch, update_status_byte_and_send_000e1b62,
 *   dispatch_event_if_enabled_000e1470) should be called. It unconditionally calls
 *   lens_write_3c1ec and may call clear_bit2_and_bit7_flags or lens_wait_flag_clear_timeout
 *   depending on the results of the previous checks. The specific meaning of the flags and
 *   handlers is not determinable from the provided context.
 * @end */
void lens_dispatch_pending_status(void)

{
  bool bVar1;
  bool bVar2;
  int iVar3;
  
  bVar1 = false;
  bVar2 = false;
  if ((BITS8(0x3c127).b5 == 0)) {
    if (((IO8(0x3c127) & 0x80) != 0) && ((BITS8(0x3c114).b6 != 0))) {
      if (((BITS8(0x3c128).b7 != 0)) &&
         ((((BITS8(0x3c12d).b2 != 0) && ((BITS8(0x3c128).b3 != 0))) && ((IO8(0x3c02f) & 1) == 0)))) {
        check_key_enabled_and_dispatch(0xdb);
        bVar1 = true;
      }
      if (((BITS8(0x3c130).b7 != 0)) && ((IO8(0x3c02f) & 1) == 0)) {
        BITS8(0x3c130).b7 = 0;
        update_status_byte_and_send_000e1b62();
        bVar2 = true;
      }
    }
  }
  else if ((((BITS8(0x3c128).b7 != 0)) && ((BITS8(0x3c12c).b5 != 0))) &&
          (((BITS8(0x3c128).b3 != 0) && (iVar3 = check_and_dispatch_state_flags(), iVar3 == 1)))) {
    dispatch_event_if_enabled_000e1470(0xc5);
    bVar1 = true;
  }
  lens_write_3c1ec();
  if ((bVar1) && (lens_wait_status_bit_clear(), (BITS8(0x3c127).b5 != 0))) {
    clear_bit2_and_bit7_flags();
  }
  if (bVar2) {
    lens_wait_flag_clear_timeout();
  }
  return;
}

/* @k10d lens_write_3c1ec @ 0x000e035c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_write_3c1ec(void)

{
  bool bVar1;
  
  bVar1 = false;
  if (((BITS8(0x3c127).b5 == 0)) && ((BITS8(0x3c127).b7 == 0))) {
    if ((((BITS8(0x3c127).b3 != 0)) || ((BITS8(0x3c126).b1 != 0))) &&
       (((BITS8(0x3f505).b0 != 0) && ((BITS8(0x3f505).b1 != 0))))) {
      bVar1 = true;
    }
  }
  else if ((BITS8(0x3f505).b1 == 0)) {
    if ((((BITS8(0x3f505).b0 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c128).b2 != 0))) {
      bVar1 = true;
    }
  }
  else if (((BITS8(0x3c128).b2 != 0)) ||
          (((BITS8(0x3c127).b5 != 0) && ((BITS8(0x3c128).b7 == 0))))) {
    bVar1 = true;
  }
  if ((bVar1) && ((BITS8(0x3c02f).b0 == 0))) {
    if ((BITS8(0x3c00f).b6 == 0)) {
      call_subroutine_with_arg_9();
      IO8(0x3c1ec) = IO8(0x3c1ec) | 2;
      update_state_flags_and_dispatch();
      IO8(0x3c1ec) = IO8(0x3c1ec) & 0xfd;
    }
    if ((BITS8(0x3c02f).b0 == 0)) {
      run_gated_polling_loop();
    }
  }
  return;
}

/* @k10d lens_handler_0e03e8 @ 0x000e03e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_handler_0e03e8(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = false;
  if (((((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) &&
      ((BITS8(0x3c12c).b5 != 0))) && (iVar2 = check_and_dispatch_state_flags(), iVar2 == 1)) {
    dispatch_event_if_enabled_000e155a(0x93,(uint32_t)&DAT_0003c13c,1);
    bVar1 = true;
  }
  if (bVar1) {
    lens_wait_status_bit_clear();
  }
  return;
}

/* @k10d lens_wait_status_bit_clear @ 0x000e042c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status byte until bit 4 clears or a 400-iteration timeout expires, issuing
 *   commands based on bit 5.
 * summary:
 *   Checks bit 7 of DAT_0003c128 to enable the wait loop. Inside the loop, it calls
 *   dispatch_key_event or lens_read_bytes_if_enabled depending on bit 5 of DAT_0003c127, then
 *   checks bit 4 of DAT_0003c12f. If the bit is set, it calls call_subroutine_with_ten,
 *   decrements the counter, and calls test_bit2_of_dat_00000008 to verify a condition
 *   (returns 1 to continue). The function exits early if the timeout is reached or the
 *   condition check fails.
 * @end */
void lens_wait_status_bit_clear(void)

{
  int iVar1;
  short sVar2;
  
  if ((BITS8(0x3c128).b7 != 0)) {
    sVar2 = 400;
    while( true ) {
      if ((BITS8(0x3c127).b5 == 0)) {
        dispatch_key_event(0x78,(uint32_t)&DAT_0003c12f);
      }
      else {
        lens_read_bytes_if_enabled(0x6a,(volatile void *)&DAT_0003c12f,1);
      }
      if ((BITS8(0x3c12f).b4 == 0)) break;
      call_subroutine_with_ten();
      sVar2 = sVar2 + -1;
      if (sVar2 == 0) {
        return;
      }
      iVar1 = test_bit2_of_dat_00000008();
      if (iVar1 != 1) {
        return;
      }
    }
  }
  return;
}

/* @k10d lens_wait_flag_clear_timeout @ 0x000e0488
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status byte until bit 7 clears, with a 4000-iteration timeout and periodic
 *   checks.
 * summary:
 *   Checks two bit flags in DAT_0003c127 and DAT_0003c114. If both are set, it enters a
 *   loop calling dispatch_key_event to read a status byte into DAT_0003c12d. It waits for
 *   bit 7 of that byte to clear, calling call_subroutine_with_mode_delay (likely a delay)
 *   and checking test_bit2_of_dat_00000008 (likely a cancellation check) on each iteration.
 *   Exits if the timeout counter reaches zero or if test_bit2_of_dat_00000008 returns a
 *   value other than 1.
 * @end */
void lens_wait_flag_clear_timeout(void)

{
  int iVar1;
  short sVar2;
  
  if (((BITS8(0x3c127).b7 != 0)) && ((BITS8(0x3c114).b6 != 0))) {
    sVar2 = 4000;
    while (dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d), (BITS8(0x3c12d).b7 != 0)) {
      call_subroutine_with_mode_delay();
      sVar2 = sVar2 + -1;
      if (sVar2 == 0) {
        return;
      }
      iVar1 = test_bit2_of_dat_00000008();
      if (iVar1 != 1) {
        return;
      }
    }
  }
  return;
}

/* @k10d lens_set_flag_two_bits @ 0x000e0506
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 3 of DAT_0003c130 and calls update_status_byte_and_send_000e1af0 when bits 5
 *   and 6 of two other globals are set.
 * summary:
 *   Checks bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143. If both are set, it ORs value 8
 *   into DAT_0003c130 and invokes update_status_byte_and_send_000e1af0. The roles of the
 *   DAT globals and the callee are unknown.
 * @end */
void lens_set_flag_two_bits(void)

{
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    BITS8(0x3c130).b3 = 1;
    update_status_byte_and_send_000e1af0();
  }
  return;
}

/* @k10d lens_set_3c130_b3 @ 0x000e0528
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_set_3c130_b3(void)

{
  if ((BITS8(0x3c127).b7 != 0)) {
    BITS8(0x3c130).b3 = 1;
    update_status_byte_and_send_000e1b62();
    check_key_enabled_and_dispatch(0xd2);
  }
  return;
}

/* @k10d lens_clear_flag_both_bits @ 0x000e054a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of DAT_0003c130 and calls update_status_byte_and_send_000e1af0 if specific
 *   bits in two other globals are set.
 * summary:
 *   Checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are both set. If true, it
 *   clears bit 3 of DAT_0003c130 (via AND with 0xf7) and invokes
 *   update_status_byte_and_send_000e1af0. The role of the globals and the callee is
 *   unknown.
 * @end */
void lens_clear_flag_both_bits(void)

{
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    BITS8(0x3c130).b3 = 0;
    update_status_byte_and_send_000e1af0();
  }
  return;
}

/* @k10d lens_handle_flag_80_event @ 0x000e056c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks bit 7 of DAT_0003c127 and, if set, clears bit 3 of DAT_0003c130 and calls three
 *   helper functions.
 * summary:
 *   The function tests bit 7 (0x80) of the global byte DAT_0003c127. If the bit is set, it
 *   calls check_key_enabled_and_dispatch with argument 0xd1, clears bit 3 (0x08) of
 *   DAT_0003c130, and calls update_status_byte_and_send_000e1b62. It then conditionally
 *   calls lens_wait_flag_clear_timeout if bit 6 (0x40) of DAT_0003c114 is set. The
 *   specific roles of the DAT globals and callee functions are not determinable from the
 *   provided information.
 * @end */
void lens_handle_flag_80_event(void)

{
  if ((BITS8(0x3c127).b7 != 0)) {
    check_key_enabled_and_dispatch(0xd1);
    BITS8(0x3c130).b3 = 0;
    update_status_byte_and_send_000e1b62();
    if ((BITS8(0x3c114).b6 != 0)) {
      lens_wait_flag_clear_timeout();
    }
  }
  return;
}

/* @k10d lens_update_low_nibble @ 0x000e063c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates the lower 3 bits of a global byte if two specific flag bits are set in other
 *   globals.
 * summary:
 *   Checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are set. If both are true, it
 *   replaces the lower 3 bits of DAT_0003c130 with the lower 3 bits of param_1 and calls
 *   update_status_byte_and_send_000e1af0. The role of the globals and the callee is
 *   unknown.
 * @end */
void lens_update_low_nibble(byte param_1)

{
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    IO8(0x3c130) = IO8(0x3c130) & 0xf8 | param_1 & 7;
    update_status_byte_and_send_000e1af0();
  }
  return;
}

/* @k10d lens_update_low_three_bits @ 0x000e0672
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Merges the low 3 bits of param_1 into DAT_0003c130 if bit 7 of DAT_0003c127 is set,
 *   then calls update_status_byte_and_send_000e1b62.
 * summary:
 *   Checks bit 7 of the global DAT_0003c127. If set, it preserves the upper 5 bits of
 *   DAT_0003c130 and replaces the lower 3 bits with the lower 3 bits of param_1. It then
 *   invokes update_status_byte_and_send_000e1b62. The specific roles of the globals and the
 *   callee are not determinable from the provided context.
 * @end */
void lens_update_low_three_bits(byte param_1)

{
  if ((BITS8(0x3c127).b7 != 0)) {
    IO8(0x3c130) = IO8(0x3c130) & 0xf8 | param_1 & 7;
    update_status_byte_and_send_000e1b62();
  }
  return;
}

/* @k10d lens_check_two_flag_conditions @ 0x000e06a0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests specific bits in two global byte variables and conditionally calls one of two
 *   subroutines.
 * summary:
 *   The function checks if bit 5 of DAT_0003c127 and bit 7 of DAT_0003c128 are set. If so,
 *   it branches based on bit 1 of DAT_0003c12c and bit 0 of DAT_0003c02f, calling
 *   clear_bit2_and_bit7_flags or check_and_dispatch_state_flags depending on additional
 *   flags in DAT_0000000b and DAT_00000008. It returns the value of bits 2-3 of
 *   DAT_0000000b.
 * @end */
uint lens_check_two_flag_conditions(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) {
    if (((BITS8(0x3c12c).b1 == 0)) || ((BITS8(0x3c02f).b0 != 0))) {
      clear_bit2_and_bit7_flags();
    }
    else {
      bVar1 = IO8(0xb);
      if ((bVar1 & 4) == 0) {
        check_and_dispatch_state_flags();
      }
      else {
        bVar1 = IO8(0x8);
        if ((bVar1 & 4) != 0) {
          clear_bit2_and_bit7_flags();
        }
      }
    }
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}

/* @k10d lens_read_byte_1 @ 0x000e06f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint lens_read_byte_1(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) {
    if ((BITS8(0x3c02f).b0 == 0)) {
      lens_poll_byte_until_change();
      bVar1 = IO8(0x8);
      if ((bVar1 & 2) == 0) {
        if ((BITS8(0x3f3f2).b1 == 0)) {
          dispatch_on_state_flags_000e223e();
        }
      }
      else {
        bVar1 = IO8(0x8);
        if ((bVar1 & 4) != 0) {
          clear_flag_bit1_in_global();
        }
      }
    }
    else {
      clear_flag_bit1_in_global();
    }
  }
  bVar1 = IO8(0x8);
  return (bVar1 & 3) >> 1;
}

/* @k10d lens_read_byte_2 @ 0x000e074e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint lens_read_byte_2(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c127).b7 != 0)) && ((BITS8(0x3c114).b6 != 0))) &&
     (bVar1 = IO8(0x8), (bVar1 & 4) != 0)) {
    lens_call_four_helpers();
  }
  bVar1 = IO8(0xb);
  return (bVar1 & 7) >> 2;
}
