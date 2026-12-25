/* shutter_mirror_ops_1.c - Companion Shutter/Mirror Part 1 (0xcb060..0xcbf1c)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d reset_state_and_call_helpers @ 0x000cb060
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally clears specific bits in global flags and zeros several variables before
 *   invoking four helper functions.
 * summary:
 *   The function checks bit 0 of DAT_0003c022; if clear, it masks DAT_0003c58b and
 *   DAT_0003c4d2 and zeros DAT_0003c041. It then calls ae_compute_flagged_offset_values,
 *   copies DAT_0003c043/44 to DAT_0003c070/71, zeros DAT_0003c498/99, and finally calls
 *   clamp_two_byte_counters, update_status_flags_000f41ac, and
 *   ae_clear_flag_if_conditions_met. The specific roles of the globals and callees are
 *   unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_reset_state_and_call_helpers(void)

{
  if ((BITS8(0x3c022).b0 == 0)) {
    BITS8(0x3c58b).b0 = 0;
    BITS8(0x3c4d2).b7 = 0;
    IO8(0x3c041) = 0;
  }
  ae_compute_flagged_offset_values();
  IO8(0x3c070) = IO8(0x3c043);
  IO8(0x3c071) = IO8(0x3c044);
  IO8(0x3c498) = 0;
  IO8(0x3c499) = 0;
  clamp_two_byte_counters();
  update_status_flags_1();
  ae_clear_flag_if_conditions_met();
  return;
}

/* @k10d process_state_flags_and_dispatch_000cb0c6 @ 0x000cb0c6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Copies a 16-byte constant block and branches on multiple flag bits to call various
 *   handler functions.
 * summary:
 *   The function first copies 16 bytes from DAT_0003c4b0 to address 0x3c4c0. It then
 *   evaluates a complex set of conditions based on flags in DAT_0003c396, DAT_0003c41d,
 *   DAT_0003c491, DAT_0003c066, DAT_0003c030, DAT_0003c02f, and DAT_0003c000. Depending on
 *   these flags, it calls one of several functions (update_status_byte_flags_1,
 *   dispatch_state_machine_000cb1a0, dispatch_nibble_table_entries) and often calls
 *   compare_four_byte_blocks. It also modifies bits in DAT_0003c4bf and DAT_0003c4da.
 * @end */
void __attribute__((noinline, noipa)) sm_process_state_flags_and_dispatch(void)

{
  int iVar1;
  int iVar2;
  
  iVar1 = 0;
  iVar2 = 4;
  do {
    *(undefined1 *)(iVar1 + 0x3c4c0) = (&DAT_0003c4b0)[iVar1];
    *(undefined1 *)(iVar1 + 0x3c4c1) = (&DAT_0003c4b1)[iVar1];
    *(undefined1 *)(iVar1 + 0x3c4c2) = (&DAT_0003c4b2)[iVar1];
    *(undefined1 *)(iVar1 + 0x3c4c3) = (&DAT_0003c4b3)[iVar1];
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + -1;
  } while (0 < iVar2);
  if (((BITS8(0x3c396).b2 == 0)) &&
     (((BITS8(0x3c41d).b1 == 0) || (iVar1 = dispatch_mode_transition(), iVar1 != 1)))) {
    clear_state_flags_and_set_bit();
    if ((BITS8(0x3c491).b0 == 0)) {
      if (((IO8(0x3c066) & 1) == 0) || ((IO8(0x3c066) & 0x10) != 0)) {
        if (((BITS8(0x3c030).b2 == 0)) && (((BITS8(0x3c02f).b0 != 0) && ((BITS8(0x3c000).b3 != 0))))) {
          update_status_byte_flags_1();
        }
        else {
          BITS8(0x3c4bf).b3 = 0;
          IO8(0x3c4da) = IO8(0x3c4da) & 0x7f;
        }
      }
      else if ((IO8(0x3c396) & 8) == 0) {
        sm_dispatch_state_machine();
      }
      else {
        IO8(0x3c4da) = IO8(0x3c4da) & 0x7f;
      }
      sm_compare_four_byte_blocks();
    }
    else {
      dispatch_nibble_table_entries();
      sm_compare_four_byte_blocks();
      afs_dispatch_mode_transition_3(1,0);
    }
  }
  return;
}

