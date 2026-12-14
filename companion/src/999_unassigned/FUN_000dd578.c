/* @k10d FUN_000dd578 @ 0x000dd578
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000dd578(void)

{
  IO8(0x3c802) = 0x96;
  update_bitmask_from_params(0,7,0x96);
  update_bitmask_from_params(0,1,IO8(0x3f38b));
  update_bitmask_from_params(0,3,IO8(0x3f38d));
  update_bitmask_from_params(1,1,IO8(0x3f389));
  update_bitmask_from_params(0,2,IO8(0x3f38a));
  update_bitmask_from_params(0,4,IO8(0x3f38c));
  update_bitmask_from_params(1,2,IO8(0x3f388));
  IO8(0x3c803) = 0x96;
  update_bitmask_from_params(1,7,0x96);
  update_bitmask_from_params(1,3,0x80);
  update_bitmask_from_params(1,4,0);
  update_bitmask_from_params(0,0,0);
  update_bitmask_from_params(1,0,0);
  return;
}
