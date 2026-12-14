/* @k10d poll_input_and_timeout_loop @ 0x000ebd56
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Continuously polls input status and timeout counters until a termination condition is
 *   met.
 * summary:
 *   The function executes an infinite loop that checks various global flags and calls
 *   helper functions to poll state. It manages a counter (cVar2) that increments on
 *   successful polls and triggers an exit sequence (calling handle_status_flag_transition
 *   and clearing bit 2 of DAT_00000002) when specific conditions are met, such as a timeout
 *   or a count reaching 10. It also handles a 1000ms delay via
 *   update_status_flags_and_counters_000de274 under certain flag conditions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void poll_input_and_timeout_loop(void)

{
  byte bVar1;
  int iVar2;
  signed char cVar3;
  
  initialize_state_flags();
  cVar3 = '\0';
  do {
    bVar1 = IO8(0x1);
    if (((bVar1 & 4) != 0) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)) {
      handle_status_flag_transition();
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfd;
      return;
    }
    if (0x4ce < IO16(0x3c1e8)) {
      iVar2 = FUN_000eca86();
      if (iVar2 == 1) {
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\n') {
          handle_status_flag_transition();
          bVar1 = IO8(0x2);
          IO8(0x2) = bVar1 & 0xfd;
          return;
        }
      }
      else {
        cVar3 = '\0';
      }
    }
    if ((((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) &&
       (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      update_status_flags_and_counters_000de274(1000);
    }
    bVar1 = IO8(0xef);
    if ((bVar1 & 0x40) != 0) {
      IO8(0xd7) = 0x13;
      IO16(0xd4) = 0;
      IO8(0x3c206) = IO8(0x3c206) + -1;
      if (IO16(0x3c1e8) != 0xffff) {
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      }
      if (IO8(0x3c206) == 0xff) {
        IO8(0x3c206) = '\0';
      }
      if (((IO8(0x3c206) == '\0') && (bVar1 = IO8(0x1), (bVar1 & 2) != 0)) &&
         (bVar1 = IO8(0x1), (bVar1 & 1) != 0)) {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        return;
      }
      IO16(0xee) = 1;
      IO16(0xe6) = 0x1964;
      IO8(0xd7) = 3;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 0x10) == 0) {
      busy_wait_on_mode_flag(500);
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x10) == 0) {
        initialize_state_flags();
      }
    }
  } while( true );
}
