/* @k10d FUN_000ddc7e @ 0x000ddc7e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ddc7e(void)

{
  update_bitmask_from_params(0,2,IO8(0x3f38a));
  update_bitmask_from_params(0,4,IO8(0x3f38c));
  update_bitmask_from_params(1,2,IO8(0x3f388));
  return;
}
