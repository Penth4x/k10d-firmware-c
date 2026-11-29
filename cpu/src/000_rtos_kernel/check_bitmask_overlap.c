/* @k10d check_bitmask_overlap @ 0x100119bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_bitmask_overlap(uint base_mask, uint test_mask, uint mode_flags)

{
  if ((mode_flags & 1) == 0) {
    /* subset mode: test_mask must be fully contained in base_mask */
    if ((base_mask & test_mask) != test_mask) {
      return 0;
    }
  }
  else {
    /* overlap mode: any common bit between base_mask and test_mask */
    if ((base_mask & test_mask) == 0) {
      return 0;
    }
  }
  return 1;
}
