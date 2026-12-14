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
  FUN_000ed66c();
  _DAT_0000000f = CONCAT13(IO8(0xf),DAT_0000000f_1) | 0x18000000;
  return;
}