/* @k10d dispatch_state_machine_000cb1a0 @ 0x000cb1a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a complex set of status flags to select and execute one of several state
 *   transition routines.
 * summary:
 *   The function reads multiple global status bytes (DAT_0003c390-0003c394,
 *   DAT_0003c4d0-0003c4d6) to determine the current system state. Based on these
 *   conditions, it calls one of several unverified subroutines (e.g., split_and_or_bytes_to_globals,
 *   select_and_apply_nibble_params) and updates specific flag bits in DAT_0003c4d6 and
 *   DAT_0003c028. It acts as a central dispatcher for state changes, likely related to
 *   camera mode or exposure logic given the complexity of the conditions.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_state_machine(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c1eb).b1 != 0)) {
    IO8(0x3c028) = IO8(0x3c028) & 0xfb | 3;
  }
  update_status_byte_flags_1();
  if (((BITS8(0x3c02f).b0 != 0)) && ((IO8(0x3c393) & 8) == 0)) {
    return;
  }
  if (IO8(0x3c392) == '\x01') {
    read_ram_and_or_to_globals();
    return;
  }
  if (IO8(0x3c392) == '\x04') {
    clear_flag_and_call_two_routines();
    return;
  }
  if ((IO8(0x3c4d6) & 8) != 0) {
    read_ram_and_modulo_or_to_globals();
    return;
  }
  if (IO8(0x3c390) == '\x03') {
    return;
  }
  if ((IO8(0x3c390) == '\x04') && ((IO8(0x3c393) & 0x10) != 0)) {
    return;
  }
  if ((IO8(0x3c390) == '\x02') &&
     (((IO8(0x3c394) & 0xf) >> 2 == 1 || ((IO8(0x3c394) & 0xf) >> 2 == 2)))) {
    set_bit4_in_dat_0003c4bb();
    return;
  }
  if ((BITS8(0x3c394).b1 == 0)) {
    if ((BITS8(0x3c4d0).b0 == 0)) {
      if ((IO8(0x3c4db) & 0x80) == 0) {
        if (((((IO8(0x3c393) & 0x10) == 0) && ((BITS8(0x3c1eb).b1 == 0))) &&
            ((IO8(0x3c4d6) & 0x10) != 0)) && ((BITS8(0x3c391).b0 == 0))) {
          if ((BITS8(0x3c4d4).b6 == 0)) {
            if ((BITS8(0x3c035).b4 == 0)) {
              if (((IO8(0x3c440) == '\x06') || (IO8(0x3c440) == '\a')) ||
                 ((IO8(0x3c4db) & 0x20) != 0)) {
                split_and_or_bytes_to_globals();
              }
              else {
                select_and_apply_nibble_params();
              }
              set_flag_by_mode_index();
              set_status_flags_by_mode();
              clear_flag_bits_and_call_two_routines();
              set_bit_7_of_0x3c4bd();
            }
            else if ((BITS8(0x3c4df).b5 == 0)) {
              if (((BITS8(0x3c000).b7 == 0)) && ((BITS8(0x3c4de).b5 == 0))) {
                BITS8(0x3c4bd).b6 = 1;
                set_state_flag_0x40();
                select_and_apply_nibble_pattern();
                compute_and_apply_state_params();
              }
              else {
                update_mode_dependent_flags();
                set_state_flag_0x40();
                select_and_apply_nibble_pattern();
                compute_and_apply_state_params();
                if ((IO8(0x3c440) == '\x06') ||
                   ((IO8(0x3c440) == '\a' || ((IO8(0x3c4db) & 0x20) != 0)))) {
                  if (((BITS8(0x3c022).b5 == 0)) &&
                     (((BITS8(0x3c030).b0 != 0) || (IO8(0x3c3af) != '\x01')))) {
                    select_and_apply_nibble_params();
                  }
                  else {
                    split_and_or_bytes_to_globals();
                  }
                }
                else {
                  split_and_or_bytes_to_globals();
                }
                clear_flag_bits_and_call_two_routines();
                set_bit_7_of_0x3c4bd();
                 update_status_flag_bits_1();
              }
            }
            else {
              update_mode_flags_and_params();
            }
          }
          else {
            compute_and_apply_state_params();
            split_and_or_bytes_to_globals();
          }
          IO8(0x3c4d6) = IO8(0x3c4d6) | 2;
        }
        else {
          if ((BITS8(0x3c4d4).b6 == 0)) {
            if (((IO8(0x3c4d6) & 0x10) == 0) || ((BITS8(0x3c391).b0 != 0))) {
              if (((BITS8(0x3c391).b0 != 0)) && ((IO8(0x3c393) & 8) != 0)) {
                if ((BITS8(0x3c030).b2 != 0)) {
                  BITS8(0x3c028).b1 = 1;
                }
                if ((IO8(0x3c393) & 8) != 0) {
                  BITS8(0x3c4d0).b1 = 1;
                }
                split_and_or_bytes_to_globals();
              }
            }
            else {
              update_mode_dependent_flags();
              set_state_flag_0x40();
              select_and_apply_nibble_pattern();
              compute_and_apply_state_params();
              if (((IO8(0x3c440) == '\x06') || (IO8(0x3c440) == '\a')) ||
                 ((IO8(0x3c4db) & 0x20) != 0)) {
                if ((BITS8(0x3c1eb).b1 == 0)) {
                  if (((BITS8(0x3c022).b5 == 0)) &&
                     (((BITS8(0x3c030).b0 != 0) || (IO8(0x3c3af) != '\x01')))) {
                    select_and_apply_nibble_params();
                  }
                  else {
                    split_and_or_bytes_to_globals();
                  }
                }
                else {
                  select_and_apply_nibble_params();
                }
              }
              else {
                split_and_or_bytes_to_globals();
              }
              clear_flag_bits_and_call_two_routines();
              set_bit_7_of_0x3c4bd();
               update_status_flag_bits_1();
            }
          }
          else {
            compute_and_apply_state_params();
            split_and_or_bytes_to_globals();
          }
          IO8(0x3c4d6) = IO8(0x3c4d6) | 2;
        }
      }
      else {
        read_ram_byte_and_or_to_globals();
      }
    }
    else {
      split_and_or_bytes_to_globals();
      bVar1 = IO8(0x3c4b9);
      if (((IO8(0x3c4db) & 1) != 0) && (bVar1 = IO8(0x3c4b9) | 0x40, (BITS8(0x3c028).b1 == 0))) {
        bVar1 = IO8(0x3c4b9) & 0xbf;
      }
      IO8(0x3c4b9) = bVar1;
      IO8(0x3c4d6) = IO8(0x3c4d6) | 2;
    }
    IO8(0x3c4a6) = IO8(0x3c4a6) + '\x01';
    return;
  }
  return;
}

/* @k10d update_status_flag_bits_000cb4c6 @ 0x000cb4c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates specific bits in DAT_0003c4d0 and DAT_0003c4db based on conditions from
 *   DAT_0003c393 and other globals.
 * summary:
 *   The function clears the lower two bits of DAT_0003c4d0. It then conditionally sets bit
 *   1 (value 2) of DAT_0003c4d0 based on combinations of DAT_0003c39b, DAT_0003c393, and
 *   _DAT_0003c398. It also conditionally sets bit 0 (value 1) of DAT_0003c4d0 and modifies
 *   bit 0 of DAT_0003c4db based on bits in DAT_0003c393, DAT_0003c395, DAT_0003c036, and
 *   DAT_0003c4d3. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flag_bits(void)

{
  IO8(0x3c4d0) = IO8(0x3c4d0) & 0xfc;
  if ((((IO8(0x3c39b) == '\0') && ((BITS8(0x3c393).b5 != 0))) && (IO16(0x3c398) != 0)) ||
      ((BITS8(0x3c393).b3 != 0))) {
    BITS8(0x3c4d0).b1 = 1;
  }
  if (((BITS8(0x3c393).b1 == 0)) || ((BITS8(0x3c395).b2 == 0))) {
    if (((BITS8(0x3c393).b3 != 0)) && ((BITS8(0x3c036).b7 == 0))) {
      BITS8(0x3c4d0).b0 = 1;
      BITS8(0x3c4db).b0 = 0;
    }
  }
  else if (((BITS8(0x3c393).b2 != 0)) && ((BITS8(0x3c4d3).b3 == 0))) {
    BITS8(0x3c4d0).b0 = 1;
    BITS8(0x3c4db).b0 = 1;
  }
  return;
}

/* @k10d clear_flag_bits_if_condition_met_000cb528 @ 0x000cb528
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears specific bits in two global variables if a combined condition is true.
 * summary:
 *   Checks if bit 0 of DAT_0003c491 or bit 3 of DAT_0003c4d6 is set, and bit 2 of
 *   DAT_0003c000 is clear. If true, it clears bit 0 of DAT_0003c491 and bit 3 of
 *   DAT_0003c4d6. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flag_bits_if_condition_met(void)

{
  if ((((BITS8(0x3c491).b0 != 0)) || ((BITS8(0x3c4d6).b3 != 0))) && ((BITS8(0x3c000).b2 == 0))) {
    IO8(0x3c491) = 0;
    BITS8(0x3c4d6).b3 = 0;
  }
  return;
}

/* @k10d compare_four_byte_blocks @ 0x000cb54e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Compares four 4-byte blocks at 0x3c4c0 against reference data at 0x3c4b0 and sets
 *   mismatch bits in 0x3c4d8.
 * summary:
 *   The function iterates over four 4-byte chunks, comparing each byte at 0x3c4c0+i against
 *   the corresponding byte in a reference table at 0x3c4b0+i. For each mismatched byte, it
 *   sets the corresponding bit in the global variable _DAT_0003c4d8. The bit position is
 *   determined by the byte offset within the 4-byte block (0-3) and the block index (0-3),
 *   resulting in a 16-bit mask where each bit represents a specific byte comparison result.
 *   No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_compare_four_byte_blocks(void)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 1;
  IO16(0x3c4d8) = 0;
  iVar3 = 0;
  iVar1 = 4;
  do {
    if (*(signed char *)(iVar3 + 0x3c4c0) != (&DAT_0003c4b0)[iVar3]) {
      IO16(0x3c4d8) = IO16(0x3c4d8) | (ushort)uVar2;
    }
    if (*(signed char *)(iVar3 + 0x3c4c1) != (&DAT_0003c4b1)[iVar3]) {
      IO16(0x3c4d8) = IO16(0x3c4d8) | (ushort)(uVar2 << 1);
    }
    if (*(signed char *)(iVar3 + 0x3c4c2) != (&DAT_0003c4b2)[iVar3]) {
      IO16(0x3c4d8) = IO16(0x3c4d8) | (ushort)(uVar2 << 2);
    }
    if (*(signed char *)(iVar3 + 0x3c4c3) != (&DAT_0003c4b3)[iVar3]) {
      IO16(0x3c4d8) = IO16(0x3c4d8) | (ushort)(uVar2 << 3);
    }
    uVar2 = (uVar2 & 0xfff) << 4;
    iVar3 = iVar3 + 4;
    iVar1 = iVar1 + -1;
  } while (0 < iVar1);
  return;
}

/* @k10d run_event_dispatch_loop @ 0x000cb5de
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Sets a flag, calls initialization routines, then loops calling an event handler until a
 *   termination bit is set.
 * summary:
 *   The function sets bit 0 of DAT_0003c1ec and calls five unnamed initialization/setup
 *   functions. It then enters a do-while loop that calls FUN_000ccb24, checks a condition
 *   via poll_status_and_clear_flags, and conditionally calls one of two handlers
 *   (dispatch_state_transition_000cb9f0 or dispatch_state_machine_000cb842) based on bit 6
 *   of DAT_0003ce00. The loop continues while bit 0 of DAT_0003ce08 is clear, and finally
 *   calls set_two_globals_to_constants before returning. No verified callee names are
 *   available to confirm the specific subsystem.
 * @end */
