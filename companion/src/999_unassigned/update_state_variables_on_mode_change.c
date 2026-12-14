/* @k10d update_state_variables_on_mode_change @ 0x000f3414
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a cluster of state variables and flag bits when a mode indicator differs from a
 *   derived status value.
 * summary:
 *   The function selects a parameter (0x40 or 0x48) based on bit 7 of DAT_0003f324. It
 *   compares DAT_0003c3ac against a value derived from DAT_0003c4d5; if they differ, it
 *   resets DAT_0003c49a, masks DAT_0003c4d7, and calls add_signed_offset_by_mode or
 *   add_byte_offset_by_mode (depending on whether DAT_0003c3ac is zero) to update several
 *   DAT_0003c4xx variables, followed by calls to clamp_value_to_range_000d9ac0. Finally, it
 *   sets or clears bit 5 of DAT_0003c4d5 based on bit 0 of DAT_0003c3ac.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_variables_on_mode_change(void)

{
  undefined2 uStack_1a;
  
  if ((IO8(0x3f324) & 0x80) == 0) {
    uStack_1a = 0x40;
  }
  else {
    uStack_1a = 0x48;
  }
  if ((uint)IO8(0x3c3ac) != -((int)((uint)IO8(0x3c4d5) << 0x1a) >> 0x1f)) {
    IO8(0x3c49a) = 0;
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
    if (IO8(0x3c3ac) == 0) {
      IO8(0x3c47e) = add_signed_offset_by_mode(IO8(0x3c47e),0);
      IO8(0x3c481) = add_signed_offset_by_mode(IO8(0x3c481),0);
      IO8(0x3c48b) = add_signed_offset_by_mode(IO8(0x3c48b),1);
      IO8(0x3c48b) = clamp_value_to_range_000d9ac0(IO8(0x3c48b),0x28,0x58);
      IO8(0x3c488) = add_signed_offset_by_mode(IO8(0x3c488),3);
    }
    else {
      IO8(0x3c47e) = add_byte_offset_by_mode(IO8(0x3c47e),0);
      IO8(0x3c481) = add_byte_offset_by_mode(IO8(0x3c481),0);
      IO8(0x3c48b) = add_byte_offset_by_mode(IO8(0x3c48b),1);
      IO8(0x3c48b) = clamp_value_to_range_000d9ac0(IO8(0x3c48b),0x30,0x50);
      IO8(0x3c488) = add_byte_offset_by_mode(IO8(0x3c488),3);
    }
    IO8(0x3c47e) = clamp_value_to_range_000d9ac0(IO8(0x3c47e),0x1c,0xa4);
    IO8(0x3c481) = clamp_value_to_range_000d9ac0(IO8(0x3c481),IO8(0x3c576),IO8(0x3c577));
    IO8(0x3c488) = clamp_value_to_range_000d9ac0(IO8(0x3c488),0x20,uStack_1a);
  }
  if ((IO8(0x3c3ac) & 1) == 0) {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xdf;
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x20;
  }
  return;
}
