/* @k10d update_global_state_flags @ 0x000de3ce
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Updates multiple global flag variables and calls helper functions based on the input
 *   parameter and current state.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1, then invokes two
 *   unnamed helpers. It modifies several global flag variables (DAT_0003c804, DAT_0003f55e,
 *   DAT_0003c07e) based on bit tests. Depending on the value of DAT_0003c8c8, it either
 *   calls update_status_flags_and_counters_000de274 or sets DAT_0003c800 to one of three
 *   values (0x42, 0x22, 0x82) and calls dispatch_state_machine_000de49c. Finally, it clears
 *   several other global variables.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_global_state_flags(int param_1)

{
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  increment_capped_counter();
  toggle_bit6_based_on_counter();
  if ((IO8(0x3c804) & 2) == 0) {
    IO8(0x3c804) = IO8(0x3c804) | 2;
    if ((IO8(0x3f55e) & 8) == 0) {
      IO8(0x3f55e) = IO8(0x3f55e) & 0xcf;
    }
    else {
      IO8(0x3f55e) = IO8(0x3f55e) | 0x10;
      IO8(0x3c07e) = IO8(0x3c07e) | 0x40;
    }
  }
  if (IO8(0x3c8c8) == '\x01') {
    update_status_flags_and_counters_000de274(param_1);
  }
  else {
    if ((IO8(0x3f55e) & 0x10) == 0) {
      IO8(0x3c800) = 0x42;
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
  }
  IO8(0x3f55f) = 0;
  IO8(0x3f54e) = 0;
  IO8(0x3c80f) = IO8(0x3c80f) & 0xf;
  return;
}
