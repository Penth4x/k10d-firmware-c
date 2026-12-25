/* shutter_mirror_ops_6.c - Companion Shutter/Mirror Part 6 (0xcec1c..0xcffd2)
 * Consolidated from 30 single-function .c files in companion/src/999_unassigned/ and 998_table_handlers/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000cec1c @ 0x000cec1c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_4(void)
{
  if ((IO8(0x3c335) & 8) != 0) {
    IO16(0x3ce24) = IO16(0x3c402);
    sm_write_hw_ports_and_update_flags();
    IO8(0x3c335) = IO8(0x3c335) & 0xf7;
    cc_toggle_bit_and_dispatch_u();
  }
  return;
}


/* @k10d FUN_000cec4e @ 0x000cec4e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_5(void)
{
  if ((IO8(0x3c335) & 0x10) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fb);
    IO8(0x3c21f) = 0x24;
    sm_check_status_and_reset_state();
    IO8(0x3c335) = IO8(0x3c335) & 0xef;
    cc_call_single_argument_function();
  }
  return;
}


/* @k10d FUN_000cec88 @ 0x000cec88
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_6(void)
{
  if ((IO8(0x3c335) & 0x20) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fc);
    IO8(0x3c21f) = 0x25;
    sm_check_status_and_reset_state();
    IO8(0x3c335) = IO8(0x3c335) & 0xdf;
    cc_toggle_bit_and_dispatch_v();
  }
  return;
}


/* @k10d FUN_000cecc2 @ 0x000cecc2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_7(void)
{
  if ((IO8(0x3c335) & 0x40) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fd);
    sm_call_single_function_with_global();
    IO8(0x3c335) = IO8(0x3c335) & 0xbf;
    cc_call_subroutine_with_arg_0x96();
  }
  return;
}


/* @k10d FUN_000cecf4 @ 0x000cecf4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_8(void)
{
  if ((IO8(0x3c335) & 0x80) != 0) {
    IO16(0x3ce40) = (ushort)IO8(0x3c3fe);
    sm_initialize_state_and_call_routines();
    IO8(0x3c335) = IO8(0x3c335) & 0x7f;
    cc_call_single_argument_function_6();
  }
  return;
}


/* @k10d FUN_000ced26 @ 0x000ced26
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_9(void)
{
  if ((BITS8(0x3c334).b0 != 0)) {
    process_flagged_buffer_groups();
    IO8(0x3c334) = IO8(0x3c334) & 0xfe;
    cc_toggle_bit_and_dispatch_w();
  }
  return;
}


/* @k10d FUN_000ced46 @ 0x000ced46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_10(void)
{
  if ((BITS8(0x3c334).b1 != 0)) {
    reset_state_and_dispatch();
    IO8(0x3c334) = IO8(0x3c334) & 0xfd;
    cc_toggle_bit_and_dispatch_x();
  }
  return;
}


/* @k10d FUN_000ced66 @ 0x000ced66
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_11(void)
{
  if ((BITS8(0x3c334).b2 != 0)) {
    af_safox_write_3cc6a();
    IO8(0x3c334) = IO8(0x3c334) & 0xfb;
    cc_toggle_bit_and_dispatch_y();
  }
  return;
}


/* @k10d FUN_000ced86 @ 0x000ced86
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_12(void)
{
  if ((BITS8(0x3c334).b3 != 0)) {
    sm_conditional_call_two_routines();
    IO8(0x3c334) = IO8(0x3c334) & 0xf7;
    cc_call_single_argument_function_1();
  }
  return;
}


/* @k10d FUN_000ceda6 @ 0x000ceda6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_13(void)
{
  if ((BITS8(0x3c334).b4 != 0)) {
    sm_accumulate_offset_and_write_cc2a();
    IO8(0x3c334) = IO8(0x3c334) & 0xef;
    cc_call_single_argument_wrapper_2();
  }
  return;
}


/* @k10d FUN_000cedc6 @ 0x000cedc6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_14(void)
{
  if ((BITS8(0x3c334).b5 != 0)) {
    sm_write_state_to_cc100_and_cc117();
    IO8(0x3c334) = IO8(0x3c334) & 0xdf;
    cc_toggle_bit_and_dispatch_z();
  }
  return;
}


/* @k10d FUN_000cede6 @ 0x000cede6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_15(void)
{
  if ((BITS8(0x3c334).b6 != 0)) {
    sm_compute_state_index_and_dispatch();
    IO8(0x3c334) = IO8(0x3c334) & 0xbf;
    cc_toggle_bit_and_dispatch_aa();
  }
  return;
}


/* @k10d FUN_000cee06 @ 0x000cee06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void __attribute__((noinline, noipa)) sm_status_dispatch_16(void)
{
  if ((BITS8(0x3c334).b7 != 0)) {
    sm_empty_stub();
    IO8(0x3c334) = IO8(0x3c334) & 0x7f;
    cc_toggle_bit_and_dispatch_ab();
  }
  return;
}


/* @k10d run_state_machine_loop @ 0x000cee34
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Executes a do-while state machine driven by the global variable DAT_0003ce10 until it
 *   reaches zero.
 * summary:
 *   The function reads the current state from DAT_0003ce10, clears it, and dispatches to
 *   one of several sub-functions based on the state value (0xd through 0x12). Each branch
 *   updates the state variable to the next value, creating a loop that continues until the
 *   state becomes 0. The final value of DAT_0003ce10 is returned. No verified callee names
 *   are available to determine the specific subsystem or purpose of the states.
 * @end */
uint8_t __attribute__((noinline, noipa)) sm_run_state_machine_loop(void)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = (uint)IO8(0x3ce10);
  do {
    IO8(0x3ce10) = 0;
    switch(uVar2) {
    case 0xd:
      af_safox_write_3ce22();
    case 0xc:
      uVar2 = sm_process_status_flags_and_dispatch();
      break;
    case 0xe:
      sm_zero_fill_two_byte_array((int)(0x5d8),(uint16_t *)(0x3d000));
      uVar2 = 0xc;
      break;
    case 0x10:
      sm_initialize_state_variables();
    case 0xf:
      uVar2 = 1;
      if (((BITS8(0x3ce06).b0 != 0)) && (iVar1 = toggle_bit2_of_dat_ce09(), iVar1 == 0)) {
        uVar2 = sm_poll_event_and_dispatch_1();
      }
      break;
    case 0x11:
      uVar2 = af_safox_set_3ce08_b1();
      break;
    case 0x12:
      uVar2 = 0;
      break;
    default:
      uVar2 = sm_update_status_flags_and_dispatch_1();
    }
  } while (uVar2 != 0);
  return IO8(0x3ce10);
}


