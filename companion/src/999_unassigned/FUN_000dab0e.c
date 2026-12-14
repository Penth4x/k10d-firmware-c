/* @k10d FUN_000dab0e @ 0x000dab0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dab0e(void)

{
  undefined4 uStack_8;
  uStack_8 = companion_read_ps();
  __DI();
  FUN_000dab1c();
  companion_write_ps(uStack_8);
  return;
}
