/* @k10d update_state_flags_and_offset @ 0x000cc2a0
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a set of global state flags and a computed offset value based on bit tests of
 *   control registers.
 * summary:
 *   The function checks bit 6 of DAT_0003c128. If clear, it sets DAT_0000005e to 0x92, sets
 *   bits 2 and 3 of DAT_000000d2, and sets bit 0 of DAT_0000005f. It also clears bit 3 of
 *   DAT_000000d0 and sets bit 2 of DAT_0003ce08. Under specific conditions involving
 *   DAT_0003ce06, DAT_0003ce04, and DAT_0003f280, it calculates a value using
 *   unsigned_divide and updates DAT_0003ce20. Finally, it sets _DAT_00000058 to 0xffff.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_state_flags_and_offset(uint16_t param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  signed char cVar4;
  
  if ((IO8(0x3c128) & 0x40) == 0) {
    IO16(0x5e) = 0xc92;
    IO16(0x58) = param_1;
    bVar1 = IO8(0xd2);
    IO8(0xd2) = bVar1 | 0xc;
    if ((IO8(0x3ce06) & 4) == 0) {
      if ((IO8(0x3ce04) & 4) == 0) {
        IO16(0x3ce22) = 0;
        IO8(0x3ce20) = IO8(0x3f2cd);
        if ((((IO8(0x3f280) & 4) != 0) &&
            (uVar2 = (IO8(0x3f2ca) & 0xf0) * 2, IO16(0x3cc6a) <= uVar2 && uVar2 - IO16(0x3cc6a) != 0
            )) && (iVar3 = uVar2 - ((uint)IO16(0x3cc6a) + (uint)IO16(0x3ce2c)), -1 < iVar3)) {
          cVar4 = unsigned_divide(iVar3,IO8(0x3f2ca) & 0xf);
          IO8(0x3ce20) = IO8(0x3f2cd) - cVar4;
        }
      }
      bVar1 = IO8(0xd0);
      IO8(0xd0) = bVar1 & 0xdf;
      IO8(0x3ce08) = IO8(0x3ce08) | 4;
    }
    bVar1 = IO8(0x5f);
    IO8(0x5f) = bVar1 | 1;
    IO16(0x58) = 0xffff;
  }
  return;
}