/* @k10d update_status_flags_and_dispatch_000ceeac @ 0x000ceeac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates several global flag bytes based on input conditions and calls helper functions
 *   to handle specific states.
 * summary:
 *   The function manipulates bits in global variables DAT_0003ce09, DAT_0003ce01,
 *   DAT_0003ce07, and DAT_0003ce05. It calls af_safox_write_3ce62 unconditionally. Depending on the
 *   state of DAT_0003cf03 and DAT_0003c4dd, it calls clear_flag_and_call_handler_000ce7bc
 *   and potentially FUN_000cd21e, af_safox_set_3ce62_b0, or af_safox_set_3c180_b3. It
 *   returns a small integer code (0xe, 0x10, 0x11, or the result of FUN_000cd21e).
 * @end */
uint32_t sm_update_status_flags_and_dispatch_1(void)

{
  undefined4 uVar1;
  
  uVar1 = 0xe;
  if ((BITS8(0x3c036).b0 == 0)) {
    BITS8(0x3ce09).b2 = 1;
  }
  else if ((BITS8(0x3ce09).b2 != 0)) {
    BITS8(0x3ce09).b2 = 0;
  }
  if ((BITS8(0x3f287).b7 != 0)) {
    BITS8(0x3ce09).b7 = 1;
  }
  BITS8(0x3ce01).b5 = 0;
  BITS8(0x3ce07).b2 = 0;
  BITS8(0x3ce05).b6 = 0;
  af_safox_write_3ce62();
  IO16(0x3cfc8) = 0;
  if (((BITS8(0x3cf03).b0 == 0)) && ((BITS8(0x3c4dd).b1 == 0))) {
    sm_clear_flag_and_call_handler();
    uVar1 = 0x10;
    IO16(0x3cf2a) = IO16(0x3f2a8);
    if ((BITS8(0x3ce08).b5 != 0)) {
      IO16(0x3cf2a) = IO16(0x3f2a8) >> 1;
    }
    if ((IO8(0x3ce01) & 1) == 0) {
      if ((((IO8(0x3ce01) & 0x80) == 0) || ((IO8(0x3ce01) & 0x40) == 0)) &&
         ((BITS8(0x3f2d8).b7 == 0))) {
        if ((BITS8(0x3f284).b2 != 0)) {
          uVar1 = sm_compute_adjusted_offset();
        }
      }
      else {
        BITS8(0x3ce05).b6 = 1;
        if ((IO8(0x3ce09) & 1) == 0) {
          uVar1 = af_safox_set_3ce62_b0();
        }
        else {
          af_safox_set_3c180_b3(0);
          af_safox_set_3c180_b3(1);
          IO8(0x3ce17) = IO8(0x3f48d);
          BITS8(0x3ce08).b1 = 1;
          uVar1 = 0x11;
        }
      }
    }
    else {
      IO16(0x3cf2a) = (ushort)IO8(0x3f488);
    }
  }
  return uVar1;
}


/* @k10d initialize_state_variables_000cef92 @ 0x000cef92
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets several global state variables and calls four initialization routines.
 * summary:
 *   The function calls af_safox_read_3cf04, dispatch_param_to_callees, af_safox_write_3cf0a, and
 *   clear_flag_if_bit6_set. It sets _DAT_0003cf00 to 0, sets bit 0 of DAT_0003ce06, and
 *   writes 0xff and 0x13 to DAT_00000048 and DAT_0000004e respectively. It also copies
 *   ae_values between several _DAT_ globals.
 * @end */
void __attribute__((noinline, noipa)) sm_initialize_state_variables(void)

{
  af_safox_read_3cf04();
  dispatch_param_to_callees(IO16(0x3f250));
  IO32(0x3cf00) = 0;
  af_safox_write_3cf0a();
  BITS8(0x3ce06).b0 = 1;
  IO16(0x48) = 0xffff;
  IO16(0x4e) = 0x813;
  IO16(0x3ce34) = IO16(0x3ce18);
  IO16(0x3ce1c) = IO16(0x5a);
  clear_flag_if_bit6_set();
  IO16(0x3cd60) = IO16(0x3c134);
  return;
}


/* @k10d poll_event_and_dispatch_000ceff6 @ 0x000ceff6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls for a pending event in a loop and dispatches it based on state flags.
 * summary:
 *   The function enters a do-while loop that calls poll_event_and_dispatch_000cbe84 to
 *   check for an event (likely a message or interrupt). It continues polling as long as no
 *   event is found (iVar2 == 0) and certain state conditions in DAT_0003cf0b and
 *   DAT_0003cf2c are met. Once an event is detected or the loop exits, it performs cleanup
 *   or state transitions by clearing bits in DAT_0003ce06 and calling several other
 *   functions (clear_flag_and_set_state, check_flag_and_call_helper, etc.)
 *   depending on the value of DAT_0003ce10 and other flags. The return value is the result
 *   of the event check or a subsequent status code.
 * @end */
int __attribute__((noinline, noipa)) sm_poll_event_and_dispatch_1(void)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  
  do {
    process_buffered_value_with_scaling();
    sm_update_timer_counter_and_flags(0x80);
    if (IO8(0x3f489) <= IO16(0x3cf2c)) {
      BITS8(0x3ce07).b2 = 1;
    }
    uVar2 = 0;
    if (((BITS8(0x3ce01).b0 == 0)) && (IO8(0x3f48b) <= IO16(0x3cf2c))) {
      uVar2 = 1;
    }
    iVar3 = sm_poll_event_and_dispatch(0xf,uVar2);
  } while ((((iVar3 == 0) && ((IO8(0x3cf0b) & 8) == 0)) &&
           (((IO16(0x3cf2c) < IO16(0x3cf2a) && ((BITS8(0x3cf0e).b5 == 0))) ||
            (iVar3 = sm_dispatch_params_and_update_timer(), iVar3 != 0)))) && (bVar1 = IO8(0x5), (bVar1 & 0x80) != 0));
  iVar3 = 0;
  if (IO8(0x3ce10) == '\0') {
    IO8(0x3ce06) = IO8(0x3ce06) & 0xfe;
    clear_flag_and_set_state();
    check_flag_and_call_helper();
    if ((IO8(0x3cf0b) & 8) == 0) {
      iVar4 = af_safox_set_3ce05_b4(0);
      if (((BITS8(0x3c128).b6 == 0)) || ((IO8(0x3ce06) & 4) == 0)) {
        iVar3 = sm_configure_parameter_blocks();
        af_safox_set_3cf09_b3();
      }
      else {
        check_and_update_byte_flag();
        bVar5 = false;
        if (((BITS8(0x3c12e).b4 != 0)) || ((IO8(0x3c12e) & 0xc) == 0)) {
          bVar5 = true;
        }
        if (!bVar5) {
          iVar3 = sm_configure_parameter_blocks();
        }
        af_safox_set_3cf09_b3();
      }
      if (iVar4 != 0) {
        iVar3 = iVar4;
      }
      IO16(0x3ce18) = IO16(0x3ce18) - IO16(0x3ce34);
    }
    else {
      IO8(0x3ce10) = '\x06';
    }
  }
  return iVar3;
}


