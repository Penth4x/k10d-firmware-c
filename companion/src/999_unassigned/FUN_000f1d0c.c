/* @k10d FUN_000f1d0c @ 0x000f1d0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f1d0c(void)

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
