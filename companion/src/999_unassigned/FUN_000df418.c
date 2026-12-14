/* @k10d FUN_000df418 @ 0x000df418
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000df418(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  IO16(0x3c81a) = 0x180;
  IO16(0x3c81c) = 0x180;
  IO16(0x3c81e) = 0x180;
  set_bit_1_and_5_in_three_flags();
  dispatch_three_subcalls((int)IO16(0x3c81a),(int)IO16(0x3c81c),(int)IO16(0x3c81e));
  uVar4 = IO8(0x3f38c);
  uVar3 = IO8(0x3f38a);
  uVar2 = IO8(0x3f388);
  IO8(0x3f388) = 0x4e;
  IO8(0x3f38a) = 0x4e;
  IO8(0x3f38c) = 0x4e;
  FUN_000ddc7e();
  FUN_000d5642(5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  dispatch_three_subcalls(0,0,0);
  IO8(0x3f388) = uVar2;
  IO8(0x3f38a) = uVar3;
  IO8(0x3f38c) = uVar4;
  FUN_000ddc7e();
  return;
}
