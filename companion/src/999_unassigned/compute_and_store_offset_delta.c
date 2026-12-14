/* @k10d compute_and_store_offset_delta @ 0x000cde6e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a clamped 16-bit difference between two globals and passes it to a helper.
 * summary:
 *   Reads _DAT_000000d8 and _DAT_000000e8, extracts the high byte of the former, subtracts
 *   the latter, and adds 32000 if the result is negative. It then sets DAT_000000ec to
 *   0x61, masks _DAT_000000e8 to 24 bits, sets bit 1 of DAT_000000ed, and calls
 *   accumulate_and_flush_counters with the computed value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t compute_and_store_offset_delta(void)

{
  ushort uVar1;
  byte bVar2;
  uint uVar3;
  undefined4 uVar4;
  int iVar5;
  
  uVar1 = IO16(0xd8);
  uVar3 = uVar1 + 0x180 & 0xff00;
  uVar1 = IO16(0xe8);
  iVar5 = uVar3 - uVar1;
  if (iVar5 < 0) {
    iVar5 = iVar5 + 32000;
  }
  IO16(0xec) = 0x61;
  if (32000 < uVar3) {
    uVar3 = uVar3 - 32000;
  }
  IO16(0xe8) = (short)uVar3;
  bVar2 = IO8(0xed);
  IO8(0xed) = bVar2 | 2;
  uVar4 = accumulate_and_flush_counters(iVar5);
  return uVar4;
}
