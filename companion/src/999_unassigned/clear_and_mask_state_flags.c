/* @k10d clear_and_mask_state_flags @ 0x000f3260
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets several DAT globals to zero and applies specific bit masks to others.
 * summary:
 *   Calls clear_status_flag_bytes_000f329e, then sets DAT_0003c041 and DAT_0003c49a to 0.
 *   Masks DAT_0003c4d7 with 0x3f and DAT_0003c410 with 1 before ORing with 0x2c. Calls
 *   clear_byte_range_at_0x3c390 and sets DAT_0003c411 to 0. The specific roles of these DAT
 *   globals are not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_and_mask_state_flags(void)

{
  clear_status_flag_bytes_000f329e();
  IO8(0x3c041) = 0;
  IO8(0x3c49a) = 0;
  IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
  clear_byte_range_at_0x3c390();
  IO8(0x3c410) = IO8(0x3c410) & 1 | 0x2c;
  IO8(0x3c411) = 0;
  return;
}
