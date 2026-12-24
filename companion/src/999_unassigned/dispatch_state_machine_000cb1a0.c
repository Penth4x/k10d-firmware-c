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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_state_machine_000cb1a0(void)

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
