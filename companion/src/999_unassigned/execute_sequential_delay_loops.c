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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void execute_sequential_delay_loops(void)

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
