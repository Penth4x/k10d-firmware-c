/* @k10d run_timed_flag_toggle_sequence @ 0x000f1eac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Saves and modifies global flags, runs a 60-iteration loop toggling a local flag, then
 *   waits on a global bit before restoring state.
 * summary:
 *   The function saves and modifies several global flags (clearing bit 0 of
 *   DAT_00000421/0401, setting bit 0 of DAT_00000501) and sets _DAT_0003f370/72 to 0x200.
 *   It runs a do-while loop 60 times (0x3c), calling cc_wait_for_mode_flag_and_toggle(1),
 *   compute_position_deltas, and alternating step_3d_offset_by_table calls based on a local
 *   flag. It then waits in a while loop on DAT_00000001 bit 0, calling a sequence of
 *   functions including store_shifted_params_to_globals with parameters from
 *   _DAT_0003c810/12. Finally, it restores the saved global values and calls
 *   dispatch_three_subcalls.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_timed_flag_toggle_sequence(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined2 uVar6;
  undefined2 uVar7;
  ushort uVar8;
  
  bVar1 = false;
  afs_set_bit_1_and_5_in_three_flags();
  uVar7 = IO16(0x3f372);
  uVar6 = IO16(0x3f370);
  uVar3 = IO8(0x401);
  uVar5 = IO8(0x501);
  uVar4 = IO8(0x421);
  bVar2 = IO8(0x421);
  IO8(0x421) = bVar2 & 0xfe;
  bVar2 = IO8(0x401);
  IO8(0x401) = bVar2 & 0xfe;
  bVar2 = IO8(0x501);
  IO8(0x501) = bVar2 | 1;
  IO16(0x3f370) = 0x200;
  IO16(0x3f372) = 0x200;
  afs_clear_state_block();
  afs_clear_six_word_globals();
  afs_clear_tenth_global_words();
  cc_wait_for_mode_flag_and_toggle(10);
  uVar8 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (bVar1) {
      afs_step_3d_offset_by_table(1,0,0,0);
    }
    else {
      afs_step_3d_offset_by_table(0,0,0,0);
      bVar1 = true;
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    uVar8 = uVar8 + 1;
  } while (uVar8 < 0x3c);
  while (bVar2 = IO8(0x1), (bVar2 & 1) != 0) {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    afs_update_pid_loops_and_store();
    afs_clamp_accumulated_values();
    afs_update_two_offset_values();
    afs_store_shifted_params_to_globals((int)IO16(0x3c810),(int)IO16(0x3c812),(int)IO16(0x3c812));
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
  }
  afs_dispatch_three_subcalls(0,0,0);
  IO16(0x3f370) = uVar6;
  IO16(0x3f372) = uVar7;
  IO8(0x421) = uVar4;
  IO8(0x501) = uVar5;
  IO8(0x401) = uVar3;
  return;
}
