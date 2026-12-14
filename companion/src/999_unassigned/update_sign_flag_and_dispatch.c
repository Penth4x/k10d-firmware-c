/* @k10d update_sign_flag_and_dispatch @ 0x000ce45c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Normalizes a signed value, sets a status flag based on its sign, and calls two dispatch
 *   routines.
 * summary:
 *   The function checks the sign of _DAT_0003cc6a, negates it if negative and sets bit 3 of
 *   DAT_0003ce02, or sets bit 2 if positive. It then calls compute_state_offset_value and
 *   dispatch_state_machine_000cbc8e(0). Depending on bits in DAT_0003ce04, it either waits
 *   for a condition and calls negate_value_if_flag_set, or computes a difference and calls
 *   adjust_value_if_flag_set.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_sign_flag_and_dispatch(void)

{
  short sVar1;
  
  if (IO16(0x3cc6a) < 0) {
    IO16(0x3cc6a) = -IO16(0x3cc6a);
    IO8(0x3ce02) = IO8(0x3ce02) | 8;
  }
  else {
    IO8(0x3ce02) = IO8(0x3ce02) | 4;
  }
  compute_state_offset_value();
  dispatch_state_machine_000cbc8e(0);
  if (((IO8(0x3ce04) & 0x80) == 0) && ((IO8(0x3ce04) & 8) == 0)) {
    do {
    } while ((IO8(0x3ce01) & 7) != 0);
    IO16(0x3ce40) = IO16(0x5a);
    IO16(0x3ce40) = IO16(0x3ce40) ^ 0xffff;
    negate_value_if_flag_set();
  }
  else {
    sVar1 = IO16(0x5a);
    IO16(0x3ce40) = IO16(0x3cc6a) - sVar1;
    adjust_value_if_flag_set();
  }
  return;
}
