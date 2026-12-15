/* @k10d compute_signed_delta_pair @ 0x000ed19e
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a signed difference between two 16-bit values and stores the result and sign
 *   in adjacent globals.
 * summary:
 *   Calls FUN_000ed26e first. Then branches on bit 0 of DAT_0003c066. In one branch it
 *   stores DAT_0003c02d into DAT_0003c244 and computes DAT_0003c248 as (DAT_0003c240 -
 *   DAT_0003c02d) if non-negative, else 0. In the other branch it stores DAT_0003c02d into
 *   DAT_0003c246 and computes DAT_0003c24a as (DAT_0003c242 - DAT_0003c02d) if non-
 *   negative, else 0. The role of the DAT globals is not determinable from the pseudocode
 *   alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_signed_delta_pair(void)

{
  FUN_000ed26e();
  if ((BITS8(0x3c066).b0 == 0)) {
    IO8(0x3c244) = IO8(0x3c02d);
    IO8(0x3c248) = '\0';
    if (IO8(0x3c02d) <= IO8(0x3c240)) {
      IO8(0x3c248) = IO8(0x3c240) - IO8(0x3c02d);
    }
  }
  else {
    IO8(0x3c246) = IO8(0x3c02d);
    if (IO8(0x3c242) < IO8(0x3c02d)) {
      IO8(0x3c24a) = '\0';
    }
    else {
      IO8(0x3c24a) = IO8(0x3c242) - IO8(0x3c02d);
    }
  }
  return;
}