/* @k10d process_status_flags_and_dispatch @ 0x000cf10a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks multiple global status flags and conditionally calls a series of handler
 *   functions based on their state.
 * summary:
 *   The function evaluates bits in DAT_0003ce09, DAT_0003c18d, and other globals to
 *   determine which subsystems need updating. It calls check_condition_flag and
 *   poll_event_and_dispatch_000cbe84 first, then branches into several other functions
 *   (clear_high_bits_in_buffer, update_status_flags_and_counters_000cdcf4, etc.) depending
 *   on specific flag combinations. It also manages the state of DAT_0003cfc7 based on
 *   conditions involving DAT_0003f485 and DAT_0003cb80.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_process_status_flags_and_dispatch(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((BITS8(0x3ce09).b7 == 0)) {
    uVar1 = sm_check_condition_flag();
    iVar2 = sm_poll_event_and_dispatch(0xc,uVar1);
    if (iVar2 == 0) {
      clear_high_bits_in_buffer();
      if ((IO8(0x3ce09) & 0x40) == 0) {
        sm_update_status_flags_and_counters();
        compute_clamped_parameter_value();
        sm_copy_two_record_blocks();
        clamp_dat_0003ce30_non_negative();
      }
      if ((BITS8(0x3c18d).b6 != 0)) {
        af_safox_set_3c180_b3(0);
      }
      af_safox_set_3ce06_b1();
      poll_status_and_clear_flags(0x12);
    }
  }
  if ((IO8(0x3ce09) & 0x20) == 0) {
    sm_clear_flag_and_call_helpers_1();
  }
  if (((IO8(0x3f485) != 0) && ((BITS8(0x3ce01).b0 == 0))) && ((BITS8(0x3ce02).b7 == 0))) {
    if (((IO8(0x3cb80) & 1) == 0) || ((BITS8(0x3ce01).b6 != 0))) {
      IO8(0x3cfc7) = 0;
    }
    else {
      if (IO8(0x3cfc7) == 0) {
        if (((BITS8(0x3cb9b).b7 != 0)) && (IO16(0x3cc30) < 0x100)) {
          IO8(0x3cfc7) = IO8(0x3f485);
          uVar3 = sm_dispatch_state_change_request(1);
        }
      }
      else if ((((signed char)IO8(0x3cfc7) < '\0') && ((BITS8(0x3cbef).b6 != 0))) ||
              ((IO8(0x3cb80) & 8) == 0)) {
        IO8(0x3cfc7) = 0;
      }
      else {
        IO8(0x3cfc7) = IO8(0x3cfc7) | 0x80;
      }
    }
  }
  return uVar3;
}


/* @k10d compute_state_word_and_lookup_values @ 0x000cf204
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Derives a 16-bit state word from global flags and populates associated lookup-table
 *   ae_values.
 * summary:
 *   The function reads multiple global flag bytes to compute a 16-bit value stored in
 *   DAT_0003cf0e. It uses the low byte of this value as an index into a table at 0xfaf00 to
 *   populate DAT_0003cf0c and DAT_0003cf0d. It also computes additional ae_values stored in
 *   _DAT_0003cf04 and _DAT_0003cfa0/_DAT_0003cfa4 using tables at 0xfafa8 and 0xfaf18,
 *   masked by _DAT_0003f2bc. Finally, it calls mask_value_by_flag_table with the low byte
 *   of the state word and update_status_flags_000cf38e.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_state_word_and_lookup_values(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar2 = 0;
  uVar3 = 0;
  if ((BITS8(0x3f282).b7 == 0)) {
    bVar1 = IO8(0x3f2ad);
    if (IO8(0x3f2ad) == 0) {
      bVar1 = IO8(0x3c467);
    }
    uVar2 = (uint)bVar1;
    if (((((BITS8(0x3f286).b5 == 0)) || ((BITS8(0x3c4dd).b0 != 0))) || ((BITS8(0x3cbef).b5 != 0))
        ) || ((((BITS8(0x3c127).b3 != 0) &&
               (((((BITS8(0x3c127).b4 == 0) && ((BITS8(0x3c127).b6 == 0))) &&
                 ((BITS8(0x3c127).b7 == 0))) || ((BITS8(0x3c114).b0 != 0))))) &&
              (((BITS8(0x3f282).b2 == 0) || (IO8(0x3ce2f) != '\x06')))))) {
      if ((BITS8(0x3ce07).b3 == 0)) {
        if (uVar2 == 0) {
          if (((BITS8(0x3f287).b1 != 0)) && (((BITS8(0x3cb80).b0 != 0) || (IO8(0x3ce2f) != '\0')))) {
            uVar2 = 0x8000;
            uVar3 = 2;
          }
        }
        else if (((BITS8(0x3f287).b0 == 0)) &&
                (((IO8(0x3c3b1) != '\x01' || ((BITS8(0x3f286).b4 == 0))) &&
                 ((BITS8(0x3cbef).b5 == 0))))) {
          uVar3 = 0;
        }
        else {
          uVar3 = 1;
        }
      }
      else {
        uVar2 = uVar2 | 0x8000;
      }
    }
    else {
      uVar2 = 6;
    }
  }
  IO8(0x3cf0e) = (undefined1)uVar2;
  uVar4 = uVar2 & 0xff;
  IO8(0x3cf0c) = ((uint8_t *)&DAT_000faf00)[uVar4 * 2];
  IO8(0x3cf0d) = ((uint8_t *)&DAT_000faf01)[uVar4 * 2];
  if ((short)uVar2 < 0) {
    uVar4 = IO8(0x3cbef) & 0xf;
  }
  IO32(0x3cf04) = *(const uint *)(0xfaf18 + uVar4 * 0xc + uVar3 * 4) & IO32(0x3f2bc);
  if (1 < uVar3) {
    uVar3 = 1;
  }
  IO32(0x3cfa4) =
       (IO32(0x3f2bc) & 0xfff80000 | (IO32(0x3f2bc) & 0xfff8) << 3) &
       *(uint *)(uVar3 * 4 + uVar4 * 8 + 0xfafa8);
  IO32(0x3cfa4) =
       (IO32(0x3cf04) & 0xfff80000 | (IO32(0x3cf04) & 0xfff8) << 3 | IO32(0x3cfa4)) & IO32(0x3cfa4);
  IO32(0x3cfa0) = IO32(0x3cfa4) & *(uint *)(uVar4 * 8 + 0xfafa8);
  sm_mask_value_by_flag_table(uVar2 & 0xff);
  sm_update_status_flags_2();
  return;
}


/* @k10d update_status_flags_000cf38e @ 0x000cf38e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates two status byte globals based on comparisons between integer ae_values and a
 *   threshold.
 * summary:
 *   The function clears bit 0 of DAT_0003cfd0 and then conditionally sets bits 0, 6, and 7
 *   of DAT_0003cf0e and bit 0 of DAT_0003cfd0. The logic branches on whether DAT_0003f1b2
 *   is zero, comparing ae_values in DAT_0003cd78, DAT_0003f24e, DAT_0003f486, and DAT_0003f487
 *   against differences or scaled ae_values of DAT_0003f1b4 and DAT_0003f1b5. No external
 *   functions are called.
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flags_2(void)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  
  BITS8(0x3cfd0).b0 = 0;
  bVar1 = IO8(0x3cf0e);
  if (IO8(0x3f1b2) == '\0') {
    if (IO16(0x3cd78) <= IO16(0x3f24e)) {
      if ((int)(uint)IO8(0x3f487) < (int)((uint)IO16(0x3f24e) - (uint)IO16(0x3cd78))) {
        BITS8(0x3cf0e).b6 = 1;
      }
      bVar1 = IO8(0x3cf0e);
      if ((int)(uint)IO8(0x3f486) < (int)((uint)IO16(0x3f24e) - (uint)IO16(0x3cd78))) {
        bVar1 = IO8(0x3cf0e) | 0x80;
      }
    }
  }
  else {
    iVar3 = (uint)IO16(0x3cd78) - (uint)IO16(0x3f24e);
    if (IO16(0x3f24e) <= IO16(0x3cd78)) {
      if ((int)((uint)IO8(0x3f1b4) * 10 >> 4) < iVar3) {
        BITS8(0x3cfd0).b0 = 1;
      }
      uVar2 = (uint)IO8(0x3f1b4) * 0xf >> 4;
      if (((int)uVar2 < iVar3) &&
         (bVar1 = IO8(0x3cf0e) | 0x40, (int)(uVar2 + ((uint)IO8(0x3f1b5) * 10 >> 4)) < iVar3)) {
        bVar1 = IO8(0x3cf0e) | 0xc0;
      }
    }
  }
  IO8(0x3cf0e) = bVar1;
  return;
}


/* @k10d mask_value_by_flag_table @ 0x000cf41a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects a 16-bit value from a table by index and ANDs it with a mask built from flag
 *   bits.
 * summary:
 *   Loads a 16-bit entry from the table at DAT_000fb008 using param_1 as an index and
 *   stores it in DAT_0003ce6e and DAT_0003ce6c. If DAT_0003f2bc is not a specific sentinel,
 *   it iterates over flag bits in DAT_0003cfa4 to build a mask (uVar2) from corresponding
 *   table entries, then ANDs DAT_0003ce6e with this mask. Finally, it updates DAT_0003ce6a
 *   if it is zero and clears bit 3 of DAT_0003ce09 if set.
 * @end */
