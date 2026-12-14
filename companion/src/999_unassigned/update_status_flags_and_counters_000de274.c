/* @k10d update_status_flags_and_counters_000de274 @ 0x000de274
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a set of global status flags and counters based on threshold comparisons and
 *   bit tests.
 * summary:
 *   The function calls unsigned_divide with an offset from param_1, then invokes
 *   increment_capped_counter and toggle_bit6_based_on_counter. It manipulates bits in
 *   DAT_0003c804 and DAT_0003c80f, and increments counters DAT_0003f55f and DAT_0003f54e if
 *   they are below thresholds stored in DAT_0003f3bd, DAT_0003f3bc, DAT_0003f3be, and
 *   DAT_0003f3bf. It also updates DAT_0003c800 based on DAT_0003c80e and DAT_0003f368, and
 *   calls clear_seven_byte_block and dispatch_state_machine_000de49c.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_status_flags_and_counters_000de274(int param_1)

{
  byte bVar1;
  
  IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  increment_capped_counter();
  toggle_bit6_based_on_counter();
  IO8(0x3f55e) = IO8(0x3f55e) | 1;
  bVar1 = IO8(0x3c804) | 4;
  if (IO16(0x3c89e) < 10) {
    bVar1 = IO8(0x3c804) & 0xfb;
  }
  IO8(0x3c804) = bVar1;
  if (IO16(0x3c89e) != 0xffff) {
    IO16(0x3c89e) = IO16(0x3c89e) + 1;
  }
  if ((IO8(0x3c1ed) & 2) == 0) {
    IO8(0x3f55f) = 0;
    IO8(0x3c80f) = IO8(0x3c80f) & 0xdf;
  }
  else if (IO8(0x3f3bd) < IO8(0x3f55f)) {
    IO8(0x3c80f) = IO8(0x3c80f) & 0xdf;
  }
  else {
    IO8(0x3f55f) = IO8(0x3f55f) + 1;
    if (IO8(0x3f3bc) <= IO8(0x3f55f)) {
      IO8(0x3c80f) = IO8(0x3c80f) | 0x20;
    }
  }
  bVar1 = IO8(0x2);
  if ((bVar1 & 1) == 0) {
    if (IO8(0x3f3bf) < IO8(0x3f54e)) {
      IO8(0x3c80f) = IO8(0x3c80f) & 0xef;
    }
    else {
      IO8(0x3f54e) = IO8(0x3f54e) + 1;
      if (IO8(0x3f3be) < IO8(0x3f54e)) {
        IO8(0x3c80f) = IO8(0x3c80f) | 0x10;
      }
    }
  }
  else {
    IO8(0x3f54e) = 0;
    IO8(0x3c80f) = IO8(0x3c80f) & 0xef;
  }
  if (IO8(0x3f368) < IO8(0x3c80e)) {
    if ((IO8(0x3c804) & 1) == 0) {
      IO8(0x3c800) = 0x12;
    }
    else {
      IO8(0x3c800) = 0x82;
    }
  }
  else {
    IO8(0x3c80e) = IO8(0x3c80e) + 1;
    IO8(0x3c800) = 0x82;
    clear_seven_byte_block();
  }
  if ((IO8(0x3c804) & 0x20) == 0) {
    IO8(0x3c800) = IO8(0x3c800) & 0xf9 | 1;
  }
  dispatch_state_machine_000de49c();
  IO8(0x3f55e) = IO8(0x3f55e) & 0xfe;
  IO8(0x3c804) = IO8(0x3c804) & 0xf9;
  return;
}
