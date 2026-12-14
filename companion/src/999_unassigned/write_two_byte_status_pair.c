/* @k10d write_two_byte_status_pair @ 0x000d57a4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Writes a computed value to DAT_00000050 and a mode flag to DAT_00000056, then waits for
 *   bit 2 of DAT_00000057.
 * summary:
 *   The function branches on the low two bits of DAT_00000484. In one path it stores a
 *   clamped offset derived from param_1 into DAT_00000050 and sets DAT_00000056 to 0x13,
 *   then polls DAT_00000057 for bit 2 and clears it. In the other path it stores a
 *   shifted/clamped value into DAT_00000050, sets DAT_00000056 to 3, and polls DAT_00000057
 *   for bit 2 without clearing it. No callees are invoked.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void write_two_byte_status_pair(uint param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  short sVar4;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    if (param_1 < 6) {
      sVar4 = 0;
    }
    else {
      sVar4 = (short)param_1 + -4;
    }
    IO16(0x50) = sVar4;
    IO16(0x56) = 0;
    IO16(0x56) = 0x413;
    do {
      bVar1 = IO8(0x57);
    } while ((bVar1 & 4) == 0);
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfb;
  }
  else {
    uVar2 = param_1 + 1 >> 1;
    iVar3 = uVar2 - 0x18;
    if (uVar2 < 0x18 || iVar3 == 0) {
      iVar3 = 0;
    }
    IO16(0x50) = (short)iVar3;
    IO16(0x56) = 0;
    IO16(0x56) = 3;
  }
  do {
    bVar1 = IO8(0x57);
  } while ((bVar1 & 4) == 0);
  return;
}