void __attribute__((noinline, noipa)) sm_mask_value_by_flag_table(int param_1)

{
  int iVar1;
  ushort uVar2;
  int iVar3;
  int iVar4;
  
  IO16(0x3ce6e) = (&DAT_000fb008)[param_1];
  IO16(0x3ce6c) = IO16(0x3ce6e);
  if (IO32(0x3f2bc) != 0xeee69f8d) {
    uVar2 = 0;
    iVar1 = 0xb;
    iVar4 = 8;
    iVar3 = 2;
    do {
      if ((IO32(0x3cfa4) & *(uint *)(iVar4 + 0xfafa8) & 0xffff00ff) != 0) {
        uVar2 = uVar2 | *(ushort *)((int)&DAT_000fb008 + iVar3);
      }
      if ((IO32(0x3cfa4) & *(uint *)((int)&DAT_000fafb0 + iVar4) & 0xffff00ff) != 0) {
        uVar2 = uVar2 | *(ushort *)((int)&DAT_000fb00a + iVar3);
      }
      if ((IO32(0x3cfa4) & *(uint *)((int)&DAT_000fafb8 + iVar4) & 0xffff00ff) != 0) {
        uVar2 = uVar2 | *(ushort *)((int)&DAT_000fb00c + iVar3);
      }
      iVar3 = iVar3 + 6;
      iVar4 = iVar4 + 0x18;
      iVar1 = iVar1 + -3;
    } while (2 < iVar1);
    do {
      if ((IO32(0x3cfa4) & *(uint *)(iVar4 + 0xfafa8) & 0xffff00ff) != 0) {
        uVar2 = uVar2 | *(ushort *)((int)&DAT_000fb008 + iVar3);
      }
      iVar3 = iVar3 + 2;
      iVar4 = iVar4 + 8;
      iVar1 = iVar1 + -1;
    } while (0 < iVar1);
    IO16(0x3ce6e) = IO16(0x3ce6e) & uVar2;
  }
  if (IO16(0x3ce6a) == 0) {
    IO16(0x3ce6a) = IO16(0x3ce6e);
  }
  if ((BITS8(0x3ce09).b3 != 0)) {
    IO16(0x3ce74) = 0;
    BITS8(0x3ce09).b3 = 0;
  }
  return;
}


/* @k10d update_timer_counter_and_flags @ 0x000cf51a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Increments a byte counter, processes a 32-bit bitmask to update status fields, and sets
 *   a flag based on threshold comparisons.
 * summary:
 *   The function increments the global byte at 0x3cf2c using a value derived from 0x4a. It
 *   iterates through a 32-bit mask (0x3cf00) to update 16-bit ae_values at 0x3cf30 and
 *   0x3cf6c, calling FUN_000cf6d8 for each set bit. It then compares the computed value
 *   against thresholds in 0x3f48e and 0x3f48a to set or clear bit 5 (0x20) of the flag word
 *   at 0x3cf0e. Finally, it calls af_safox_read_3f250 with the computed value.
 * @end */
