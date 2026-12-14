/* @k10d FUN_000efc4a @ 0x000efc4a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000efc4a(void)

{
  byte bVar1;
  
  FUN_000ed66c();
  IO16(0x14e) = 0xc00;
  IO16(0x14a) = (ushort)IO8(0x3f3e2);
  IO16(0x14c) = (ushort)IO8(0x3f3e3);
  IO8(0x3c1ff) = IO8(0x3f3e3);
  IO16(0x14e) = 0xcc00;
  bVar1 = IO8(0x425);
  IO8(0x425) = bVar1 | 0x10;
  return;
}
