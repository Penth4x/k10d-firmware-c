/* @k10d FUN_000f1a96 @ 0x000f1a96
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f1a96(void)

{
  bool bVar1;
  uint uVar2;
  ushort uVar3;
  ushort uVar4;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar2 = read_halfword_from_table(0);
  uVar4 = 0;
  if (IO16(0x3c8c4) != 0) {
    do {
      afs_clear_state_block();
      afs_clear_six_word_globals();
      afs_clear_tenth_global_words();
      bVar1 = false;
      uVar3 = 0;
      if (IO16(0x3c8c0) != 0) {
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
          uVar3 = uVar3 + 1;
        } while (uVar3 < IO16(0x3c8c0));
      }
      uVar3 = 0;
      if (IO16(0x3c8c2) != 0) {
        do {
          cc_wait_for_mode_flag_and_toggle(1);
          afs_compute_position_deltas();
          set_three_word_pattern((int)(short)uVar3,uVar2);
          afs_clamp_and_flag_range_limits();
          afs_call_two_unnamed_helpers();
          uVar3 = uVar3 + 1;
        } while (uVar3 < IO16(0x3c8c2));
      }
      afs_dispatch_three_subcalls(0,0,0);
      cc_wait_for_mode_flag_and_toggle(IO16(0x3c8c6));
      if (uVar2 == 7) {
        uVar2 = 0;
      }
      else {
        uVar2 = uVar2 + 1 & 0xffff;
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < IO16(0x3c8c4));
  }
  write_halfword_to_array(0,uVar2);
  afs_dispatch_three_subcalls(0,0,0);
  return;
}
