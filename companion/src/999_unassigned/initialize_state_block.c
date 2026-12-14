/* @k10d initialize_state_block @ 0x000de17e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Initializes a block of state variables and calls setup routines based on a mode flag.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1 and stores the result in
 *   DAT_0003c884. It then calls two initialization functions (increment_capped_counter,
 *   toggle_bit6_based_on_counter) and clears DAT_0003c89e. Depending on the value of
 *   DAT_0003c8c8, it either calls update_status_flags_and_counters_000de274 or performs a
 *   series of state updates involving bit manipulations on DAT_0003c80f and DAT_0003c800,
 *   followed by calls to clamp_and_store_short_value, compute_scaled_values,
 *   toggle_bit0_from_bit1, dispatch_state_machine_000de49c, and
 *   copy_three_words_if_flag_clear.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_state_block(int param_1)

{
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  increment_capped_counter();
  toggle_bit6_based_on_counter();
  IO16(0x3c89e) = 0;
  if (IO8(0x3c8c8) == '\x01') {
    update_status_flags_and_counters_000de274(param_1);
  }
  else {
    IO16(0x3c80c) = IO16(0x3c806);
    clamp_and_store_short_value();
    if ((IO8(0x3c396) & 0x80) != 0) {
      IO16(0x3c808) = 100;
    }
    IO8(0x3c80f) = IO8(0x3c80f) & 0xfc | IO8(0x3c3a5) & 3;
    compute_scaled_values();
    IO8(0x3c80e) = 0;
    toggle_bit0_from_bit1();
    if ((IO8(0x3f55e) & 0x10) == 0) {
      IO8(0x3c800) = 2;
    }
    else if (((IO8(0x3c394) & 1) == 0) && ((IO8(0x3c07e) & 0x40) == 0)) {
      IO8(0x3c800) = 0x22;
    }
    else {
      IO8(0x3c800) = 0x82;
    }
    if ((IO8(0x3c804) & 0x20) == 0) {
      IO8(0x3c800) = IO8(0x3c800) & 0xfd | 1;
    }
    dispatch_state_machine_000de49c();
    copy_three_words_if_flag_clear();
  }
  return;
}