void __attribute__((noinline, noipa)) sm_update_timer_counter_and_flags(uint8_t param_1)

{
  byte bVar1;
  undefined2 uVar2;
  undefined1 uVar3;
  uint uVar4;
  int iVar5;
  ushort uVar6;
  int iVar7;
  int iVar8;
  int iVar9;
  uint uVar10;
  uint uStack_30;
  int iStack_24;
  int iStack_20;
  
  uVar10 = IO32(0x3cf00);
  uVar6 = IO16(0x4a);
  uVar4 = (int)(uVar6 ^ 0xffffffff) >> 1;
  iVar5 = (uVar4 >> 8) - (uint)(byte)IO16(0x3cf2c);
  uVar6 = (ushort)iVar5;
  if ((signed char)iVar5 < '\0') {
    uVar6 = uVar6 + 0x80;
  }
  IO16(0x3cf2c) = IO16(0x3cf2c) + (uVar6 & 0xff);
  iVar5 = ((int)(uint)IO16(0x3cf2c) >> 1) * 0x100 + (uVar4 >> 1 & 0xff);
  bVar1 = IO8(0x2);
  uVar6 = (ushort)iVar5;
  if (((((bVar1 & 0x10) == 0) || (IO16(0x3cf2a) <= IO16(0x3cf2c))) || ((BITS8(0x3cf0e).b5 != 0)))
     || ((BITS8(0x3cf0e).b4 != 0))) {
    uVar2 = IO16(0x5a);
    wait_for_status_bits_and_copy();
    if (uVar10 == 0) {
      IO32(0x3cf00) = 0xffffffc0;
    }
    uVar2 = increment_counter_if_flag_set(uVar10,uVar2);
    uStack_30 = IO32(0x3cf00);
    uVar10 = IO32(0x3cfa4) & IO32(0x3cf00);
    iVar9 = -0x111b03c0;
    iStack_20 = 0;
    iVar8 = 0;
    iStack_24 = 0x14;
    iVar7 = 0;
    do {
      if (iVar9 < 0) {
        if ((int)uVar10 < 0) {
          *(ushort *)(iVar7 + 0x3cf30) = uVar6;
          *(undefined2 *)(iVar7 + 0x3cf6c) = uVar2;
          uVar3 = param_1;
          if (IO16(0x3cfc8) != 0) {
            uVar3 = (&DAT_0003cf10)[iVar8];
          }
          (&DAT_0003cf10)[iVar8] = uVar3;
          iStack_20 = sm_copy_entry_and_update_status_flags(iStack_20,iVar8);
        }
        iVar8 = iVar8 + 1;
        iVar7 = iVar7 + 2;
      }
      else if ((int)uStack_30 < 0) {
        *(ushort *)(iStack_24 * 2 + 0x3cf30) = uVar6;
        iStack_24 = iStack_24 + 1;
      }
      uStack_30 = uStack_30 << 1;
      uVar10 = uVar10 << 1;
      iVar9 = iVar9 * 2;
    } while (iVar9 != 0);
    uVar10 = IO32(0x3cf00) & IO32(0x3cfa0);
    if (uVar10 == IO32(0x3cfa0)) {
      IO16(0x3cf2e) = uVar6;
    }
    if ((((IO8(0x3f48e) != '\0') &&
         (uVar4 = unsigned_divide(iVar5,IO8(0x3f48e)), IO16(0x3cf2e) < uVar4)) &&
        (IO8(0x3f48a) < IO16(0x3cf2c))) || ((0 < iStack_20 || (uVar6 = IO16(0x3cf2e), uVar10 == 0)))
       ) {
      uVar6 = IO16(0x3cf2e);
      if (IO16(0x3cfc8) == 0) {
        BITS8(0x3cf0e).b5 = 1;
      }
      else {
        BITS8(0x3cf0e).b5 = 0;
      }
    }
  }
  IO16(0x3cf2e) = uVar6;
  af_safox_read_3f250(iVar5);
  return;
}


/* @k10d FUN_000cf6d8 @ 0x000cf6d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline, noipa)) sm_copy_entry_and_update_status_flags(int param_1,int param_2)

{
  uint uVar1;
  
  uVar1 = sm_copy_entry_from_indexed_table(param_2);
  if (-1 < param_1) {
    param_1 = -1;
    if ((IO8(0x3cf0e) & 0xf) == 0) {
      if ((((IO8(0x3f287) & 4) != 0) && ((BITS8(0x3ce09).b7 == 0))) &&
         ((uint)IO8(0x3cc6e) != uVar1 + 1)) {
        if ((IO8(0x3cb80) & 1) == 0) {
          if ((((BITS8(0x3ce08).b7 != 0)) && (uVar1 != 4)) || (IO8(0x3ce2f) != '\0')) {
            param_1 = 1;
          }
        }
        else if (((*(byte *)(uVar1 + 0x3cbb8) & 0x20) != 0) || (IO8(0x3f48a) < IO16(0x3cf2c))) {
          param_1 = 1;
        }
      }
    }
    else if (((IO8(0x3f287) & 8) != 0) &&
            (((IO8(0x3cf0c) != uVar1 && (IO8(0x3cf0d) != uVar1)) ||
             (((uint)IO8(0x3cc6e) != uVar1 + 1 &&
              (((IO8(0x3cb80) & 1) != 0 || (IO8(0x3ce2f) != '\0')))))))) {
      param_1 = 1;
    }
  }
  return param_1;
}


/* @k10d copy_entry_from_indexed_table @ 0x000cf78e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a 6-byte record from a source table at param_1 to a destination table at a
 *   computed index if a bit is set.
 * summary:
 *   The function validates that param_1 is between 10 and 15 and that DAT_0003cf0d is
 *   greater than 0x10. It calculates a destination index based on param_1 and checks if a
 *   specific bit in _DAT_0003cfa4 is set and present in _DAT_0003cf00. If the condition is
 *   met, it copies two 16-bit ae_values and two 8-bit ae_values from the source table (base
 *   0x3cf30/0x3cf6c/0x3cf21/0x3f238) to the destination table (base
 *   0x3cf30/0x3cf6c/0x3cf21/0x3f249). If the bit is not set but DAT_0003cf0d matches the
 *   destination index, it clears the bit in _DAT_0003cfa0.
 * @end */
