/* @k10d compute_and_store_two_byte_result @ 0x000c65ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Computes a value via two helper calls, sets bits in a flag word based on status bits,
 *   and stores the results in two adjacent bytes.
 * summary:
 *   The function selects an input value (0xa4 or DAT_0003c571) based on bit 0 of
 *   DAT_0003c58b. It passes this to clamp_value_with_offset, then the result to
 *   FUN_000c66b0. Depending on bits 2 and 3 of DAT_0003c58a, it sets bit 6 or 7 of
 *   DAT_0003c4d7 and calls clamp_value_and_set_flags_000c6682 with the intermediate results
 *   and constant 0x1c. Finally, it stores the low bytes of the last two return ae_values into
 *   DAT_0003c565 and DAT_0003c564.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_and_store_two_byte_result(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined1 uVar3;
  
  uVar3 = IO8(0x3c571);
  if ((BITS8(0x3c58b).b0 == 0)) {
    uVar3 = 0xa4;
  }
  uVar1 = clamp_value_with_offset(uVar3);
  uVar2 = FUN_000c66b0(uVar1);
  if ((BITS8(0x3c58a).b2 == 0)) {
    if ((BITS8(0x3c58a).b3 != 0)) {
      IO8(0x3c4d7) = IO8(0x3c4d7) | 0x40;
      uVar1 = clamp_value_and_set_flags_000c6682(uVar2,0x1c,uVar3);
    }
  }
  else {
    IO8(0x3c4d7) = IO8(0x3c4d7) | 0x80;
    uVar1 = clamp_value_and_set_flags_000c6682(uVar2,0x1c,uVar3);
  }
  IO8(0x3c565) = (signed char)uVar2;
  IO8(0x3c564) = (signed char)uVar1;
  return;
}
