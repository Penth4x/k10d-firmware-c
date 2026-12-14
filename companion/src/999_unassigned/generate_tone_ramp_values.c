/* @k10d generate_tone_ramp_values @ 0x000d0bc6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Fills an array with a linearly interpolated ramp of 16-bit values based on a global
 *   counter and slope parameters.
 * summary:
 *   The function iterates param_1 times, waiting for bit 6 of DAT_00000079 to be set before
 *   clearing it and computing a value. It calculates a slope-adjusted increment using a
 *   counter difference (DAT_0000007e) and a multiplier (DAT_0003cfaa), clamps the result to
 *   a maximum (DAT_0003f252), and writes it to the output array. The multiplier changes at
 *   specific indices defined by DAT_0003cfc5 and DAT_0003cfc6, creating a piecewise linear
 *   ramp.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void generate_tone_ramp_values(uint param_1,ushort *param_2)

{
  uint uVar1;
  byte bVar2;
  ushort uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  int iVar10;
  ushort uVar11;
  byte *pbVar12;
  byte *pbVar13;
  uint uVar14;
  
  uVar3 = IO16(0x3f252);
  uVar9 = (uint)IO16(0x3f252);
  uVar8 = (uint)IO16(0x3cfaa);
  uVar14 = (uint)IO16(0x3cfa8);
  bVar2 = IO8(0x79);
  IO8(0x79) = bVar2 & 0x7f;
  bVar2 = IO8(0x79);
  IO8(0x79) = bVar2 & 0xbf;
  uVar4 = (uint)IO8(0x3cfc5);
  uVar5 = (uint)IO8(0x3cfc6);
  uVar6 = (uint)IO16(0x3cfac);
  uVar7 = (uint)IO16(0x3cfae);
  pbVar13 = (byte *)(IO32(0x3cfcc));
  do {
    do {
      bVar2 = IO8(0x79);
    } while ((bVar2 & 0x40) == 0);
    bVar2 = IO8(0x79);
    IO8(0x79) = bVar2 & 0xbf;
    uVar11 = IO16(0x7e);
    iVar10 = ((uVar11 ^ 0xffffffff) & 0x3ff) - uVar14;
    if (iVar10 < 1) {
      uVar11 = 0;
    }
    else {
      pbVar12 = pbVar13 + 1;
      uVar1 = (uint)*pbVar13 * iVar10 * uVar8;
      pbVar13 = pbVar12;
      uVar11 = (ushort)(uVar1 >> 0x10);
      if (uVar9 < uVar1 >> 0x10) {
        uVar11 = uVar3;
      }
    }
    *param_2 = uVar11;
    param_2 = param_2 + 1;
    param_1 = param_1 - 1;
    if (param_1 == uVar4) {
      uVar8 = uVar6;
    }
    if (param_1 == uVar5) {
      uVar8 = uVar7;
    }
  } while (param_1 != 0);
  return;
}
