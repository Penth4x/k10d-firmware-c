/* @k10d accumulate_four_sample_values @ 0x000d0c5c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reads four 10-bit values from a buffer, sums them, and stores the average into a global
 *   variable.
 * summary:
 *   The function waits for a flag bit (0x40) in DAT_00000079 to be set before reading each
 *   of four consecutive ushort values from param_1. Each value is masked to 10 bits (0x3ff)
 *   and inverted (XOR 0xffff) before being added to a running sum. After the loop, if bit 6
 *   of DAT_0003f285 is set, the sum is right-shifted by 2 (divided by 4) and stored in
 *   _DAT_0003cfa8; otherwise, _DAT_0003cfa8 is cleared to 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_four_sample_values(ushort *param_1)

{
  byte bVar1;
  ushort uVar2;
  short sVar3;
  uint uVar4;
  
  sVar3 = 4;
  uVar4 = 0;
  if ((IO8(0x3ce09) & 0x80) == 0) {
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0x7f;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
  }
  do {
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xbf;
    uVar2 = IO16(0x7e);
    *param_1 = (uVar2 ^ 0xffff) & 0x3ff;
    uVar4 = uVar4 + *param_1 & 0xffff;
    sVar3 = sVar3 + -1;
    param_1 = param_1 + 1;
  } while (sVar3 != 0);
  if ((IO8(0x3f285) & 0x40) == 0) {
    IO16(0x3cfa8) = 0;
  }
  else {
    IO16(0x3cfa8) = (undefined2)((int)uVar4 >> 2);
  }
  return;
}
