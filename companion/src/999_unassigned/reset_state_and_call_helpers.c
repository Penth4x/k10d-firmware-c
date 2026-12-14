/* @k10d reset_state_and_call_helpers @ 0x000cb060
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally clears specific bits in global flags and zeros several variables before
 *   invoking four helper functions.
 * summary:
 *   The function checks bit 0 of DAT_0003c022; if clear, it masks DAT_0003c58b and
 *   DAT_0003c4d2 and zeros DAT_0003c041. It then calls compute_flagged_offset_values,
 *   copies DAT_0003c043/44 to DAT_0003c070/71, zeros DAT_0003c498/99, and finally calls
 *   clamp_two_byte_counters, update_status_flags_000f41ac, and
 *   clear_flag_if_conditions_met. The specific roles of the globals and callees are
 *   unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void reset_state_and_call_helpers(void)

{
  if ((IO8(0x3c022) & 1) == 0) {
    IO8(0x3c58b) = IO8(0x3c58b) & 0xfe;
    IO8(0x3c4d2) = IO8(0x3c4d2) & 0x7f;
    IO8(0x3c041) = 0;
  }
  compute_flagged_offset_values();
  IO8(0x3c070) = IO8(0x3c043);
  IO8(0x3c071) = IO8(0x3c044);
  IO8(0x3c498) = 0;
  IO8(0x3c499) = 0;
  clamp_two_byte_counters();
  update_status_flags_000f41ac();
  clear_flag_if_conditions_met();
  return;
}
