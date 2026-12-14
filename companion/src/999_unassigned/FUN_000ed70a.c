/* @k10d FUN_000ed70a @ 0x000ed70a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ed70a(void)

{
  byte bVar1;
  
  FUN_000ed6c8();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 & 0xe7;
  return;
}
