/* @k10d FUN_000c1954 @ 0x000c1954
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000c1954(void)

{
  byte bVar1;
  uint uVar2;
  undefined4 uVar3;
  bool bVar4;
  
  BITS8(0x3c580).b0 = 0;
  bVar4 = false;
  if ((((BITS8(0x3c193).b0 != 0)) && ((IO8(0x3c18f) & 0xe0) == DAT_000f9ddc)) &&
     ((IO8(0x3c190) & 0xc0) == 0x40)) {
    bVar1 = IO8(0x3c10c) & 3;
    uVar2 = (IO8(0x3c10a) & 7) >> 1;
    uVar3 = 0;
    if ((BITS8(0x3c127).b3 == 0)) {
      if (((BITS8(0x3c127).b2 == 0)) || ((BITS8(0x3f324).b2 == 0))) {
        bVar4 = true;
      }
      else if ((BITS8(0x3c126).b1 == 0)) {
        bVar1 = 0;
        uVar2 = 0;
      }
    }
    else if ((BITS8(0x3c126).b3 == 0)) {
      uVar3 = 1;
    }
    else {
      bVar4 = (BITS8(0x3f324).b3 == 0);
    }
    if (!bVar4) {
      IO16(0x3c562) =
           compute_adjusted_offset(((IO8(0x3c190) & 0x3f) << 2 | IO8(0x3c18f) & 3) + (uint)IO8(0x3c568) + -8,
                        bVar1,uVar2,uVar3);
    }
  }
  return;
}
