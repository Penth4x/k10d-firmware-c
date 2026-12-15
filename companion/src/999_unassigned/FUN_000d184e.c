/* @k10d FUN_000d184e @ 0x000d184e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000d184e(void)

{
  int iVar1;
  int iVar2;
  
  if ((BITS8(0x3ce05).b0 != 0)) {
    IO16(0x3ce22) = 0;
    if ((BITS8(0x3ce05).b1 == 0)) {
      FUN_000cc4cc();
      IO16(0x3ce5e) = IO16(0x3ce1c);
      IO8(0x3ce05) = IO8(0x3ce05) | 0x10;
    }
    else if ((BITS8(0x3c128).b6 == 0)) {
      iVar1 = FUN_000d1cb8(IO16(0x3ce30));
      iVar2 = FUN_000d1c10(IO16(0x3ce30),IO8(0x3ce14));
      if (0 < (int)((iVar2 + iVar1) - (uint)IO16(0x3ce2c))) {
        IO8(0x3ce05) = IO8(0x3ce05) | 0x10;
      }
      call_with_shifted_dat_bit();
    }
    FUN_000cc938();
  }
  return;
}