int __attribute__((noinline, noipa)) sm_copy_entry_from_indexed_table(int param_1)

{
  undefined2 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  int iVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  if ((('\x10' < (signed char)IO8(0x3cf0d)) && (9 < param_1)) && (param_1 < 0x10)) {
    iVar4 = param_1 * 2;
    uVar1 = *(undefined2 *)(iVar4 + 0x3cf6c);
    uVar2 = IO8(0x3cf10 + param_1);
    uVar3 = *(undefined1 *)(param_1 + 0x3f238);
    uVar7 = 0xc000 >> (param_1 - 10U & 0x1e);
    uVar6 = IO32(0x3cfa4) & uVar7;
    uVar5 = (param_1 - 10U & 0xfe) >> 1;
    param_1 = uVar5 + 0x11;
    if ((IO32(0x3cf00) & uVar6) == uVar6) {
      *(undefined2 *)(param_1 * 2 + 0x3cf30) = *(undefined2 *)(iVar4 + 0x3cf30);
      *(undefined2 *)(param_1 * 2 + 0x3cf6c) = uVar1;
      *(undefined1 *)(uVar5 + 0x3cf21) = uVar2;
      *(undefined1 *)(uVar5 + 0x3f249) = uVar3;
    }
    else if ((uint)(int)IO8(0x3cf0d) == (uint)param_1) {
      IO32(0x3cfa0) = IO32(0x3cfa0) & IO32(0x3cf00) & (uVar7 ^ 0xffffffff);
    }
  }
  return param_1;
}


/* @k10d FUN_000cf824 @ 0x000cf824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_dispatch_params_and_update_timer(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uStack_30;
  uint uStack_24;
  int iStack_20;
  
  uVar2 = IO16(0x3cf2e);
  uVar6 = 0;
  if ((IO8(0x3cf0e) & 0xf) == 0) {
    if (IO16(0x3f482) == 0) {
      uVar7 = (uint)IO8(0x3f23c);
    }
    else {
      uVar7 = (uint)IO16(0x3f482);
    }
  }
  else {
    uVar7 = (uint)*(byte *)(IO8(0x3cf0c) + 0x3f238);
    if (*(byte *)(IO8(0x3cf0d) + 0x3f238) < uVar7) {
      uVar7 = (uint)*(byte *)(IO8(0x3cf0d) + 0x3f238);
    }
  }
  uStack_24 = 0x3ff - IO16(0x3c010);
  if ((BITS8(0x3ce62).b0 == 0)) {
    uVar4 = 0;
  }
  else {
    uVar4 = (uint)IO8(0x3f4b4);
  }
  uVar7 = uVar7 >> 1;
  iStack_20 = IO8(0x3f484) + uVar7 + uVar4;
  if ((BITS8(0x3cf0e).b5 == 0)) {
    uVar4 = 0x90;
  }
  else {
    uVar4 = 0xb0;
  }
  IO8(0x3cf0e) = IO8(0x3cf0e) & 0xdf | 0x10;
  IO16(0x3cf2e) = IO16(0x3cf2c) << 7;
  sm_update_timer_counter_and_flags(__frv_reg_unset(4));
  uStack_30 = 0xffffffff;
  do {
    uStack_24 = uStack_24 >> 1;
    dispatch_param_to_callees(0x3ff - (uStack_24 + iStack_20));
    sVar3 = IO16(0x3cfc8);
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x80) == 0) {
      return 0;
    }
    if ((BITS8(0x3cf0e).b5 != 0)) {
      return 0;
    }
    if (3 < uVar6) {
      return 0;
    }
    if ((BITS8(0x3ce06).b3 == 0)) {
      if ((IO8(0x3cf0e) & 0x80) != 0) {
        return 0;
      }
      if (((IO8(0x3cf0e) & 0x40) != 0) && (uVar6 != 0)) {
        return 0;
      }
      if (((BITS8(0x3ce06).b2 != 0)) && ((IO8(0x3f286) & 0xf) <= uVar6)) {
        return 0;
      }
      if ((((2 < uVar6) && ((BITS8(0x3ce01).b5 != 0))) && (IO8(0x3f2ac) != 0)) &&
         (((IO16(0x3cfc8) == 0 && ((BITS8(0x3ce04).b3 == 0))) && ((BITS8(0x3ce06).b4 == 0))))) {
        IO16(0x3cfc8) = (ushort)IO8(0x3f2ac);
        IO16(0x3cf2a) = IO16(0x3cf2a) + (ushort)IO8(0x3f2ac);
        IO8(0x3cf0e) = IO8(0x3cf0e) & 0xcf;
        IO16(0x3cf2e) = uVar2;
        af_safox_read_3f250(uVar2);
        return 1;
      }
      if ((IO8(0x3f285) & 0xf) <= uVar6) {
        return 0;
      }
    }
    uVar6 = uVar6 + 1;
    uStack_30 = uStack_30 + 1;
    if (IO16(0x3cfc8) == 0) {
      IO16(0x3cfc8) = 0;
      uVar5 = uStack_30;
      if (IO8(0x3cfc7) == '\0') {
        uVar5 = uVar6;
      }
      sm_update_timer_counter_and_flags(uVar5 | uVar4);
    }
    IO32(0x3cfa0) = IO32(0x3cfa0) & IO32(0x3cf00);
    uVar7 = uVar7 >> 1;
    iStack_20 = IO8(0x3f484) + uVar7 + iStack_20;
    IO16(0x3cfc8) = sVar3;
  } while( true );
}


/* @k10d update_indexed_counter_state @ 0x000cf9ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a running counter and state flags based on a table lookup indexed by a global
 *   variable.
 * summary:
 *   The function reads an index from DAT_0003cc6e and, if non-zero, fetches a 16-bit value
 *   from a table at 0x3cf30. It adjusts a running total in _DAT_0003ce34 and decrements
 *   _DAT_0003ce18 by the high byte of the fetched value. It also conditionally sets bits in
 *   DAT_0003ce05 and DAT_0003ce08 based on various flag checks in other globals. No MMIO or
 *   external device calls are made.
 * @end */