void __attribute__((noinline, noipa)) sm_run_event_dispatch_loop(void)

{
  int iVar1;
  
  BITS8(0x3c1ec).b0 = 1;
  rotate_and_average_four_values();
  rotate_and_average_three_values();
  sm_clear_flags_and_dispatch_status();
  sm_process_state_transition_flags();
  sm_compute_clamped_level_and_scaled_byte();
  do {
    sm_compute_index_with_offset();
    iVar1 = poll_status_and_clear_flags(IO8(0x3ce10));
    if (iVar1 == 0) {
      if ((BITS8(0x3ce00).b6 == 0)) {
        sm_dispatch_state_transition_1();
      }
      else {
        sm_dispatch_state_machine_1();
      }
      sm_update_status_flags_1(0);
    }
  } while ((BITS8(0x3ce08).b0 == 0));
  sm_set_two_globals_to_constants();
  return;
}

/* @k10d FUN_000cb63e @ 0x000cb63e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flags_and_dispatch_status(void)

{
  undefined4 uVar1;
  int iVar2;
  
  if ((((BITS8(0x3c021).b0 != 0)) && (IO8(0x3c3b3) == '\x01')) && ((BITS8(0x3c030).b3 == 0))) {
    BITS8(0x3c021).b0 = 0;
  }
  BITS8(0x3ce08).b0 = 0;
  if ((IO8(0x3f282) & 3) != 0) {
    IO8(0x48c) = (IO8(0x3f282) & 3) << 1 | 0x40;
  }
  sm_update_status_flags_and_dispatch();
  uVar1 = 0;
  if ((((IO8(0x3ce01) & 1) != 0) && ((BITS8(0x3ce05).b0 == 0))) &&
     ((uVar1 = 1, (IO8(0x3ce08) & 8) != 0 && ((IO8(0x3ce08) & 0x10) == 0)))) {
    uVar1 = 2;
  }
  IO8(0x3ce16) = sm_clear_and_set_status_flags(uVar1);
  if ((BITS8(0x3c18d).b7 == 0)) {
    BITS8(0x3ce09).b0 = 0;
  }
  else {
    BITS8(0x3ce09).b0 = 1;
  }
  if ((((IO8(0x3ce01) & 0x40) == 0) && (IO8(0x3ce01) = IO8(0x3ce01) & 0x7f, (BITS8(0x3ce00).b0 != 0))
      ) && ((((BITS8(0x3c021).b0 != 0) && ((BITS8(0x3c101).b4 != 0))) &&
            ((((BITS8(0x3c193).b0 != 0) && ((BITS8(0x3ce09).b0 != 0))) ||
             (iVar2 = check_four_flag_conditions(), iVar2 != 0)))))) {
    IO8(0x3ce01) = IO8(0x3ce01) | 0x80;
  }
  if (((BITS8(0x3c180).b3 == 0)) && ((BITS8(0x3c18d).b6 != 0))) {
    af_safox_set_3c180_b3(0);
  }
  if ((((BITS8(0x3c4dd).b1 != 0)) && (IO16(0x3c4a0) != 0xce76)) && (IO16(0x3c4a0) != 0xce77)) {
    IO16(0x3c4a0) = -0x3189;
  }
  sm_sync_two_state_variables();
  return;
}

/* @k10d clear_and_set_status_flags_000cb73c @ 0x000cb73c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Clears two bits in global status words, calls a series of initialization functions, and
 *   sets the corresponding bits back.
 * summary:
 *   The function clears bit 0 of DAT_000000d1 and bit 7 of DAT_000000f6. It calls
 *   lens_handler_0e016a with the lower 16 bits of param_1, then updates the lower 3 bits of
 *   DAT_0003ce00 using the return value of select_state_by_flags. If bit 0 of DAT_0003ce06
 *   is clear, it conditionally calls several functions (lens_read_bytes_if_enabled,
 *   dispatch_key_event, build_and_send_status_byte, check_and_update_byte_flag,
 *   conditional_copy_and_send_byte) based on param_1, followed by unconditional calls to
 *   lens_read_bytes_if_enabled, af_safox_write_3c117,
 *   af_safox_write_3cc70, and update_scroll_position_state. Finally, it sets
 *   bit 0 of DAT_000000d1 and bit 7 of DAT_000000f6, and returns the result of
 *   compute_and_store_offset_delta.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_clear_and_set_status_flags(int param_1)

{
  byte bVar2;
  undefined4 uVar1;
  
  __set_il(0x14);
  BITS8(0xd1).b0 = 0;
  BITS8(0xf6).b7 = 0;
  lens_dispatch_status_or_read_bytes((int)(short)param_1);
  bVar2 = sm_select_state_by_flags();
  IO8(0x3ce00) = IO8(0x3ce00) & 0xf8 | bVar2 & 7;
  if ((BITS8(0x3ce06).b0 == 0)) {
    if (param_1 != 1) {
      lens_read_bytes_if_enabled(0x6a,(volatile void *)&DAT_0003c12f,1);
      dispatch_key_event(0x78,(uint32_t)&DAT_0003c12f);
      build_and_send_status_byte();
      check_and_update_byte_flag();
      conditional_copy_and_send_byte();
    }
    lens_read_bytes_if_enabled(0x39,(volatile void *)&DAT_0003c115,4);
    af_safox_write_3c117();
    af_safox_write_3cc70();
    update_scroll_position_state();
  }
  uVar1 = sm_compute_and_store_offset_delta();
  __set_il(0x15);
  BITS8(0xd1).b0 = 1;
  bVar2 = IO8(0xf6);
  IO8(0xf6) = bVar2 | 0x80;
  __EI();
  return uVar1;
}

/* @k10d select_state_by_flags @ 0x000cb7f0
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Returns a small integer (1, 2, or 4) selected by a decision tree over two byte flags.
 * summary:
 *   Reads DAT_0003c127 and DAT_0003c126 and branches on their low bits to choose a return
 *   value of 1, 2, or 4. In two branches it calls compute_clamped_scaled_value before
 *   returning 1. The role of the returned codes and the meaning of the flag bytes are not
 *   determinable from the pseudocode alone.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_select_state_by_flags(void)

{
  undefined4 uVar1;
  
  uVar1 = 1;
  if ((BITS8(0x3c127).b0 == 0)) {
    if ((BITS8(0x3c127).b3 == 0)) {
      if (((IO8(0x3c127) & 2) == 0) && ((IO8(0x3c127) & 4) == 0)) {
        uVar1 = 4;
      }
      else if ((BITS8(0x3c126).b1 == 0)) {
        uVar1 = 2;
      }
      else {
        compute_clamped_scaled_value();
      }
    }
    else {
      compute_clamped_scaled_value();
    }
  }
  else if (IO8(0x3c3b5) == '\x01') {
    uVar1 = 2;
  }
  else {
    uVar1 = 4;
  }
  return uVar1;
}

/* @k10d dispatch_state_machine_000cb842 @ 0x000cb842
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Loops through a state machine, calling a handler for each state until a handler returns
 *   zero.
 * summary:
 *   Reads a state index from DAT_0003ce10, clamping it to 1 if it is >= 13. It enters a do-
 *   while loop where a switch statement dispatches to one of five unknown handler functions
 *   based on the current state value. The loop continues until the called handler returns
 *   0, at which point the function exits.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_state_machine_1(void)

{
  uint uVar1;
  
  if (IO8(0x3ce10) < 0xd) {
    uVar1 = (uint)IO8(0x3ce10);
  }
  else {
    uVar1 = 1;
  }
  do {
    switch(uVar1) {
    case 1:
      uVar1 = sm_dispatch_state_transition();
      break;
    case 2:
      uVar1 = sm_dispatch_transition_and_clear_fields();
      break;
    case 3:
      uVar1 = sm_clear_flag_and_dispatch();
      break;
    case 4:
    case 5:
    case 6:
    case 0xc:
      uVar1 = sm_dispatch_state_machine_2(__frv_reg_unset(4));
      break;
    default:
      uVar1 = sm_dispatch_state_change_request(__frv_reg_unset(4));
    }
  } while (uVar1 != 0);
  return;
}

/* @k10d dispatch_state_change_request @ 0x000cb886
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a state change request based on the input parameter and updates internal
 *   status flags.
 * summary:
 *   The function branches on param_1 to handle specific state transitions (ae_values 8, 9,
 *   0xa, 0xb). It modifies global status flags at DAT_0003ce06 and DAT_0003ce08, calls
 *   various initialization or update routines (e.g., compute_and_dispatch_adjusted_value,
 *   check_and_clear_state_flags_000ce88c), and finally calls
 *   poll_event_and_dispatch_000cbe84 to apply the state change, returning true if the
 *   operation succeeds (return value 0).
 * @end */
