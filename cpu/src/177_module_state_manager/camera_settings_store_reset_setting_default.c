/* @k10d camera_settings_store_reset_setting_default @ 0x104850ee
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_reset_setting_default(void *param_1, uint32_t param_2)

{
  call_two_helpers_with_param_10429b46(*(uint32_t *)((int)param_1 + 8),param_2);
  settings_refresh_working_copy(param_1);
  return;
}
