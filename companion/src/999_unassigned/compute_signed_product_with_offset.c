/* @k10d compute_signed_product_with_offset @ 0x000d1e3a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a signed 16-bit result by multiplying an absolute value with a coefficient
 *   and adjusting by a signed offset.
 * summary:
 *   The function takes the absolute value of a 16-bit input (_DAT_0003cbf0), multiplies it
 *   by a coefficient (_DAT_0003cd44) with 8-bit scaling, and stores the result in
 *   _DAT_0003cc66. It then computes a secondary adjustment value based on a signed offset
 *   derived from _DAT_0003c105/_DAT_0003c106 and _DAT_0003cd46, clamps it to 0xffff, and
 *   adds or subtracts it from the primary product based on sign bits to produce a final
 *   16-bit value in _DAT_0003cc30. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_signed_product_with_offset(void)

{
  uint uVar1;
  int iVar2;
  uint uVar3;
  
  IO16(0x3cc26) = IO16(0x3cbf0);
  if ((short)IO16(0x3cbf0) < 0) {
    IO16(0x3cc26) = -IO16(0x3cbf0);
  }
  uVar3 = (uint)IO16(0x3cc26) * (uint)IO16(0x3cd44) >> 8;
  IO16(0x3cc66) = (short)((uint)IO16(0x3cc26) * (uint)IO16(0x3cd44) >> 8);
  IO16(0x3cc68) = 0;
  uVar1 = 0;
  if (((IO8(0x3ce00) & 1) != 0) && (uVar1 = (uint)(IO8(0x3c105) >> 5), (IO8(0x3c106) & 0x80) != 0))
  {
    uVar1 = -uVar1;
  }
  IO8(0x3cbd3) = IO8(0x3cbd3) & 0x7f;
  iVar2 = IO8(0x3cd46) + uVar1 + -7;
  if ((int)(IO8(0x3cd46) + uVar1) < 7) {
    iVar2 = -iVar2;
    IO8(0x3cbd3) = IO8(0x3cbd3) | 0x80;
  }
  if (iVar2 != 0) {
    uVar1 = uVar3 * uVar3 * iVar2 >> 0xf;
    if (0xffff < uVar1) {
      uVar1 = 0xffff;
    }
    IO16(0x3cc68) = (undefined2)uVar1;
    if ((uint)(int)(short)IO16(0x3cbf0) >> 0x1f == (uint)(-1 < (signed char)IO8(0x3cbd3))) {
      uVar3 = uVar3 - uVar1;
    }
    else {
      uVar3 = uVar3 + uVar1;
    }
  }
  IO16(0x3cc30) = (short)uVar3;
  return;
}
