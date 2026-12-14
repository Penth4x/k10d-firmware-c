/* @k10d accumulate_threshold_offsets @ 0x000c0dc8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sums a variable number of offsets from param_1 based on comparisons of DAT_0003f503
 *   against a table of thresholds.
 * summary:
 *   The function compares the value at DAT_0003f503 against a series of threshold values
 *   stored in DAT_0003c520 through DAT_0003c52f. Depending on whether the value is less
 *   than or greater than each threshold, it accumulates corresponding offsets from the
 *   array pointed to by param_1 into iVar1 and sets bits in the status words DAT_0003c5a3
 *   and DAT_0003c5a4. If the count of 'greater than' conditions (uVar2) exceeds 1, it calls
 *   unsigned_divide with the accumulated sum and a calculated size (0x10 - uVar2). The
 *   result of unsigned_divide is stored in _DAT_0003c5a0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_threshold_offsets(int *param_1)

{
  int iVar1;
  uint uVar2;
  
  IO8(0x3c5a3) = 0;
  IO8(0x3c5a4) = 0;
  if ((int)(uint)IO16(0x3c5a0) >> 2 <= (int)(IO8(0x3c576) - 0xc)) {
    IO8(0x3c5a3) = IO8(0x3c520) <= IO8(0x3f503);
    iVar1 = *param_1;
    if (IO8(0x3f503) < IO8(0x3c521)) {
      iVar1 = iVar1 + param_1[1];
    }
    IO8(0x3c5a4) = IO8(0x3f503) >= IO8(0x3c521);
    uVar2 = (uint)(IO8(0x3c521) <= IO8(0x3f503));
    if (IO8(0x3c522) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 2;
    }
    iVar1 = iVar1 + param_1[2];
    if (IO8(0x3f503) < IO8(0x3c523)) {
      iVar1 = iVar1 + param_1[3];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 2;
    }
    if (IO8(0x3c524) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 4;
    }
    if (IO8(0x3c525) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 4;
    }
    if (IO8(0x3c526) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 8;
    }
    if (IO8(0x3c527) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 8;
    }
    iVar1 = iVar1 + param_1[4] + param_1[5] + param_1[6] + param_1[7];
    if (IO8(0x3f503) < IO8(0x3c528)) {
      iVar1 = iVar1 + param_1[8];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x10;
    }
    if (IO8(0x3f503) < IO8(0x3c529)) {
      iVar1 = iVar1 + param_1[9];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x10;
    }
    if (IO8(0x3f503) < IO8(0x3c52a)) {
      iVar1 = iVar1 + param_1[10];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x20;
    }
    if (IO8(0x3f503) < IO8(0x3c52b)) {
      iVar1 = iVar1 + param_1[0xb];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x20;
    }
    if (IO8(0x3f503) < IO8(0x3c52c)) {
      iVar1 = iVar1 + param_1[0xc];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x40;
    }
    if (IO8(0x3f503) < IO8(0x3c52d)) {
      iVar1 = iVar1 + param_1[0xd];
    }
    else {
      uVar2 = uVar2 + 1;
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x40;
    }
    if (IO8(0x3c52e) <= IO8(0x3f503)) {
      IO8(0x3c5a3) = IO8(0x3c5a3) | 0x80;
    }
    if (IO8(0x3c52f) <= IO8(0x3f503)) {
      IO8(0x3c5a4) = IO8(0x3c5a4) | 0x80;
    }
    if (1 < uVar2) {
      IO16(0x3c5a0) = unsigned_divide(iVar1 + param_1[0xe] + param_1[0xf],0x10 - uVar2);
    }
  }
  return;
}
