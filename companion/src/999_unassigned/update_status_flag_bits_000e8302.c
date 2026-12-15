/* @k10d update_status_flag_bits_000e8302 @ 0x000e8302
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Synchronizes multiple status flag bytes based on input condition bits and calls helper
 *   functions for state transitions.
 * summary:
 *   The function reads several condition bits from DAT_0003c000, DAT_0003c003, and
 *   DAT_0003c4d6 to determine which status flags to set or clear in DAT_0003c066,
 *   DAT_0003c067, and DAT_0003c07f. It conditionally invokes helper functions like
 *   check_and_run_state_transitions_000e8460 and check_flag_and_call_subroutine_000f0594
 *   when specific state transitions occur. The function also updates DAT_0003c082 to match
 *   DAT_0003c3ab and manages bit 4 of DAT_0003c086.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_status_flag_bits_000e8302(void)

{
  if (((BITS8(0x3c030).b2 == 0)) || (IO8(0x3c081) == '\x01')) {
    if (((BITS8(0x3c003).b4 == 0)) && ((IO8(0x3c066) & 0x80) != 0)) {
      IO8(0x3c060) = 4;
      IO8(0x3c00b) = IO8(0x3c00b) & 0xf9 | 8;
      write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
      IO8(0x3c06b) = 0;
      IO8(0x3c02f) = 0;
      IO8(0x3c067) = IO8(0x3c067) & 0xfd;
      if ((IO8(0x3c066) & 0x40) == 0) {
        check_and_run_state_transitions_000e8460();
        IO8(0x3c066) = IO8(0x3c066) | 1;
        IO8(0x3c067) = IO8(0x3c067) | 1;
        check_flag_and_call_subroutine_000f0594();
        write_conditional_byte_to_0x89();
      }
    }
    else if (((((BITS8(0x3c003).b4 != 0)) && ((IO8(0x3c066) & 0x80) == 0)) ||
             (((BITS8(0x3c000).b6 == 0) && ((IO8(0x3c067) & 8) != 0)))) ||
            (((((BITS8(0x3c000).b6 != 0) && ((IO8(0x3c067) & 8) == 0)) &&
              ((BITS8(0x3c00b).b2 != 0))) ||
             (((IO8(0x3c082) != IO8(0x3c3ab) && ((IO8(0x3c07f) & 0x20) != 0)) &&
              ((BITS8(0x3c4d6).b4 != 0))))))) {
      BITS8(0x3c086).b2 = 1;
      if ((((BITS8(0x3c003).b4 == 0)) && (IO8(0x3c082) != IO8(0x3c3ab))) &&
         (((IO8(0x3c07f) & 0x20) != 0 && ((BITS8(0x3c4d6).b4 != 0))))) {
        update_state_flags_and_dispatch();
      }
      else {
        FUN_000e7c0a();
        if ((IO8(0x3c066) & 0x40) == 0) {
          check_and_run_state_transitions_000e8460();
          check_flag_and_call_subroutine_000f0594();
          write_conditional_byte_to_0x89();
        }
      }
      BITS8(0x3c1ea).b6 = 0;
    }
    BITS8(0x3c086).b2 = 0;
    if ((BITS8(0x3c003).b4 == 0)) {
      IO8(0x3c066) = IO8(0x3c066) & 0x7f;
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 0x80;
    }
    if ((BITS8(0x3c000).b6 == 0)) {
      IO8(0x3c067) = IO8(0x3c067) & 0xf7;
    }
    else {
      IO8(0x3c067) = IO8(0x3c067) | 8;
    }
    IO8(0x3c082) = IO8(0x3c3ab);
    if ((BITS8(0x3c02f).b0 == 0)) {
      IO8(0x3c067) = IO8(0x3c067) & 0xdf;
    }
    else {
      IO8(0x3c067) = IO8(0x3c067) | 0x20;
    }
  }
  if ((BITS8(0x3c4d6).b4 == 0)) {
    IO8(0x3c07f) = IO8(0x3c07f) & 0xdf;
  }
  else {
    IO8(0x3c07f) = IO8(0x3c07f) | 0x20;
  }
  return;
}
