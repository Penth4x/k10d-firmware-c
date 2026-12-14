/* @k10d execute_gated_state_sequence @ 0x000ec256
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Executes a multi-step sequence of state updates and waits based on specific flag
 *   conditions in DAT_0003c1xx.
 * summary:
 *   The function checks several bit flags in DAT_0003c193, DAT_0003c18f, and DAT_0003c1ed
 *   to determine which branch to execute. It calls various subroutines (FUN_000da752,
 *   call_subroutine_with_mode_delay, etc.) and performs busy-wait loops on DAT_00000057 bit
 *   2, interspersed with calls to initialize_state_block or
 *   update_status_flags_and_counters_000de274. It modifies flags in DAT_0003c180,
 *   DAT_0003c181, and DAT_0003c1eb.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void execute_gated_state_sequence(void)

{
  byte bVar1;
  
  if ((((IO8(0x3c193) & 1) != 0) && (IO8(0x3c18f) >> 5 != 1)) && ((IO8(0x3c1ed) & 0x10) == 0)) {
    if ((IO8(0x3c589) & 1) == 0) {
      FUN_000da752();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          initialize_state_block(1000);
        }
        else {
          update_status_flags_and_counters_000de274(1000);
        }
      }
      call_subroutine_with_mode_delay();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          initialize_state_block(1000);
        }
        else {
          update_status_flags_and_counters_000de274(1000);
        }
      }
      IO8(0x3c180) = IO8(0x3c180) | 6;
      if ((IO8(0x3c181) & 0x80) != 0) {
        IO8(0x3c181) = IO8(0x3c181) & 0x7f;
      }
      dispatch_mode_transition_sequence();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            initialize_state_block(1000);
          }
          else {
            update_status_flags_and_counters_000de274(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        FUN_000d5642(10);
      }
      initialize_interrupt_context();
      if ((IO8(0x3c181) & 0x40) != 0) {
        FUN_000ed8b8();
      }
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            initialize_state_block(1000);
          }
          else {
            update_status_flags_and_counters_000de274(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        FUN_000d5642(10);
      }
    }
    else if ((IO8(0x3c184) & 0x80) == 0) {
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        initialize_state_block(1000);
      }
      FUN_000da444();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        initialize_state_block(1000);
      }
      wait_for_exit_condition();
    }
  }
  if ((IO8(0x3c18f) >> 5 != 1) && ((IO8(0x3c1ed) & 0x10) == 0)) {
    if ((IO8(0x3c589) & 1) == 0) {
      FUN_000ed8b8();
      if ((IO8(0x3c181) & 0x40) != 0) {
        write_masked_field_and_call_two_routines(0xb,7);
      }
      busy_wait_on_mode_flag(0x38);
      write_masked_field_and_call_two_routines(0xb,0xf);
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            initialize_state_block(1000);
          }
          else {
            update_status_flags_and_counters_000de274(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        FUN_000d5642(10);
      }
      clear_bit_in_dat_0003c00b();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            initialize_state_block(1000);
          }
          else {
            update_status_flags_and_counters_000de274(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        FUN_000d5642(10);
      }
      write_masked_field_and_call_two_routines(0xb,7);
      wait_for_exit_condition();
    }
    else if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x57);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x57);
        }
        bVar1 = IO8(0x57);
        IO8(0x57) = bVar1 & 0xfb;
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          initialize_state_block(1000);
        }
        else {
          update_status_flags_and_counters_000de274(1000);
        }
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      } while (IO16(0x3c1e8) < 10);
    }
    else {
      FUN_000d5642(10);
    }
    IO8(0x3c1eb) = IO8(0x3c1eb) | 8;
  }
  return;
}
