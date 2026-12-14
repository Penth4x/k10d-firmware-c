/* @k10d clear_three_status_bits @ 0x000e3650
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears specific bits in three global state variables and conditionally calls a helper.
 * summary:
 *   The function calls set_bits_4_and_5_of_global_000e36dc, then clears bit 2 of
 *   DAT_0003c038, bit 0 of DAT_0003c086, and bit 1 of DAT_0003c41d. It then calls
 *   clear_state_flags_and_notify and, if bit 5 of DAT_0003c1eb is clear, calls
 *   update_flag_and_notify. The specific roles of the DAT globals and callees are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_three_status_bits(void)

{
  set_bits_4_and_5_of_global_000e36dc();
  IO8(0x3c038) = IO8(0x3c038) & 0xe7;
  IO8(0x3c086) = IO8(0x3c086) & 0xfe;
  IO8(0x3c41d) = IO8(0x3c41d) & 0xde;
  clear_state_flags_and_notify();
  if ((IO8(0x3c1eb) & 0x20) == 0) {
    update_flag_and_notify();
  }
  return;
}
