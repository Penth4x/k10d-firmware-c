/* @k10d compute_clamped_offset_value_000c3d94 @ 0x000c3d94
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes a value from global state, conditionally adjusts it, clamps it, and stores the
 *   result via a helper function.
 * summary:
 *   The function calculates a base value from DAT_0003c566 and DAT_0003c576, passing it
 *   through clamp_value_to_range_000d9ac0. It conditionally adds an offset derived from
 *   update_mode_indexed_state if specific bits in DAT_0003c127 and DAT_0003c101 are set.
 *   The final result is clamped to a maximum of 0x74 and passed again to
 *   clamp_value_to_range_000d9ac0 before being stored in DAT_0003c572.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_clamped_offset_value_000c3d94(void)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  if ((uint)(IO8(0x3c566) + 0x4c) < (uint)IO8(0x3c576)) {
    uVar1 = 0;
  }
  else {
    uVar1 = (IO8(0x3c566) + 0x4c) - (uint)IO8(0x3c576);
  }
  IO8(0x3c572) = (signed char)(uVar1 >> 1) + IO8(0x3c576) + -8;
  IO8(0x3c572) = clamp_value_to_range_000d9ac0(IO8(0x3c572),0x58,0x6c);
  if ((((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c101).b5 == 0))) && (0x2f < IO8(0x3c566))) {
    iVar2 = update_mode_indexed_state();
    iVar2 = (0x30 - iVar2) / 2;
    if ((BITS8(0x3c580).b4 == 0)) {
      if (iVar2 < 0) {
        iVar2 = 0;
      }
      else if (0x10 < iVar2) {
        iVar2 = 0x10;
      }
    }
    else {
      iVar2 = 0;
    }
  }
  IO8(0x3c572) = IO8(0x3c572) + (signed char)iVar2;
  if (0x74 < IO8(0x3c572)) {
    IO8(0x3c572) = 0x74;
  }
  IO8(0x3c572) = clamp_value_to_range_000d9ac0(IO8(0x3c572),IO8(0x3c576),IO8(0x3c577));
  return;
}
