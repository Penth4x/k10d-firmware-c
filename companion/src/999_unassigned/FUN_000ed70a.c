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
  FUN_000ed6c8();
  _DAT_00000005 = CONCAT13(IO8(0x5),_DAT_00000006) & 0xe7ffffff;
  return;
}
