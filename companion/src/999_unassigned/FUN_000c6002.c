/* @k10d FUN_000c6002 @ 0x000c6002
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c6002(void)

{
  undefined4 uVar1;
  int iVar2;
  
  IO8(0x3c565) = IO8(0x3c480);
  uVar1 = call_callee_with_fixed_args((uint)IO8(0x3c480));
  IO8(0x3c564) = (undefined1)uVar1;
  update_status_flag_bits_000c6958();
  check_counter_delta_and_set_flag(2);
  if (IO8(0x3c3c1) == '\x01') {
    if (((IO8(0x3c410) & 0x40) == 0) || ((IO8(0x3c581) & 0x10) != 0)) {
      iVar2 = compute_and_flag_delta(2);
      if (iVar2 != 0) {
        IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
        IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
        IO8(0x3c565) = clamp_value_to_range_000d9ac0(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
        uVar1 = call_callee_with_fixed_args((uint)IO8(0x3c565));
        IO8(0x3c564) = (undefined1)uVar1;
        update_status_flag_bits_000c6958();
        check_counter_delta_and_set_flag(2);
      }
    }
    else if (((IO8(0x3c58a) & 0x80) != 0) && (iVar2 = compute_and_flag_delta(1), iVar2 != 0)) {
      IO8(0x3c58a) = IO8(0x3c58a) & 0x3f;
      IO8(0x3c565) = IO8(0x3c565) + (signed char)iVar2;
      IO8(0x3c565) = clamp_value_to_range_000d9ac0(IO8(0x3c565),IO8(0x3c576),IO8(0x3c577));
      uVar1 = call_callee_with_fixed_args((uint)IO8(0x3c565));
      IO8(0x3c564) = (undefined1)uVar1;
      update_status_flag_bits_000c6958();
      check_counter_delta_and_set_flag(2);
    }
  }
  return;
}
