/* @k10d update_dat_0003c564 @ 0x000c3ac4
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Copies DAT_0003c571 into DAT_0003c564, or recomputes it via two callees when bit 3 of
 *   DAT_0003c127 is set.
 * summary:
 *   Unconditionally assigns DAT_0003c571 to DAT_0003c564. If bit 3 of DAT_0003c127 is set,
 *   it calls compute_signed_offset_value_000c66f6(1) and then
 *   clamp_value_and_set_flags_000c6682 with that result plus DAT_0003c570 and DAT_0003c571,
 *   storing the final value into DAT_0003c564. No MMIO or known kernel primitives are
 *   touched; the role of the DAT globals is not revealed by this code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_dat_0003c564(void)

{
  undefined4 uVar1;
  
  IO8(0x3c564) = IO8(0x3c571);
  if ((BITS8(0x3c127).b3 != 0)) {
    uVar1 = compute_signed_offset_value_000c66f6(1);
    IO8(0x3c564) = clamp_value_and_set_flags_000c6682(uVar1,IO8(0x3c570),IO8(0x3c571));
  }
  return;
}
