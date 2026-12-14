/* @k10d update_indexed_counter_state @ 0x000cf9ee
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a running counter and state flags based on a table lookup indexed by a global
 *   variable.
 * summary:
 *   The function reads an index from DAT_0003cc6e and, if non-zero, fetches a 16-bit value
 *   from a table at 0x3cf30. It adjusts a running total in _DAT_0003ce34 and decrements
 *   _DAT_0003ce18 by the high byte of the fetched value. It also conditionally sets bits in
 *   DAT_0003ce05 and DAT_0003ce08 based on various flag checks in other globals. No MMIO or
 *   external device calls are made.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_indexed_counter_state(void)

{
  ushort uVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = (uint)IO8(0x3cc6e);
  if (IO8(0x3cc6e) != 0) {
    IO8(0x3cf0f) = (&DAT_0003cf0f)[uVar2];
    iVar3 = (uVar2 - 1) * 2;
    IO16(0x3cf2e) = *(ushort *)(iVar3 + 0x3cf30);
    if ((IO8(0x3c128) & 0x40) == 0) {
      IO16(0x3ce1c) = (ushort)((uint)IO16(0x3ce1c) + (uint)*(ushort *)(iVar3 + 0x3cf6c) >> 1);
    }
    else {
      IO16(0x3ce1c) = *(short *)(iVar3 + 0x3cf6c) - 1;
      if ((short)IO16(0x3ce1c) < 0) {
        IO16(0x3ce1c) = 0;
      }
    }
    IO16(0x3ce78) = IO16(0x3cf2c);
    uVar1 = IO16(0x3cf2e) >> 8;
    uVar2 = (uint)uVar1;
    if (((((IO8(0x3f4aa) & 0xf0) <= uVar2) || ((IO8(0x3cbd4) & 2) != 0)) ||
        ((IO8(0x3cb80) & 8) == 0)) ||
       (((IO8(0x3ce07) & 8) != 0 || (((IO8(0x3f282) & 0x10) == 0 && ((IO8(0x3c101) & 8) != 0)))))) {
      IO8(0x3ce05) = IO8(0x3ce05) | 0x40;
    }
    IO16(0x3ce34) = IO16(0x3ce34) + uVar1;
    IO16(0x3ce18) = IO16(0x3ce18) - uVar1;
  }
  if (((IO8(0x3f284) & 0x40) != 0) && ((IO8(0x3ce01) & 1) == 0)) {
    if ((uVar2 == 0) ||
       (((((IO8(0x3ce00) & 0x40) == 0 || (1 < (IO8(0x3cf0f) & 0xf))) || ((IO8(0x3ce06) & 0x10) != 0)
         ) || ((IO8(0x3ce01) & 0x40) != 0)))) {
      IO8(0x3ce08) = IO8(0x3ce08) & 0xdf;
    }
    else if ((((uint)IO16(0x3f2a8) <= (uint)((int)(uint)IO16(0x3cf2e) >> 6)) &&
             ((IO8(0x3cb80) & 8) != 0)) && ((IO8(0x3cf0f) & 0xf) == 0)) {
      IO8(0x3ce08) = IO8(0x3ce08) | 0x20;
    }
  }
  return;
}
