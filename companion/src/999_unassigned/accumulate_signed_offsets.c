/* @k10d accumulate_signed_offsets @ 0x000ce2b4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sums two conditionally-signed offset values into a signed accumulator and stores the
 *   result and its absolute value.
 * summary:
 *   Reads a base value from DAT_0003cc30 and applies two gated corrections. The first
 *   correction, enabled by bit 5 of DAT_0003ce05, calls clamp_shifted_value_to_16_bits and
 *   negates the result if bit 5 of DAT_0003ce02 is set. The second correction, enabled by
 *   bit 6 of DAT_0003f282, calls clamp_product_to_16bit_000ce692, updates DAT_0003ce54 with
 *   a clamped value, and adds another clamp_shifted_value_to_16_bits result minus
 *   DAT_0003f2d6 (with a zero-to-one guard) to the accumulator. The final signed sum is
 *   written to DAT_0003ce60 and its absolute value to DAT_0003cc30.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_signed_offsets(void)

{
  uint uVar1;
  short sVar3;
  int iVar2;
  uint uVar4;
  
  uVar4 = (uint)IO16(0x3cc30);
  if (IO16(0x3cbf0) < 0) {
    uVar4 = -uVar4;
  }
  if ((IO8(0x3ce05) & 0x20) != 0) {
    uVar1 = clamp_shifted_value_to_16_bits((uint)IO16(0x3ce2c));
    if ((IO8(0x3ce02) & 0x20) != 0) {
      uVar1 = -uVar1;
    }
    uVar4 = uVar4 + uVar1;
  }
  if ((IO8(0x3f282) & 0x40) != 0) {
    sVar3 = clamp_product_to_16bit_000ce692(IO16(0x3ce34),IO16(0x3ce56) & 0x7fff);
    if ((short)IO16(0x3ce56) < 0) {
      sVar3 = -sVar3;
    }
    IO16(0x3ce54) = IO16(0x3ce54) - sVar3;
    if ((int)((uint)IO16(0x3ce54) + (uint)IO16(0x3cd5a) * -2) < (int)(uint)IO16(0x3cd5a)) {
      IO16(0x3ce54) = IO16(0x3cd5a);
    }
    uVar1 = clamp_shifted_value_to_16_bits((uint)IO16(0x3f2d4));
    iVar2 = uVar1 - IO16(0x3f2d6);
    if (iVar2 == 0) {
      iVar2 = 1;
    }
    IO16(0x3ce52) = (undefined2)iVar2;
    uVar4 = uVar4 + iVar2;
  }
  IO16(0x3ce60) = (short)uVar4;
  if ((int)uVar4 < 0) {
    uVar4 = -uVar4;
  }
  IO16(0x3cc30) = (short)uVar4;
  return;
}