bool __attribute__((noinline, noipa)) sm_dispatch_state_change_request(int param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 1;
  if (param_1 == 10) {
    BITS8(0x3ce08).b5 = 0;
    BITS8(0x3ce01).b7 = 0;
    if ((BITS8(0x3ce06).b4 == 0)) {
      sm_compute_and_dispatch_adjusted_value();
      sm_process_transition_flags();
      IO8(0x3ce06) = IO8(0x3ce06) | 0x10;
      sm_set_flag_bits_in_dat_0003ce00();
    }
    sm_check_and_clear_state_flags();
  }
  else if (param_1 != 0xb) {
    if (param_1 == 8) {
      clear_state_flags_and_call_initializers();
      sm_clear_bit1_of_dat_0003ce01();
      clear_bit_and_dispatch_state();
    }
    else if (param_1 != 9) goto LAB_000cb936;
    IO8(0x3ce06) = IO8(0x3ce06) | 2;
    if ((((BITS8(0x3f283).b4 == 0)) && ((BITS8(0x3c127).b5 != 0))) &&
       ((BITS8(0x3c128).b7 == 0))) {
      lens_read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
      cc_wait_for_bit4_flag();
    }
    bVar1 = IO8(0xed);
    if ((bVar1 & 0x40) == 0) {
      sm_clear_and_set_status_flags(2);
      uVar3 = 0;
    }
    goto LAB_000cb936;
  }
  sm_update_ce06_status_flags(-1 < (int)((uint)IO8(0x3ce08) << 0x1b));
  IO8(0x3ce06) = IO8(0x3ce06) | 2;
  uVar3 = 2;
LAB_000cb936:
  iVar2 = sm_poll_event_and_dispatch(1,uVar3);
  return iVar2 == 0;
}