void __attribute__((noinline, noipa)) sm_update_indexed_counter_state(void)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = (uint)IO8(0x3cc6e);
  if (IO8(0x3cc6e) != 0) {
    IO8(0x3cf0f) = (&DAT_0003cf0f)[uVar2];
    iVar3 = (uVar2 - 1) * 2;
    IO16(0x3cf2e) = *(ushort *)(iVar3 + 0x3cf30);
    if ((BITS8(0x3c128).b6 == 0)) {
      IO16(0x3ce1c) = (ushort)((uint)IO16(0x3ce1c) + (uint)*(ushort *)(iVar3 + 0x3cf6c) >> 1);
    }
    else {
      IO16(0x3ce1c) = *(short *)(iVar3 + 0x3cf6c) - 1;
      if ((short)IO16(0x3ce1c) < 0) {
        IO16(0x3ce1c) = 0;
      }
    }
    IO16(0x3ce78) = IO16(0x3cf2c);
    uVar1 = IO16(0x3cf2e) >> 8;
    uVar2 = (uint)uVar1;
    if (((((IO8(0x3f4aa) & 0xf0) <= uVar2) || ((BITS8(0x3cbd4).b1 != 0))) ||
        ((BITS8(0x3cb80).b3 == 0))) ||
       (((BITS8(0x3ce07).b3 != 0) || (((BITS8(0x3f282).b4 == 0) && ((BITS8(0x3c101).b3 != 0))))))) {
      BITS8(0x3ce05).b6 = 1;
    }
    IO16(0x3ce34) = IO16(0x3ce34) + uVar1;
    IO16(0x3ce18) = IO16(0x3ce18) - uVar1;
  }
  if (((BITS8(0x3f284).b6 != 0)) && ((BITS8(0x3ce01).b0 == 0))) {
    if ((uVar2 == 0) ||
       (((((BITS8(0x3ce00).b6 == 0) || (1 < (IO8(0x3cf0f) & 0xf))) || ((BITS8(0x3ce06).b4 != 0))
         ) || ((BITS8(0x3ce01).b6 != 0))))) {
      BITS8(0x3ce08).b5 = 0;
    }
    else if ((((uint)IO16(0x3f2a8) <= (uint)((int)(uint)IO16(0x3cf2e) >> 6)) &&
             ((BITS8(0x3cb80).b3 != 0))) && ((IO8(0x3cf0f) & 0xf) == 0)) {
      BITS8(0x3ce08).b5 = 1;
    }
  }
  return;
}


