/* @k10d FUN_000cf824 @ 0x000cf824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t FUN_000cf824(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uStack_30;
  uint uStack_24;
  int iStack_20;
  
  uVar2 = IO16(0x3cf2e);
  uVar6 = 0;
  if ((IO8(0x3cf0e) & 0xf) == 0) {
    if (IO16(0x3f482) == 0) {
      uVar7 = (uint)IO8(0x3f23c);
    }
    else {
      uVar7 = (uint)IO16(0x3f482);
    }
  }
  else {
    uVar7 = (uint)*(byte *)(IO8(0x3cf0c) + 0x3f238);
    if (*(byte *)(IO8(0x3cf0d) + 0x3f238) < uVar7) {
      uVar7 = (uint)*(byte *)(IO8(0x3cf0d) + 0x3f238);
    }
  }
  uStack_24 = 0x3ff - IO16(0x3c010);
  if ((IO8(0x3ce62) & 1) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = (uint)IO8(0x3f4b4);
  }
  uVar7 = uVar7 >> 1;
  iStack_20 = IO8(0x3f484) + uVar7 + uVar4;
  if ((IO8(0x3cf0e) & 0x20) == 0) {
    uVar4 = 0x90;
  }
  else {
    uVar4 = 0xb0;
  }
  IO8(0x3cf0e) = IO8(0x3cf0e) & 0xdf | 0x10;
  IO16(0x3cf2e) = IO16(0x3cf2c) << 7;
  update_timer_counter_and_flags(__frv_reg_unset(4));
  uStack_30 = 0xffffffff;
  do {
    uStack_24 = uStack_24 >> 1;
    dispatch_param_to_callees(0x3ff - (uStack_24 + iStack_20));
    sVar3 = IO16(0x3cfc8);
    bVar1 = IO8(0x5);
    if ((bVar1 & 0x80) == 0) {
      return 0;
    }
    if ((IO8(0x3cf0e) & 0x20) != 0) {
      return 0;
    }
    if (3 < uVar6) {
      return 0;
    }
    if ((IO8(0x3ce06) & 8) == 0) {
      if ((IO8(0x3cf0e) & 0x80) != 0) {
        return 0;
      }
      if (((IO8(0x3cf0e) & 0x40) != 0) && (uVar6 != 0)) {
        return 0;
      }
      if (((IO8(0x3ce06) & 4) != 0) && ((IO8(0x3f286) & 0xf) <= uVar6)) {
        return 0;
      }
      if ((((2 < uVar6) && ((IO8(0x3ce01) & 0x20) != 0)) && (IO8(0x3f2ac) != 0)) &&
         (((IO16(0x3cfc8) == 0 && ((IO8(0x3ce04) & 8) == 0)) && ((IO8(0x3ce06) & 0x10) == 0)))) {
        IO16(0x3cfc8) = (ushort)IO8(0x3f2ac);
        IO16(0x3cf2a) = IO16(0x3cf2a) + (ushort)IO8(0x3f2ac);
        IO8(0x3cf0e) = IO8(0x3cf0e) & 0xcf;
        IO16(0x3cf2e) = uVar2;
        compute_adjusted_value_000d0770(uVar2);
        return 1;
      }
      if ((IO8(0x3f285) & 0xf) <= uVar6) {
        return 0;
      }
    }
    uVar6 = uVar6 + 1;
    uStack_30 = uStack_30 + 1;
    if (IO16(0x3cfc8) == 0) {
      IO16(0x3cfc8) = 0;
      uVar5 = uStack_30;
      if (IO8(0x3cfc7) == '\0') {
        uVar5 = uVar6;
      }
      update_timer_counter_and_flags(uVar5 | uVar4);
    }
    IO32(0x3cfa0) = IO32(0x3cfa0) & IO32(0x3cf00);
    uVar7 = uVar7 >> 1;
    iStack_20 = IO8(0x3f484) + uVar7 + iStack_20;
    IO16(0x3cfc8) = sVar3;
  } while( true );
}
