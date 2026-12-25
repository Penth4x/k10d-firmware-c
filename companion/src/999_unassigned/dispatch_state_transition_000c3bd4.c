/* @k10d dispatch_state_transition_000c3bd4 @ 0x000c3bd4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Routes execution to different handler functions based on the value of a state variable.
 * summary:
 *   The function checks the value of DAT_0003c3ba and a flag in DAT_0003c4df to determine
 *   which code path to take. It calls one of several unverified functions (FUN_000c66b0,
 *   compute_and_check_range, update_byte_from_two_callees,
 *   clamp_value_and_set_flags_000c6682, update_state_pointer,
 *   ae_compute_and_store_offset_pair, FUN_000c64ce) depending on the state. It also updates
 *   DAT_0003c564 and DAT_0003c565 with values from other globals or function returns.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_state_transition_000c3bd4(void)

{
  undefined4 uVar1;
  
  if ((IO8(0x3c3ba) == '\x02') || ((BITS8(0x3c4df).b3 != 0))) {
    if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
      uVar1 = FUN_000c66b0((uint)IO8(0x3c564));
      IO8(0x3c565) = (undefined1)uVar1;
    }
    else {
      IO8(0x3c565) = compute_and_check_range();
    }
    update_byte_from_two_callees();
  }
  else if (IO8(0x3c3ba) == '\x01') {
    IO8(0x3c564) = IO8(0x3c571);
    if ((BITS8(0x3c127).b3 != 0)) {
      IO8(0x3c564) = clamp_value_and_set_flags_000c6682(IO8(0x3c565),IO8(0x3c570),IO8(0x3c571));
    }
    update_state_pointer();
  }
  else {
    ae_compute_and_store_offset_pair();
    FUN_000c64ce();
  }
  return;
}
