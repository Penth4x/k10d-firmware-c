/* @k10d FUN_000ed6c8 @ 0x000ed6c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_000ed6c8(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xf);
  IO8(0xf) = bVar1 & 0xe7;
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0x18;
  busy_wait_on_mode_flag(0x14);
  return;
}