/* @k10d dispatch_state_transition_000cb94e @ 0x000cb94e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine based on flags in DAT_0003ce02-08 and calls handlers to
 *   advance the state.
 * summary:
 *   The function first checks two prerequisite functions (run_state_machine_loop,
 *   scan_key_matrix_for_active_key). If they pass, it branches on bit 0 of DAT_0003cb80. In
 *   the main branch, it inspects bits in DAT_0003ce02, DAT_0003ce05, and DAT_0003ce07 to
 *   select one of several handler functions (check_buffer_overflow_and_update_flags,
 *   process_flag_gated_state_update, dispatch_state_change_request, etc.). It modifies
 *   flags in DAT_0003ce02, DAT_0003ce06, and DAT_0003ce08 and returns the result of the
 *   last handler called.
 * @end */
int __attribute__((noinline, noipa)) sm_dispatch_state_transition(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = sm_run_state_machine_loop();
  if ((iVar1 == 0) && (iVar2 = scan_key_matrix_for_active_key(), iVar2 == 0)) {
    if ((BITS8(0x3cb80).b0 == 0)) {
      iVar2 = sm_update_state_machine_step();
    }
    else {
      iVar1 = sm_check_buffer_overflow_and_update_flags();
      if (iVar1 == 0) {
        BITS8(0x3ce02).b7 = 0;
        iVar2 = 3;
      }
      else if ((BITS8(0x3ce07).b3 == 0)) {
        process_flag_gated_state_update();
        if ((IO8(0x3ce05) & 1) == 0) {
          iVar2 = sm_process_state_machine_event();
          if (iVar2 == 0) {
            af_safox_write_3cc6a();
            IO16(0x3ce2c) = 0;
            iVar2 = sm_compute_state_offset_value();
          }
        }
        else {
          sm_process_transition_flags();
        }
      }
      else {
        iVar2 = sm_dispatch_state_change_request(1);
      }
      if ((IO8(0x3ce05) & 1) != 0) {
        BITS8(0x3ce08).b4 = 1;
        BITS8(0x3ce06).b7 = 0;
        iVar2 = af_safox_set_3ce02_b7();
      }
    }
  }
  return iVar2;
}

