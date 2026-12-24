/* @k10d FUN_000f1dfc @ 0x000f1dfc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1dfc(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  
  afs_set_bit_1_and_5_in_three_flags();
  uVar3 = IO8(0x401);
  uVar5 = IO8(0x501);
  uVar4 = IO8(0x421);
  bVar2 = IO8(0x421);
  IO8(0x421) = bVar2 & 0xfe;
  bVar2 = IO8(0x401);
  IO8(0x401) = bVar2 & 0xfe;
  bVar2 = IO8(0x501);
  IO8(0x501) = bVar2 | 1;
  cc_wait_for_mode_flag_and_toggle(10);
  bVar1 = false;
  while (bVar2 = IO8(0x1), (bVar2 & 1) != 0) {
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
  }
  afs_dispatch_three_subcalls(0,0,0);
  IO8(0x421) = uVar4;
  IO8(0x501) = uVar5;
  IO8(0x401) = uVar3;
  return;
}
