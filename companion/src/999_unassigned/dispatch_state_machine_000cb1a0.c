/* @k10d dispatch_state_machine_000cb1a0 @ 0x000cb1a0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a complex set of status flags to select and execute one of several state
 *   transition routines.
 * summary:
 *   The function reads multiple global status bytes (DAT_0003c390-0003c394,
 *   DAT_0003c4d0-0003c4d6) to determine the current system state. Based on these
 *   conditions, it calls one of several unverified subroutines (e.g., FUN_000f641a,
 *   select_and_apply_nibble_params) and updates specific flag bits in DAT_0003c4d6 and
 *   DAT_0003c028. It acts as a central dispatcher for state changes, likely related to
 *   camera mode or exposure logic given the complexity of the conditions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_state_machine_000cb1a0(void)

{
  byte bVar1;
  
  if ((IO8(0x3c1eb) & 2) != 0) {
    IO8(0x3c028) = IO8(0x3c028) & 0xfb | 3;
  }
  update_status_byte_flags_000f661c();
  if (((IO8(0x3c02f) & 1) != 0) && ((IO8(0x3c393) & 8) == 0)) {
    return;
  }
  if (IO8(0x3c392) == '\x01') {
    FUN_000f667c();
    return;
  }
  if (IO8(0x3c392) == '\x04') {
    clear_flag_and_call_two_routines_000f6722();
    return;
  }
  if ((IO8(0x3c4d6) & 8) != 0) {
    FUN_000f69ca();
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
  if ((IO8(0x3c394) & 2) == 0) {
    if ((IO8(0x3c4d0) & 1) == 0) {
      if ((IO8(0x3c4db) & 0x80) == 0) {
        if (((((IO8(0x3c393) & 0x10) == 0) && ((IO8(0x3c1eb) & 2) == 0)) &&
            ((IO8(0x3c4d6) & 0x10) != 0)) && ((IO8(0x3c391) & 1) == 0)) {
          if ((IO8(0x3c4d4) & 0x40) == 0) {
            if ((IO8(0x3c035) & 0x10) == 0) {
              if (((IO8(0x3c440) == '\x06') || (IO8(0x3c440) == '\a')) ||
                 ((IO8(0x3c4db) & 0x20) != 0)) {
                FUN_000f641a();
              }
              else {
                select_and_apply_nibble_params();
              }
              set_flag_by_mode_index();
              set_status_flags_by_mode();
              clear_flag_bits_and_call_two_routines();
              set_bit_7_of_0x3c4bd();
            }
            else if ((IO8(0x3c4df) & 0x20) == 0) {
              if (((IO8(0x3c000) & 0x80) == 0) && ((IO8(0x3c4de) & 0x20) == 0)) {
                IO8(0x3c4bd) = IO8(0x3c4bd) | 0x40;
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
                  if (((IO8(0x3c022) & 0x20) == 0) &&
                     (((IO8(0x3c030) & 1) != 0 || (IO8(0x3c3af) != '\x01')))) {
                    select_and_apply_nibble_params();
                  }
                  else {
                    FUN_000f641a();
                  }
                }
                else {
                  FUN_000f641a();
                }
                clear_flag_bits_and_call_two_routines();
                set_bit_7_of_0x3c4bd();
                update_status_flag_bits_000f618a();
              }
            }
            else {
              update_mode_flags_and_params();
            }
          }
          else {
            compute_and_apply_state_params();
            FUN_000f641a();
          }
          IO8(0x3c4d6) = IO8(0x3c4d6) | 2;
        }
        else {
          if ((IO8(0x3c4d4) & 0x40) == 0) {
            if (((IO8(0x3c4d6) & 0x10) == 0) || ((IO8(0x3c391) & 1) != 0)) {
              if (((IO8(0x3c391) & 1) != 0) && ((IO8(0x3c393) & 8) != 0)) {
                if ((IO8(0x3c030) & 4) != 0) {
                  IO8(0x3c028) = IO8(0x3c028) | 2;
                }
                if ((IO8(0x3c393) & 8) != 0) {
                  IO8(0x3c4d0) = IO8(0x3c4d0) | 2;
                }
                FUN_000f641a();
              }
            }
            else {
              update_mode_dependent_flags();
              set_state_flag_0x40();
              select_and_apply_nibble_pattern();
              compute_and_apply_state_params();
              if (((IO8(0x3c440) == '\x06') || (IO8(0x3c440) == '\a')) ||
                 ((IO8(0x3c4db) & 0x20) != 0)) {
                if ((IO8(0x3c1eb) & 2) == 0) {
                  if (((IO8(0x3c022) & 0x20) == 0) &&
                     (((IO8(0x3c030) & 1) != 0 || (IO8(0x3c3af) != '\x01')))) {
                    select_and_apply_nibble_params();
                  }
                  else {
                    FUN_000f641a();
                  }
                }
                else {
                  select_and_apply_nibble_params();
                }
              }
              else {
                FUN_000f641a();
              }
              clear_flag_bits_and_call_two_routines();
              set_bit_7_of_0x3c4bd();
              update_status_flag_bits_000f618a();
            }
          }
          else {
            compute_and_apply_state_params();
            FUN_000f641a();
          }
          IO8(0x3c4d6) = IO8(0x3c4d6) | 2;
        }
      }
      else {
        FUN_000f683c();
      }
    }
    else {
      FUN_000f641a();
      bVar1 = IO8(0x3c4b9);
      if (((IO8(0x3c4db) & 1) != 0) && (bVar1 = IO8(0x3c4b9) | 0x40, (IO8(0x3c028) & 2) == 0)) {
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
