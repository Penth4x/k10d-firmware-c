/* @k10d clear_flags_and_dispatch @ 0x000c867c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in two global byte variables and calls one of three subroutines
 *   based on two other global flags.
 * summary:
 *   The function masks DAT_0003c410 with 0xbf and DAT_0003c4db with 0xed, then zeroes
 *   DAT_0003c4a6. It checks DAT_0003c3c8 and DAT_0003c3ac to select which of three callees
 *   (compute_and_store_offset, compute_aligned_offset_and_call, or
 *   compute_clamped_offset_value_000c8826) to invoke. Finally, it copies the value of
 *   DAT_0003c484 into DAT_0003c485.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flags_and_dispatch(void)

{
  IO8(0x3c410) = IO8(0x3c410) & 0xbf;
  IO8(0x3c4db) = IO8(0x3c4db) & 0xed;
  IO8(0x3c4a6) = 0;
  if (IO8(0x3c3c8) == '\0') {
    compute_and_store_offset(__frv_reg_unset(4));
  }
  else if (IO8(0x3c3ac) == '\0') {
    compute_aligned_offset_and_call(__frv_reg_unset(4));
  }
  else {
    compute_clamped_offset_value_000c8826(__frv_reg_unset(4));
  }
  IO8(0x3c485) = IO8(0x3c484);
  return;
}
