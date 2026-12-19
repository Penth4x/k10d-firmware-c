/* @k10d cpucom_batt_copy_hook_noop @ 0x1045ce6c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_batt_copy_hook_noop(uint32_t param_x0, uint32_t param_x1)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return (uint32_t)param_x0;
}
