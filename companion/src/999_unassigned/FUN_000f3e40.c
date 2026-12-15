/* @k10d FUN_000f3e40 @ 0x000f3e40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f3e40(void)

{
  undefined4 uVar1;
  uint uVar2;
  
  if ((((IO8(0x3c440) != 1) && (IO8(0x3c440) != 2)) && ((IO8(0x3c440) < 9 || (0x10 < IO8(0x3c440))))
      ) && (((IO8(0x3c4de) & 1) == 0 && ((IO8(0x3c4df) & 8) == 0)))) {
    if (((IO8(0x3c4de) & 2) == 0) && ((IO8(0x3c440) != 3 && (IO8(0x3c440) != 5)))) {
      if ((IO8(0x3c440) == 0) || (IO8(0x3c440) == 4)) {
        IO8(0x3c440) = 5;
        IO8(0x3c47e) = IO8(0x3c47f);
      }
    }
    else {
      IO8(0x3c47e) = IO8(0x3c47f);
    }
    if (IO8(0x3c440) == 5) {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c564) = IO8(0x3c47e);
      uVar1 = FUN_000c66b0((uint)IO8(0x3c47e));
      IO8(0x3c565) = (byte)uVar1;
      check_counter_delta_and_set_flag(1);
      if (((BITS8(0x3c58a).b2 != 0)) || ((BITS8(0x3c58a).b3 != 0))) {
        uVar2 = call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (byte)uVar2;
        uVar2 = dispatch_on_flag_zero_000f3f7a(uVar2 & 0xff);
        IO8(0x3c47e) = (byte)uVar2;
        IO8(0x3c47e) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,0x1c,IO8(0x3c578));
      }
    }
    else if ((IO8(0x3c440) == 8) && ((IO8(0x3c4d3) & 4) != 0)) {
      IO8(0x3c47e) = clamp_value_to_range_000d9ac0(IO8(0x3c47e),0x1c,IO8(0x3c578));
      IO8(0x3c4df) = IO8(0x3c4df) | 2;
      process_camera_state_flags_000c4a56();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfd;
    }
    else if ((IO8(0x3c440) == 7) && ((IO8(0x3c4d3) & 4) != 0)) {
      IO8(0x3c47e) = clamp_value_to_range_000d9ac0(IO8(0x3c47e),0x1c,IO8(0x3c578));
      IO8(0x3c4df) = IO8(0x3c4df) | 2;
      process_camera_state_flags_000c4a56();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfd;
    }
    else {
      uVar1 = dispatch_on_flag_zero_000f3f7a((uint)IO8(0x3c47e));
      IO8(0x3c47e) = (byte)uVar1;
    }
    IO8(0x3c47e) = clamp_value_to_range_000d9ac0(IO8(0x3c47e),0x1c,IO8(0x3c578));
  }
  return;
}
