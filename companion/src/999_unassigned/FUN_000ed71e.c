/* @k10d FUN_000ed71e @ 0x000ed71e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ed71e(void)

{
  byte bVar1;
  
  FUN_000ed66c();
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 | 0x18;
  return;
}
