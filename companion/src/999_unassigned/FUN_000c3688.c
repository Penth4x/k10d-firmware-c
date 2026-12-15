/* @k10d FUN_000c3688 @ 0x000c3688
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000c3688(uint32_t param_1)

{
  if (((IO8(0x3c46d) == '\x01') || (IO8(0x3c46d) == '\x03')) && ((IO8(0x3c1eb) & 2) != 0)) {
    if ((IO8(0x3c1eb) & 8) == 0) {
      set_flag_bits_in_dat_0003c58b(param_1);
    }
  }
  else if ((BITS8(0x3c4de).b2 != 0)) {
    dispatch_state_handler_000c599c();
    if (IO8(0x3c440) == '\a') {
      adjust_clamped_value_and_notify();
    }
    if (((BITS8(0x3c127).b3 != 0)) && (IO8(0x3c565) <= IO8(0x3c576))) {
      IO16(0x3c57c) = quantize_value_to_steps();
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
      dispatch_state_handler_000c599c();
      if (IO8(0x3c440) == '\a') {
        adjust_clamped_value_and_notify();
      }
    }
    if ((BITS8(0x3c58c).b1 == 0)) {
      set_flag_bits_in_dat_0003c58b(param_1);
    }
  }
  return;
}