/* @k10d dispatch_state_transition_000cb9f0 @ 0x000cb9f0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a status flag and calls a state handler based on the result of a check
 *   function.
 * summary:
 *   The function checks bit 7 of DAT_0003ce00 and the return value of
 *   evaluate_state_flag_condition. If the condition is met, it calls
 *   poll_four_word_sequence. Otherwise, it calls run_state_machine_loop; if that returns 0,
 *   it calls update_status_flag_bits_000cba34 and check_and_clear_state_flags_000ce88c.
 *   Finally, if a local state variable is non-zero, it calls
 *   poll_event_and_dispatch_000cbe84 with that state.
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_state_transition_1(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 1;
  if (((BITS8(0x3ce00).b7 == 0)) || (iVar1 = sm_evaluate_state_flag_condition(), iVar1 != 0)) {
    sm_poll_four_word_sequence();
  }
  else {
    iVar2 = sm_run_state_machine_loop();
    if (iVar2 == 0) {
      sm_update_status_flag_bits_1();
      iVar2 = 2;
      sm_check_and_clear_state_flags();
    }
    else {
      iVar2 = 0;
    }
  }
  if (iVar2 != 0) {
    sm_poll_event_and_dispatch(1,iVar2);
  }
  return;
}

/* @k10d update_status_flag_bits_000cba34 @ 0x000cba34
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets specific bits in DAT_0003ce06 based on the return ae_values of helper functions and
 *   other flag states.
 * summary:
 *   The function checks a gate flag in DAT_0003cb80. If set, it calls
 *   af_safox_write_3cc6a and check_buffer_overflow_and_update_flags. If
 *   check_buffer_overflow_and_update_flags returns 0, it sets bit 7 (0x80) of DAT_0003ce06.
 *   It also checks bit 3 of DAT_0003ce07. Separately, if FUN_000cd58c is called and bits 1
 *   or 2 of DAT_0003c330 are set along with bit 0 of DAT_0003c021, it sets bit 4 (0x10) of
 *   DAT_0003ce06. The function appears to aggregate status conditions into a bitmask.
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flag_bits_1(void)

{
  bool bVar1;
  int iVar2;
  
  bVar1 = true;
  if ((BITS8(0x3cb80).b0 != 0)) {
    af_safox_write_3cc6a();
    iVar2 = sm_check_buffer_overflow_and_update_flags();
    if (iVar2 == 0) {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
      bVar1 = false;
    }
    else if ((BITS8(0x3ce07).b3 != 0)) {
      bVar1 = false;
    }
  }
  if ((bVar1) &&
     (((sm_process_transition_flags(), (IO8(0x3c330) & 2) != 0 || ((IO8(0x3c330) & 4) != 0)) &&
      ((BITS8(0x3c021).b0 != 0))))) {
    IO8(0x3ce06) = IO8(0x3ce06) | 0x10;
  }
  return;
}

/* @k10d FUN_000cba8c @ 0x000cba8c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_update_state_machine_step(void)

{
  undefined4 uVar1;
  
  process_byte_flag_and_dispatch();
  if ((BITS8(0x3ce04).b3 == 0)) {
    if ((BITS8(0x3cb80).b4 == 0)) {
      sm_extract_nibble_from_byte();
    }
    clear_flag_bit_and_counter();
    af_safox_write_3ce05();
    if ((BITS8(0x3ce01).b0 != 0)) {
      sm_clear_bit1_of_dat_0003ce01();
    }
    uVar1 = 10;
    if (((IO8(0x3ce00) & 0x20) == 0) && ((IO8(0x3ce06) & 0x40) == 0)) {
      if ((IO8(0x3ce00) & 0x10) == 0) {
        if ((IO8(0x3ce06) & 2) == 0) {
          uVar1 = 4;
        }
        else {
          uVar1 = sm_check_and_set_bit4_flag();
        }
      }
      else if (((IO8(0x3cf0e) & 0xf) == 0) && ((IO8(0x3ce07) & 2) == 0)) {
        IO8(0x3ce07) = IO8(0x3ce07) | 2;
        if ((IO8(0x3ce02) & 0x20) != 0) {
          IO8(0x3ce02) = IO8(0x3ce02) | 8;
        }
        uVar1 = 4;
      }
    }
  }
  else {
    uVar1 = sm_update_state_flags_and_return_code();
  }
  return uVar1;
}

/* @k10d FUN_000cbb18 @ 0x000cbb18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_clear_flag_and_dispatch(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0xb;
  sm_extract_nibble_from_byte();
  if ((IO8(0x3ce00) & 0x20) == 0) {
    iVar2 = sm_read_bits_4_to_6_of_dat_0003c037();
    if ((iVar2 == 0) && ((IO8(0x3ce06) & 0x40) == 0)) {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x40;
    }
    else {
      update_nibble_and_flag_state();
    }
    iVar2 = sm_read_bits_4_to_6_of_dat_0003c037();
    if (((iVar2 != 0) && (bVar1 = IO8(0x5), (bVar1 & 4) == 0)) || ((IO8(0x3ce06) & 0x10) == 0))
    {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
      cc_wait_for_bit2_of_dat_00000057();
    }
    sm_clear_flag_and_call_helpers_1();
    sm_compute_and_dispatch_adjusted_value();
    sm_check_and_clear_state_flags();
    uVar3 = 0;
    iVar2 = sm_poll_event_and_dispatch(3,1);
    if ((iVar2 == 0) || (((IO8(0x3ce00) & 0x40) == 0 && (IO8(0x3ce10) != '\x01')))) {
      while( true ) {
        if ((IO8(0x3ce00) & 0x40) == 0) {
          IO8(0x3ce10) = 2;
          return 0;
        }
        if (((IO8(0x3ce00) & 0x40) != 0) && ((IO8(0x3ce06) & 0x40) == 0)) break;
        iVar2 = sm_poll_event_and_dispatch(3,1);
        if (iVar2 != 0) {
          if ((IO8(0x3ce00) & 0x40) != 0) {
            return 0;
          }
          if (IO8(0x3ce10) == '\x01') {
            return 0;
          }
        }
      }
      if ((IO8(0x3ce06) & 0x20) == 0) {
        uVar3 = 1;
      }
      else {
        sm_set_flag_bits_in_dat_0003ce00();
        uVar3 = 0xb;
      }
    }
  }
  return uVar3;
}

/* @k10d process_state_machine_event @ 0x000cbbce
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine condition and updates status flags based on the result.
 * summary:
 *   The function calls xor_with_low_nibble_shifted with a value derived from DAT_0003ce02
 *   to determine a state. Depending on the return value (0, 3, or other), it modifies bits
 *   in DAT_0003ce02, DAT_0003ce06, and DAT_0003ce00, and calls various subroutines like
 *   FUN_000cd58c, check_and_set_bit4_flag, and clear_bit1_of_dat_0003ce01. It returns a
 *   status code (0, 3, or 10) indicating the outcome of the state transition.
 * @end */
