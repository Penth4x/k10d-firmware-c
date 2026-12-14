/* @k10d dispatch_state_update_by_param @ 0x000f4872
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Branches on param_1 to compute a value and call state-update helpers, then passes the
 *   result to a final handler.
 * summary:
 *   The function selects a code path based on param_1 (0, 1, 2, or other). For param_1 0
 *   and 1, it calls clamp_value_and_set_flag with a global pointer and
 *   clamp_value_with_flags to retrieve a value. For param_1 2 and others, it sets the value
 *   to constants (0x1b, 0x1c, 0x28, 0x29) based on flags in DAT_0003c3ac and DAT_0003c028,
 *   and modifies DAT_0003c4b6. Finally, it calls select_status_code_by_flags with the
 *   computed value. The specific meaning of the values and flags is not determinable from
 *   the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t dispatch_state_update_by_param(int param_1)

{
  undefined4 uVar1;
  
  if (param_1 == 0) {
    clamp_value_and_set_flag(IO8(0x3c565));
    uVar1 = clamp_value_with_flags(__frv_reg_unset(4));
  }
  else if (param_1 == 1) {
    if (((IO8(0x3c440) == '\b') && ((IO8(0x3c4d0) & 0x20) != 0)) && ((IO8(0x3c58b) & 1) == 0)) {
      clamp_value_and_set_flag(IO8(0x3c565));
    }
    else if (((IO8(0x3c440) == '\a') && ((IO8(0x3c4d0) & 0x20) != 0)) && ((IO8(0x3c58b) & 1) == 0))
    {
      clamp_value_and_set_flag(IO8(0x3c565));
    }
    else {
      clamp_value_and_set_flag(IO8(0x3c480));
    }
    uVar1 = clamp_value_with_flags(__frv_reg_unset(4));
  }
  else if (param_1 == 2) {
    if (IO8(0x3c3ac) == '\0') {
      uVar1 = 0x1b;
      if ((IO8(0x3c028) & 2) == 0) {
        uVar1 = 0x1c;
        IO8(0x3c4b6) = IO8(0x3c4b6) & 0xef;
      }
    }
    else if ((IO8(0x3c028) & 2) == 0) {
      uVar1 = 0x29;
      IO8(0x3c4b6) = IO8(0x3c4b6) & 0xef;
    }
    else {
      uVar1 = 0x28;
    }
  }
  else if (IO8(0x3c3ac) == '\0') {
    uVar1 = 0x1b;
  }
  else {
    uVar1 = 0x28;
  }
  uVar1 = select_status_code_by_flags(uVar1);
  return uVar1;
}