/* @k10d configure_parameter_blocks @ 0x000cfb04
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Sets up a series of parameter blocks by calling helper functions with calculated
 *   offsets and constants.
 * summary:
 *   The function clears bits in DAT_000000d1 and DAT_000000f6, then branches based on the
 *   return value of poll_flag_and_return_bits and the 0x80 bit of DAT_0003ce09. It
 *   repeatedly calls dispatch_mode_transition_000cfe18 or build_structured_message_buffer
 *   with varying parameters to initialize structures, using ae_values from globals like
 *   DAT_0003f274. Finally, it restores the cleared bits and returns a stack value.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_configure_parameter_blocks(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  int iVar4;
  int *piVar5;
  /* stock frame offsets 0x20..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int auStack_20[1];
    undefined4 uStack_1c;
  } frame_;
  piVar5 = frame_.auStack_20;
  frame_.uStack_1c = 0xe;
  sm_check_two_flag_conditions();
  if (IO16(0x3ce7c) != 0) {
    do {
    } while (IO16(0x3ce7c) < 0xb);
    if (0x27 < IO16(0x3ce7c)) {
      do {
        if (IO16(0x3ce7c) == 0) break;
      } while (IO16(0x3ce7c) < 0x65);
    }
  }
  __set_il(0x14);
  BITS8(0xd1).b0 = 0;
  BITS8(0xf6).b7 = 0;
  iVar2 = poll_flag_and_return_bits();
  if (iVar2 == 0) {
    if ((BITS8(0x3ce09).b7 == 0)) {
      IO32(0x3cfcc) = 0x3ec02;
      iVar2 = (0x26 - (uint)IO8(0x3f274)) * 2;
      *piVar5 = iVar2 + 0x3d0e8;
      sm_dispatch_mode_transition(2,0x1c9,0,iVar2 + 0x3d000,*piVar5);
      IO32(0x3cfcc) = 0x3ecea;
      iVar2 = (0x26 - (uint)IO8(0x3f276)) * 2;
      *piVar5 = iVar2 + 0x3d2b8;
      sm_dispatch_mode_transition(0,0x1d1,0,iVar2 + 0x3d1d0,*piVar5);
      IO32(0x3cfcc) = 0x3edd2;
      iVar2 = (0x26 - (uint)IO8(0x3f274)) * 2;
      *piVar5 = iVar2 + 0x3d488;
      sm_dispatch_mode_transition(1,0x1d9,0,iVar2 + 0x3d3a0,*piVar5);
      *piVar5 = 0x3dbe0;
      sm_dispatch_mode_transition(3,0x790,0x660,0x3db30,*piVar5);
      IO32(0x3cfcc) = 0x3eeba;
      iVar2 = (0x2c - (uint)IO8(0x3f279)) * 2;
      *piVar5 = iVar2 + 0x3d620;
      sm_dispatch_mode_transition(4,0x660,0x550,iVar2 + 0x3d570,*piVar5);
      IO32(0x3cfcc) = 0x3ef6a;
      iVar2 = (0x2c - (uint)IO8(0x3f27b)) * 2;
      *piVar5 = iVar2 + 0x3d780;
      sm_dispatch_mode_transition(5,0x550,0x440,iVar2 + 0x3d6d0,*piVar5);
      IO32(0x3cfcc) = 0x3f01a;
      iVar2 = (0x2c - (uint)IO8(0x3f279)) * 2;
      *piVar5 = iVar2 + 0x3d8e0;
      sm_dispatch_mode_transition(6,0x440,0x330,iVar2 + 0x3d830,*piVar5);
      *piVar5 = 0x3dd40;
      sm_dispatch_mode_transition(7,0x330,0x220,0x3dc90,*piVar5);
      IO32(0x3cfcc) = 0x3f0ca;
      *piVar5 = 0x3d9f8;
      sm_dispatch_mode_transition(8,0x220,0x110,0x3d990,*piVar5);
      IO32(0x3cfcc) = 0x3f132;
      *piVar5 = 0x3dac8;
      sm_dispatch_mode_transition(9,0x110,0,0x3da60,*piVar5);
    }
    else {
      iVar2 = 4;
      iVar4 = 2;
      do {
        compute_indexed_status_word(iVar2);
        compute_indexed_status_word(iVar2 + 1);
        compute_indexed_status_word(iVar2 + 2);
        iVar2 = iVar2 + 3;
        iVar4 = iVar4 + -1;
      } while (0 < iVar4);
      IO8(0x77) = 0;
      IO16(0x74) = (ushort)IO8(0x3f492);
      IO8(0x73) = 0xb2;
      IO8(0x72) = 0x13;
      IO8(0x70) = 0;
      IO8(0x77) = 2;
      uVar3 = build_structured_message_buffer(2,0x1cb,(uint16_t *)0x3d000);
      uVar3 = build_structured_message_buffer(0,0x1d3,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(1,0x1db,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(3,0x129,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(4,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(5,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(6,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(7,0x110,(uint16_t *)uVar3);
      uVar3 = build_structured_message_buffer(8,0x110,(uint16_t *)uVar3);
      build_structured_message_buffer(9,0x119,(uint16_t *)uVar3);
    }
    frame_.uStack_1c = 0xc;
  }
  __set_il(0x15);
  BITS8(0xd1).b0 = 1;
  bVar1 = IO8(0xf6);
  IO8(0xf6) = bVar1 | 0x80;
  return frame_.uStack_1c;
}


/* @k10d dispatch_mode_transition_000cfe18 @ 0x000cfe18
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Performs a state transition based on a mode index, calling different helper functions
 *   and updating a status flag.
 * summary:
 *   The function branches on param_1 (likely a mode or state ID). It sets bit 0 of
 *   DAT_0003ce7e for modes 4-6. It checks a bitmask at DAT_000fb020 to decide between two
 *   paths: one calling zero_fill_two_byte_array and clear_two_flag_bits_on_small_param, and
 *   another calling FUN_000cffd2, accumulate_four_sample_values, and
 *   generate_tone_ramp_values. It clears bit 0 of DAT_0003ce7e at the end of both paths.
 *   The specific hardware or subsystem context is not clear from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_mode_transition(int param_1,int param_2,int param_3,uint32_t param_4,uint32_t param_5)

{
  ushort uVar1;
  short sVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar5 = (uint)*(byte *)(param_1 + 0x3f288);
  uVar3 = param_2 - (uint)*(byte *)(param_1 + 0x3f292);
  uVar7 = uVar3 - (*(byte *)(param_1 + 0x3f29c) + uVar5);
  if (param_1 < 3) {
    uVar6 = 0x1b2;
    uVar4 = uVar7;
  }
  else {
    uVar6 = param_3 + 0x108;
    uVar4 = param_3 + 0x80;
    if (param_1 != 9) {
      param_3 = param_3 + 7;
    }
  }
  if ((3 < param_1) && (param_1 < 7)) {
    BITS8(0x3ce7e).b0 = 1;
  }
  if ((*(const uint *)(0xfb020 + param_1 * 4) & IO32(0x3cfa4)) == 0) {
    sm_zero_fill_two_byte_array((int)(uVar5),(uint16_t *)(param_4));
    sm_zero_fill_two_byte_array((int)(uVar5),(uint16_t *)(param_5));
    if (2 < param_1) {
      sm_clear_two_flag_bits_on_small_param(0,uVar4);
      sVar2 = IO16(0x4a);
      while ((short)param_3 < sVar2) {
        sVar2 = IO16(0x4a);
      }
    }
    BITS8(0x3ce7e).b0 = 0;
  }
  else {
    sm_compute_status_word_and_halt_on_bit3(param_1, __frv_reg_unset(5));
    uVar1 = IO16(0x4a);
    while (uVar6 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    accumulate_four_sample_values((ushort *)(param_4));
    uVar1 = IO16(0x4a);
    while (uVar3 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    generate_tone_ramp_values((uint)(uVar5),(ushort *)(param_4));
    sm_clear_two_flag_bits_on_small_param(0,uVar4);
    BITS8(0x3ce7e).b0 = 0;
    if (2 < param_1) {
      uVar1 = IO16(0x4a);
      while (uVar4 <= uVar1) {
        uVar1 = IO16(0x4a);
      }
      accumulate_four_sample_values((ushort *)(param_5));
    }
    uVar1 = IO16(0x4a);
    while (uVar7 <= uVar1) {
      uVar1 = IO16(0x4a);
    }
    IO32(0x3cfcc) = IO32(0x3cfcc) + uVar5;
    generate_tone_ramp_values((uint)(uVar5),(ushort *)(param_5));
    sm_clear_two_flag_bits_on_small_param(8,param_3);
    sVar2 = IO16(0x4a);
    while ((short)param_3 < sVar2) {
      sVar2 = IO16(0x4a);
    }
  }
  return;
}


/* @k10d clear_two_flag_bits_on_small_param @ 0x000cff88
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Clears bit 0 of DAT_000000d1 and bit 7 of DAT_000000f6 when param_1 is less than 8.
 * summary:
 *   Gated by param_1 < 8, the function spins in a do-while loop comparing a masked sum of
 *   DAT_0003f481 and param_2 against _DAT_0000004a, then calls
 *   check_two_flag_conditions_000cc6f0. It then clears bit 0 of DAT_000000d1 (mask 0xfe)
 *   and bit 7 of DAT_000000f6 (mask 0x7f). The roles of the DAT globals and the wait
 *   condition are not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_two_flag_bits_on_small_param(int param_1,int param_2)

{
  ushort uVar1;
  byte bVar2;
  
  if (param_1 < 8) {
    __set_il(0x15);
    uVar1 = IO16(0x4a);
    if ((ushort)((ushort)IO8(0x3f481) + param_2) <= uVar1) {
      do {
        uVar1 = IO16(0x4a);
      } while ((ushort)((ushort)IO8(0x3f481) + param_2) <= uVar1);
    }
    sm_check_two_flag_conditions();
    __set_il(0x14);
    BITS8(0xd1).b0 = 0;
    bVar2 = IO8(0xf6);
    IO8(0xf6) = bVar2 & 0x7f;
  }
  return;
}


/* @k10d FUN_000cffd2 @ 0x000cffd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_compute_status_word_and_halt_on_bit3(int param_1, uint16_t param_2)

{
  byte bVar1;
  
  compute_indexed_status_word(param_1);
  if (param_1 < 4) {
    IO16(0x7a) = 0x8223;
    IO16(0x78) = 0x1004;
    BITS8(0x79).b7 = 0;
    clear_bit3_and_halt(*(undefined2 *)(param_1 * 2 + 0x3cfb0));
    IO16(0x48) = param_2 + -1;
    IO16(0x4e) = 0xd03;
    BITS8(0x79).b7 = 0;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
  }
  else {
    clear_bit3_and_halt(*(undefined2 *)(param_1 * 2 + 0x3cfb0));
  }
  return;
}

