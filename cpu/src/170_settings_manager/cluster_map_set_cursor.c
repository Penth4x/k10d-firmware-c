/* @k10d cluster_map_set_cursor @ 0x1047e480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cluster_map_set_cursor(void *param_1,uint32_t param_2)

{
  *(uint32_t *)((int)param_1 + 8) = param_2;
  return;
}
