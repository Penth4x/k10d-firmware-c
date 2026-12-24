/* @k10d FUN_000f19be @ 0x000f19be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f19be(void)

{
  short sVar3;
  undefined4 uVar1;
  undefined4 uVar2;
  short sVar5;
  int iVar4;
  ushort uVar6;
  
  afs_set_bit_1_and_5_in_three_flags();
  sVar3 = read_short_from_table_3(0);
  uVar1 = read_short_from_table_4(0);
  uVar2 = read_short_from_table_4(0);
  sVar5 = 0;
  do {
    cc_wait_for_mode_flag_and_toggle(1);
    afs_compute_position_deltas();
    if (sVar5 == 0) {
      afs_step_toward_target_values(0,0,0,0);
    }
    else {
      afs_step_toward_target_values(1,(int)sVar3,uVar1,uVar2);
    }
    afs_clamp_and_flag_range_limits();
    afs_call_two_unnamed_helpers();
    sVar5 = sVar5 + 1;
  } while (sVar5 < 1000);
  uVar6 = 0;
  if (IO16(0x3c8c4) != 0) {
    do {
      iVar4 = 0;
      if (IO16(0x3c8c2) != 0) {
        do {
          cc_wait_for_mode_flag_and_toggle(1);
          afs_compute_position_deltas();
          copy_two_shorts_to_globals(iVar4);
          afs_clamp_and_flag_range_limits();
          afs_call_two_unnamed_helpers();
          iVar4 = (int)(short)((short)iVar4 + 1);
        } while (iVar4 < (int)(uint)IO16(0x3c8c2));
      }
      uVar6 = uVar6 + 1;
    } while (uVar6 < IO16(0x3c8c4));
  }
  afs_dispatch_three_subcalls(0,0,0);
  return;
}
