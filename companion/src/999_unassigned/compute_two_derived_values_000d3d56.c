/* @k10d compute_two_derived_values_000d3d56 @ 0x000d3d56
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Computes two 16-bit values from global state and passes them to a helper function.
 * summary:
 *   The function reads flags and data from the 0x0003c1xx region. It performs arithmetic
 *   operations involving multiplication, shifting, and addition to derive two 16-bit values
 *   stored at 0x0003cc70 and 0x0003cc72. It also stores offsets at 0x0003cc78 and
 *   0x0003cc7a. Finally, it calls apply_signed_offset_pair twice with pointers to the
 *   computed values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void compute_two_derived_values_000d3d56(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  if ((BITS8(0x3ce00).b0 != 0)) {
    if ((IO8(0x3c101) & 4) == 0) {
      uVar2 = 1;
    }
    else if ((IO8(0x3c101) & 0x20) == 0) {
      uVar2 = IO8(0x3c102) & 7;
    }
    else {
      uVar2 = 7;
    }
    bVar1 = ((uint8_t *)&DAT_000fb304)[uVar2];
    uVar2 = (uint)bVar1;
    uVar4 = IO8(0x3c104) & 0xf;
    uVar3 = 3 - ((IO8(0x3c106) & 0x60) >> 5);
    if ((BITS8(0x3c581).b5 == 0)) {
      IO16(0x3cc70) =
           ((short)(uVar2 * 3 >> (uVar3 & 0x1f)) + 0x40) -
           ((short)(uVar2 * uVar4 >> (uVar3 & 0x1f)) + (short)((IO8(0x3c104) & 0xf0) >> 1));
    }
    else {
      IO16(0x3cc70) =
           ((ushort)bVar1 * 3 + 0x40) - ((IO8(0x3c106) & 0x1f) * 4 + (ushort)bVar1 * (short)uVar4);
    }
    IO16(0x3cc78) = (IO8(0x3c105) & 0x1f) << 3;
    uVar4 = IO8(0x3c115) & 0xf;
    uVar3 = 3 - ((IO8(0x3c117) & 0x60) >> 5);
    if ((BITS8(0x3c581).b5 == 0)) {
      IO16(0x3cc72) =
           ((short)(uVar2 * 3 >> (uVar3 & 0x1f)) + 0x40) -
           ((short)(uVar2 * uVar4 >> (uVar3 & 0x1f)) + (short)((IO8(0x3c115) & 0xf0) >> 1));
    }
    else {
      IO16(0x3cc72) =
           ((ushort)bVar1 * 3 + 0x40) - ((IO8(0x3c117) & 0x1f) * 4 + (ushort)bVar1 * (short)uVar4);
    }
    IO16(0x3cc72) =
         IO16(0x3cc72) + (short)*(undefined4 *)(((uint8_t *)&DAT_000fb30c) + (uint)(IO8(0x3c118) >> 6) * 4);
    IO16(0x3cc7a) = (IO8(0x3c116) & 0x1f) << 3;
    apply_signed_offset_pair((volatile void *)&DAT_0003cc70);
    apply_signed_offset_pair((volatile void *)&DAT_0003cc78);
  }
  return;
}