int __attribute__((noinline, noipa)) sm_process_state_machine_event(void)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 10;
  process_byte_flag_and_dispatch();
  iVar1 = sm_xor_with_low_nibble_shifted(IO8(0x3ce02) & 3);
  if (iVar1 != 0) {
    if (iVar1 == 3) {
      IO8(0x3ce02) = IO8(0x3ce02) & 0xfc;
    }
    if ((IO8(0x3ce06) & 0x20) != 0) {
      IO8(0x3ce06) = IO8(0x3ce06) & 0xfd;
    }
    sm_process_transition_flags();
    iVar2 = 0;
    if (((IO8(0x3ce06) & 2) != 0) && ((IO8(0x3ce00) & 0x20) == 0)) {
      iVar1 = sm_extract_and_pass_nibble();
      if (iVar1 == 3) {
        if ((IO8(0x3ce00) & 8) == 0) {
          IO8(0x3ce11) = IO8(0x3ce11) + -1;
          if (IO8(0x3ce11) == '\0') {
            IO8(0x3ce00) = IO8(0x3ce00) | 8;
            iVar2 = sm_check_and_set_bit4_flag();
          }
          else {
            update_nibble_and_flag_state();
          }
        }
        else {
          iVar2 = 10;
        }
        if (iVar2 == 10) {
          IO8(0x3ce06) = IO8(0x3ce06) | 0x10;
          sm_clear_bit1_of_dat_0003ce01();
          IO8(0x3ce06) = IO8(0x3ce06) | 0x40;
          iVar2 = 3;
        }
      }
      else if ((iVar1 == 0) && ((BITS8(0x3ce05).b6 == 0))) {
        iVar2 = tick_state_machine();
      }
      sm_update_state_flags(iVar1);
    }
  }
  return iVar2;
}

/* @k10d dispatch_state_machine_000cbc8e @ 0x000cbc8e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Loops through a state machine, calling handlers based on the current state value until
 *   it reaches zero.
 * summary:
 *   The function implements a do-while loop that dispatches to various handler functions
 *   (check_and_set_flag_bit2_000cbd12, FUN_000cbd90, etc.) based on the value of param_1.
 *   It updates param_1 with the return value of the handler to determine the next state,
 *   continuing until the state becomes 0. It also performs specific side effects in certain
 *   states, such as setting bits in DAT_0003ce06 and storing ae_values in DAT_0003ce10.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_dispatch_state_machine_2(int param_1)

{
  undefined4 uVar1;
  
  do {
    switch(param_1) {
    case 4:
      sm_process_transition_flags();
      sm_reset_two_word_state();
      cc_wait_for_mode_flag_and_toggle(IO8(0x3f4a4) & 0xf0);
      IO8(0x3ce06) = IO8(0x3ce06) | 8;
    case 6:
      param_1 = sm_process_state_event();
      break;
    default:
      param_1 = sm_check_and_set_flag_bit2();
      break;
    case 7:
      param_1 = sm_evaluate_state_flags_and_dispatch();
      break;
    case 9:
      uVar1 = 0;
      if (((IO8(0x3ce06) & 2) != 0) && ((BITS8(0x3ce05).b7 == 0))) {
        uVar1 = 1;
      }
      sm_update_ce06_status_flags(uVar1);
    case 8:
      IO8(0x3ce10) = (undefined1)param_1;
      param_1 = 0;
      break;
    case 0xc:
      param_1 = sm_dispatch_state_transition_2();
    }
  } while (param_1 != 0);
  return 0;
}

/* @k10d check_and_set_flag_bit2_000cbd12 @ 0x000cbd12
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple status bits and conditionally sets bit 2 of DAT_0003ce06.
 * summary:
 *   The function calls clear_bits_and_shift_global, then checks if bit 4 of DAT_0003ce01 is
 *   clear. If a value from DAT_0003cc6a or DAT_0003ce2c is non-zero, it calls
 *   update_state_flags_and_offset and FUN_000cc4cc. It then performs a complex bitwise
 *   check on DAT_0003ce01, DAT_0003ce62, DAT_0003ce09, DAT_0003f281, and DAT_0003cf0f to
 *   decide whether to set bit 2 (value 4) in DAT_0003ce06. Returns 6 if the non-zero check
 *   passed, otherwise 8.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_and_set_flag_bit2(void)

{
  short sVar1;
  bool bVar2;
  undefined4 uVar3;
  
  uVar3 = 8;
  sm_clear_bits_and_shift_global();
  IO16(0x3ce32) = IO16(0x3cc6a);
  sVar1 = IO16(0x3ce2c);
  if ((IO8(0x3ce01) & 0x10) == 0) {
    sVar1 = IO16(0x3cc6a);
  }
  if (sVar1 != 0) {
    uVar3 = 6;
    sm_update_state_flags_and_offset(sVar1);
    sm_update_counter_and_flags();
    if ((IO8(0x3ce01) & 0x10) == 0) {
      bVar2 = false;
      if (((IO8(0x3ce01) & 0x20) != 0) || ((BITS8(0x3ce62).b3 != 0))) {
        bVar2 = true;
      }
      if (((!bVar2) && ((BITS8(0x3ce09).b6 == 0))) &&
         (((BITS8(0x3f281).b7 != 0) || ((IO8(0x3cf0f) & 0xf) == 0)))) {
        BITS8(0x3ce06).b2 = 1;
      }
    }
  }
  return uVar3;
}

/* @k10d FUN_000cbd90 @ 0x000cbd90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
int __attribute__((noinline, noipa)) sm_process_state_event(void)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  uVar1 = sm_check_condition_flag();
  iVar2 = sm_poll_event_and_dispatch(6,uVar1);
  if ((iVar2 == 0) && (iVar3 = sm_check_condition_and_dispatch(), iVar3 == 0)) {
    if ((BITS8(0x3ce03).b2 == 0)) {
      update_nibble_and_flag_state();
    }
    if ((BITS8(0x3ce04).b7 == 0)) {
      iVar3 = 0xc;
    }
    else {
      iVar3 = 6;
    }
  }
  return iVar3;
}

/* @k10d dispatch_state_transition_000cbdd8 @ 0x000cbdd8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine based on flags and returns a status code.
 * summary:
 *   The function calls run_state_machine_loop and checks the result against zero. It then
 *   inspects bit flags in DAT_0003ce01 and DAT_0003cb80 to determine a path. Depending on
 *   these flags, it calls build_and_send_status_byte, extract_and_pass_nibble,
 *   check_buffer_overflow_and_update_flags, or FUN_000cdb3e, and returns an integer code
 *   (0, 6, 7, or 8) indicating the outcome or next state.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_dispatch_state_transition_2(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  iVar1 = sm_run_state_machine_loop();
  if ((iVar1 == 0) && (uVar2 = 7, (BITS8(0x3ce01).b0 != 0))) {
    if ((BITS8(0x3cb80).b0 == 0)) {
      build_and_send_status_byte();
      uVar2 = 6;
    }
    else {
      IO8(0x3ce06) = IO8(0x3ce06) & 0xf7 | 4;
      uVar2 = 8;
      iVar1 = sm_extract_and_pass_nibble();
      if ((iVar1 == 0) && (((BITS8(0x3ce03).b7 != 0) || (iVar1 = sm_check_buffer_overflow_and_update_flags(), iVar1 != 0)))) {
        uVar2 = sm_adjust_gain_and_update_state_flags();
      }
    }
  }
  return uVar2;
}

/* @k10d evaluate_state_flags_and_dispatch @ 0x000cbe3a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads flag bits from DAT_0003ce01/03 and DAT_0000005f to set DAT_0003ce04 and
 *   conditionally call clear_bit1_of_dat_0003ce01, then returns a status code from
 *   poll_event_and_dispatch_000cbe84.
 * summary:
 *   The function inspects bit 0 and bit 4 of DAT_0003ce01. If bit 0 is clear and bit 4 is
 *   set, it clears bit 4 in DAT_0003ce01 and sets bit 2 in DAT_0003ce04. If bit 0 is set,
 *   it checks bit 2 of DAT_0003ce03 and bit 2 of DAT_0000005f to potentially invoke
 *   clear_bit1_of_dat_0003ce01. Finally, it calls poll_event_and_dispatch_000cbe84(1, 0);
 *   if that call returns non-zero, the function returns 0, otherwise it returns one of the
 *   intermediate ae_values (9, 5, or 7).
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_evaluate_state_flags_and_dispatch(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 9;
  if ((BITS8(0x3ce01).b0 == 0)) {
    if ((IO8(0x3ce01) & 0x10) != 0) {
      IO8(0x3ce01) = IO8(0x3ce01) & 0xef;
      BITS8(0x3ce04).b2 = 1;
      uVar3 = 5;
    }
  }
  else {
    uVar3 = 7;
    if (((BITS8(0x3ce03).b2 == 0)) && (bVar1 = IO8(0x5f), (bVar1 & 4) != 0)) {
      sm_clear_bit1_of_dat_0003ce01();
    }
  }
  iVar2 = sm_poll_event_and_dispatch(1,0);
  if (iVar2 != 0) {
    uVar3 = 0;
  }
  return uVar3;
}

/* @k10d poll_event_and_dispatch_000cbe84 @ 0x000cbe84
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls an event source in a loop and dispatches the result based on status flags and
 *   parameters.
 * summary:
 *   The function enters a loop calling process_state_flags_and_dispatch_000cc870 to check
 *   for events. It branches to reset_state_flags_and_call_initializers_000cd9de if a
 *   specific bit in DAT_0003ce07 is set, or breaks the loop if DAT_000000ed has bit 6 set
 *   and param_2 is non-zero. Upon breaking, it clears bit 6 of DAT_000000ed and calls
 *   af_safox_set_3ce05_b4 with param_1 if DAT_0003ce09 has bits 6-7
 *   clear. Finally, it stores the result in DAT_0003ce10 and returns it.
 * @end */
