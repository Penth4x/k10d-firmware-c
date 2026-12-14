/* @k10d FUN_000d1cb8 @ 0x000d1cb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_000d1cb8(uint32_t param_1)

{
  ushort uVar1;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  uVar1 = IO16(0x5a);
  uVar4 = (uint)uVar1;
  if ((IO8(0x3c128) & 0x40) != 0) {
    uVar4 = FUN_000f7078();
  }
  uVar2 = compute_clamped_delta_value(param_1,IO16(0x3ce18));
  iVar3 = FUN_000d1cf8((uint)IO16(0x3ce18),param_1,uVar2);
  return iVar3 - (IO16(0x3ce1c) - uVar4);
}
