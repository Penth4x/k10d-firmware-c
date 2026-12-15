/* @k10d FUN_000cce54 @ 0x000cce54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000cce54(void)

{
  ushort uVar1;
  uint uVar2;
  
  if (((BITS8(0x3f283).b1 != 0)) && ((BITS8(0x3c101).b2 != 0))) {
    if ((BITS8(0x3ce03).b2 == 0)) {
      uVar2 = (uint)IO8(0x3f49f);
    }
    else {
      uVar2 = 0;
    }
    uVar1 = IO16(0x5a);
    if (((((BITS8(0x3ce02).b4 != 0)) &&
         (IO16(0x3ce5a) - uVar2 < (uint)IO16(0x3ce5c) + ((uint)IO16(0x3ce5e) - (uint)uVar1))) ||
        (((BITS8(0x3ce02).b5 != 0) &&
         ((int)((uint)IO16(0x3ce5c) - ((uint)IO16(0x3ce5e) - (uint)uVar1)) <
          (int)(IO16(0x3ce58) + uVar2))))) && ((BITS8(0x3ce03).b2 == 0))) {
      FUN_000cc938();
    }
  }
  return;
}
