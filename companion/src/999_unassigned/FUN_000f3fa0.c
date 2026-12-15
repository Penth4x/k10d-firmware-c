/* @k10d FUN_000f3fa0 @ 0x000f3fa0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000f3fa0(void)

{
  undefined4 uVar1;
  uint uVar2;
  
  if (((IO8(0x3c440) != '\x01') && (IO8(0x3c440) != '\x03')) && (IO8(0x3c440) != '\x11')) {
    if (((IO8(0x3c440) == '\b') || (IO8(0x3c440) == '\x02')) ||
       ((IO8(0x3c440) == '\x04' || (IO8(0x3c440) == '\a')))) {
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    else if ((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x05')) {
      IO8(0x3c440) = '\x04';
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    if (IO8(0x3c576) < IO8(0x3c481)) {
      uVar1 = dispatch_based_on_flag((uint)IO8(0x3c481));
      IO8(0x3c481) = (byte)uVar1;
    }
    IO8(0x3c481) = clamp_value_to_range_000d9ac0(IO8(0x3c481),IO8(0x3c576),IO8(0x3c577));
    uVar2 = dispatch_based_on_flag((uint)IO8(0x3c481));
    IO8(0x3c481) = (byte)uVar2;
    if ((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x05')) {
      IO8(0x3c440) = '\x04';
      IO8(0x3c481) = IO8(0x3c482);
      if ((BITS8(0x3c490).b0 != 0)) {
        IO8(0x3c481) = IO8(0x3c576);
      }
    }
    else if (IO8(0x3c440) == '\x04') {
      IO16(0x3c562) = (ushort)IO8(0x3c564) + (ushort)IO8(0x3c565);
      IO8(0x3c565) = IO8(0x3c481);
      uVar1 = call_callee_with_fixed_args(uVar2 & 0xff);
      IO8(0x3c564) = (byte)uVar1;
      update_status_flag_bits_000c6958();
      check_counter_delta_and_set_flag(2);
      if (((BITS8(0x3c58a).b6 != 0)) || ((BITS8(0x3c58a).b7 != 0))) {
        uVar2 = FUN_000c66b0((uint)IO8(0x3c564));
        IO8(0x3c565) = (byte)uVar2;
        uVar2 = dispatch_based_on_flag(uVar2 & 0xff);
        IO8(0x3c481) = (byte)uVar2;
        IO8(0x3c481) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
      }
    }
    else if ((IO8(0x3c440) == '\b') && ((BITS8(0x3c4d3).b2 != 0))) {
      IO8(0x3c481) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
      IO8(0x3c4df) = IO8(0x3c4df) | 4;
      process_camera_state_flags_000c4a56();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfb;
    }
    else if ((IO8(0x3c440) == '\a') && ((BITS8(0x3c4d3).b2 != 0))) {
      IO8(0x3c481) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
      IO8(0x3c4df) = IO8(0x3c4df) | 4;
      process_camera_state_flags_000c4a56();
      IO8(0x3c4df) = IO8(0x3c4df) & 0xfb;
    }
    else {
      IO8(0x3c481) = clamp_value_to_range_000d9ac0(uVar2 & 0xff,IO8(0x3c576),IO8(0x3c577));
    }
  }
  return;
}
