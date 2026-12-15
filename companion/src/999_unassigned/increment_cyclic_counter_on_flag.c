/* @k10d increment_cyclic_counter_on_flag @ 0x000c7534
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments a 3-state counter in DAT_0003c49b when DAT_0003c035 bit 3 is clear and
 *   DAT_0003c4d5 bit 0 is set, otherwise clears that bit.
 * summary:
 *   The function reads DAT_0003c49b as a counter. If bit 3 of DAT_0003c035 is clear, it
 *   checks bit 0 of DAT_0003c4d5; if clear, it sets bit 0 and increments the counter,
 *   wrapping to 0 if it exceeds 2. If bit 3 of DAT_0003c035 is set, it clears bit 0 of
 *   DAT_0003c4d5. The updated counter is stored back to DAT_0003c49b. No callees are
 *   invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void increment_cyclic_counter_on_flag(void)

{
  uint uVar1;
  
  uVar1 = (uint)IO8(0x3c49b);
  if ((BITS8(0x3c035).b3 == 0)) {
    if ((BITS8(0x3c4d5).b0 == 0)) {
      BITS8(0x3c4d5).b0 = 1;
      uVar1 = uVar1 + 1;
      if (2 < uVar1) {
        uVar1 = 0;
      }
    }
  }
  else {
    BITS8(0x3c4d5).b0 = 0;
  }
  IO8(0x3c49b) = (signed char)uVar1;
  return;
}
