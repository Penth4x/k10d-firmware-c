/* @k10d update_range_clamp_state @ 0x000c3c5a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates state variables by clamping values within bounds and calling helper functions
 *   based on flag bits.
 * summary:
 *   The function branches on bits 1 and 2 of DAT_0003c4df. It performs comparisons between
 *   values stored in DAT_0003c576, DAT_0003c577, and DAT_0003c571, and calls
 *   clamp_value_and_set_flags_000c6682 with a constant 0x1c, suggesting a clamp or limit
 *   operation. It updates several state variables (DAT_0003c564, DAT_0003c565,
 *   DAT_0003c47d, DAT_0003c480) and calls update_byte_from_two_callees or
 *   update_state_pointer at the end of each branch.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_range_clamp_state(void)

{
  uint uVar1;
  undefined4 uVar2;
  
  if ((BITS8(0x3c4df).b1 == 0)) {
    if ((IO8(0x3c4df) & 4) == 0) {
      IO8(0x3c564) = clamp_value_to_max(IO8(0x3c47d));
      IO8(0x3c565) = IO8(0x3c480);
      if ((IO8(0x3c576) < IO8(0x3c480)) && (IO8(0x3c480) < IO8(0x3c577))) {
        if ((IO8(0x3c564) <= IO8(0x3c571)) || (0x1b < IO8(0x3c564))) {
          uVar2 = FUN_000c66b0((uint)IO8(0x3c564));
          IO8(0x3c565) = (byte)uVar2;
          check_counter_delta_and_set_flags(1);
          update_byte_from_two_callees();
        }
      }
      else {
        uVar1 = call_callee_with_fixed_args((uint)IO8(0x3c480));
        IO8(0x3c564) = (signed char)uVar1;
        IO8(0x3c564) = clamp_value_to_max(uVar1 & 0xff);
        check_counter_delta_and_set_flags(2);
        update_state_pointer();
      }
    }
    else {
      IO8(0x3c564) = IO8(0x3c571);
      if ((BITS8(0x3c127).b3 != 0)) {
        IO8(0x3c564) = clamp_value_and_set_flags_000c6682(IO8(0x3c565),0x1c,IO8(0x3c571));
      }
      uVar2 = FUN_000c66b0((uint)IO8(0x3c564));
      IO8(0x3c480) = (byte)uVar2;
      IO8(0x3c481) = IO8(0x3c480);
      IO8(0x3c565) = IO8(0x3c480);
      update_state_pointer();
    }
  }
  else {
    if (((BITS8(0x3c004).b1 == 0)) || (IO16(0x3c57a) == 0)) {
      uVar1 = FUN_000c66b0((uint)IO8(0x3c564));
      IO8(0x3c565) = (byte)uVar1;
      if (((uint)IO8(0x3c577) <= (uVar1 & 0xff)) || ((uVar1 & 0xff) <= (uint)IO8(0x3c576))) {
        IO8(0x3c47d) = clamp_value_and_set_flags_000c6682(uVar1 & 0xff,0x1c,IO8(0x3c571));
        IO8(0x3c47e) = IO8(0x3c47d);
        IO8(0x3c564) = IO8(0x3c47d);
      }
    }
    else {
      IO8(0x3c565) = compute_and_check_range();
    }
    update_byte_from_two_callees();
  }
  return;
}
