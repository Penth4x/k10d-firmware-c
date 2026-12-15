/* @k10d compute_clamped_level_and_scaled_byte @ 0x000ccf84
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Derives a clamped 0-5 level from a counter and stores a scaled byte using a lookup
 *   table and a selected multiplier.
 * summary:
 *   Gated by bit 2 of DAT_0003ce00, the function subtracts 0x44 from DAT_0003c576, clamps
 *   the result to 0-5, and forces it to 3 if either of the low two bits of DAT_0003c127 is
 *   set. It selects a multiplier from DAT_0003f2c2 or DAT_0003f1b1 based on bit 4 of
 *   DAT_0003ce07, defaults to 0x20 if zero, and stores the level in DAT_0003ce68 and
 *   DAT_0003cef2. The scaled result is stored in DAT_0003ce12 using a lookup table at
 *   offset 0xfae48.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void compute_clamped_level_and_scaled_byte(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  if ((BITS8(0x3ce00).b2 == 0)) {
    uVar2 = IO8(0x3c576) - 0x44;
    if ((int)uVar2 < 0) {
      uVar2 = 0;
    }
    uVar2 = uVar2 >> 3;
    if (5 < uVar2) {
      uVar2 = 5;
    }
    if (((BITS8(0x3c127).b1 != 0)) || ((BITS8(0x3c127).b0 != 0))) {
      uVar2 = 3;
    }
    IO8(0x3ce68) = (undefined1)uVar2;
    bVar1 = IO8(0x3f2c2);
    if ((BITS8(0x3ce07).b4 != 0)) {
      bVar1 = IO8(0x3f1b1);
    }
    uVar3 = (uint)bVar1;
    if (uVar3 == 0) {
      uVar3 = 0x20;
    }
    IO8(0x3ce12) = (undefined1)(*(byte *)(uVar2 + 0xfae48) * uVar3 >> 5);
    IO8(0x3cef2) = IO8(0x3ce68);
  }
  return;
}
