/* @k10d FUN_000cc3f8 @ 0x000cc3f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000cc3f8(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((IO8(0x3c128) & 0x40) == 0) {
    uVar1 = IO16(0x5a);
    if ((uVar1 < IO8(0x3ce20)) || ((IO8(0x3ce01) & 0x10) != 0)) {
      if ((IO8(0x3ce03) & 4) == 0) {
        iVar2 = update_state_counters();
        if (iVar2 == 0) {
          if ((IO8(0x3ce01) & 0x10) != 0) {
            return 7;
          }
          FUN_000cc5a8();
        }
        FUN_000cc938();
      }
      if ((((IO8(0x3ce06) & 4) == 0) || ((IO8(0x3f280) & 0x10) == 0)) ||
         (uVar1 = IO16(0x5a), uVar1 < IO8(0x3f2d0))) {
        uVar3 = 7;
      }
      else if ((IO8(0x3ce03) & 0x80) == 0) {
        uVar3 = 6;
      }
    }
    else if (((IO8(0x3ce06) & 4) == 0) && ((IO8(0x3ce06) & 8) == 0)) {
      FUN_000cce54();
      uVar3 = 6;
    }
    else {
      uVar1 = IO16(0x5a);
      if (uVar1 < (ushort)((ushort)IO8(0x3ce20) + (ushort)IO8(0x3f47b))) {
        uVar3 = 6;
      }
      else {
        FUN_000cce54();
      }
    }
  }
  else {
    uVar3 = check_status_and_return_code();
  }
  return uVar3;
}
