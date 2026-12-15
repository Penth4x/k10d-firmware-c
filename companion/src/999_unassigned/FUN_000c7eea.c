/* @k10d FUN_000c7eea @ 0x000c7eea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000c7eea(int param_1)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((((BITS8(0x3c58a).b1 == 0)) || (param_1 < 1)) && (((BITS8(0x3c58a).b0 == 0) || (-1 < param_1))))
  {
    if (IO8(0x3c3ac) == '\0') {
      compute_clamped_index_000c7f98(__frv_reg_unset(4));
    }
    else {
      adjust_scroll_position(__frv_reg_unset(4));
    }
    if (IO8(0x3c440) == '\x04') {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c565) = IO8(0x3c481);
      uVar1 = call_callee_with_fixed_args((uint)IO8(0x3c481));
      IO8(0x3c564) = (byte)uVar1;
      update_status_flag_bits_000c6958();
      check_counter_delta_and_set_flag(2);
      if (((IO8(0x3c58a) & 0x40) != 0) || ((IO8(0x3c58a) & 0x80) != 0)) {
        uVar2 = FUN_000c66b0((uint)IO8(0x3c564));
        IO8(0x3c565) = (signed char)uVar2;
        uVar2 = dispatch_based_on_flag(uVar2 & 0xff);
        IO8(0x3c481) = (signed char)uVar2;
        IO8(0x3c480) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
        IO8(0x3c481) = IO8(0x3c480);
        IO8(0x3c565) = IO8(0x3c480);
      }
    }
  }
  return;
}