int __attribute__((noinline, noipa)) sm_poll_event_and_dispatch(uint32_t param_1,int param_2)

{
  ushort uVar1;
  byte bVar2;
  int iVar3;
  
  sm_check_and_clear_flag_bit();
  while( true ) {
    uVar1 = IO16(0xd8);
    if ((BITS8(0x3ce07).b7 != 0)) {
      clear_state_flags_and_call_initializers();
      iVar3 = sm_reset_state_flags_and_call_initializers();
      goto LAB_000cbf0a;
    }
    iVar3 = sm_process_state_flags_and_dispatch_1();
    if (iVar3 != 0) goto LAB_000cbf0a;
    bVar2 = IO8(0xed);
    if (((bVar2 & 0x40) != 0) && (param_2 != 0)) break;
    if ((param_2 != 2) || ((uint)(uVar1 >> 8) + (uint)IO16(0x3cf2c) < 0x72)) goto LAB_000cbf0a;
  }
  bVar2 = IO8(0xed);
  IO8(0xed) = bVar2 & 0xbf;
  if ((IO8(0x3ce09) & 0xc0) == 0) {
    iVar3 = af_safox_set_3ce05_b4(param_1);
    BITS8(0x3ce08).b0 = 1;
  }
  step_pointer_by_flagged_interval(0xffffffff);
LAB_000cbf0a:
  IO8(0x3ce10) = (signed char)iVar3;
  return iVar3;
}

/* @k10d clear_flag_and_call_helpers @ 0x000cbf1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally clears bit 1 of a global flag and calls two helpers, then always calls a
 *   third helper.
 * summary:
 *   Checks if bit 1 (value 2) is set in DAT_0003f504. If so, it clears bit 6 (value 0x40)
 *   in DAT_0000048c by ANDing with 0xbf, then calls poll_keypad_until_release and
 *   process_pending_event_flags_000d6bf2. Finally, it unconditionally calls
 *   poll_four_word_sequence. The specific roles of the global variables and callee
 *   functions are unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flag_and_call_helpers_1(void)

{
  byte bVar1;
  
  if ((BITS8(0x3f504).b1 != 0)) {
    bVar1 = IO8(0x48c);
    IO8(0x48c) = bVar1 & 0xbf;
    poll_keypad_until_release();
    cc_process_pending_event_flags();
  }
  sm_poll_four_word_sequence();
  return;
}
