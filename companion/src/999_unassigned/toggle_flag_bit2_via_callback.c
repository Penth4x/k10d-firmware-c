/* @k10d toggle_flag_bit2_via_callback @ 0x000c7586
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Toggles bit 2 of DAT_0003c4d5 based on bit 0 of DAT_0003c035, invoking a callback if
 *   setting the bit.
 * summary:
 *   Checks bit 0 of DAT_0003c035. If clear, it sets bit 2 of DAT_0003c4d5 if not already
 *   set, and calls a function pointer from a table at PTR_LAB_000fa130 indexed by
 *   DAT_0003c49b with argument 1. If bit 0 of DAT_0003c035 is set, it clears bit 2 of
 *   DAT_0003c4d5. No other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void toggle_flag_bit2_via_callback(void)

{
  if ((BITS8(0x3c035).b0 == 0)) {
    if ((BITS8(0x3c4d5).b2 == 0)) {
      BITS8(0x3c4d5).b2 = 1;
      (*(code *)TBL_000fa130[IO8(0x3c49b)])(1);
    }
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xfb;
  }
  return;
}
