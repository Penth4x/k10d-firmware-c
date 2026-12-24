/* @k10d dispatch_delayed_action @ 0x000f03ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally invokes a no-arg routine or a timed routine based on param_1 after
 *   clearing a flag bit.
 * summary:
 *   Checks three global flag bits (DAT_0003c396 bit 4, DAT_0003f3e1 bit 6, DAT_0000004f bit
 *   2). If the first two are clear and the third is set, it clears bit 2 of DAT_0000004f.
 *   Then it branches on param_1: 1 calls me_write_db, 2 calls
 *   afs_update_global_state_flags(2000), 3 calls afs_update_global_state_flags(3000), otherwise
 *   calls afs_update_global_state_flags(1000). The callees are unnamed, so the specific action
 *   (likely a delay or timer) is inferred from the integer arguments but not confirmed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_delayed_action(int param_1)

{
  byte bVar1;
  
  if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
     (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
    bVar1 = IO8(0x4f);
    IO8(0x4f) = bVar1 & 0xfb;
    if (param_1 == 1) {
      me_write_db();
    }
    if (param_1 == 2) {
      afs_update_global_state_flags(2000);
    }
    else if (param_1 == 3) {
      afs_update_global_state_flags(3000);
    }
    else {
      afs_update_global_state_flags(1000);
    }
  }
  return;
}
