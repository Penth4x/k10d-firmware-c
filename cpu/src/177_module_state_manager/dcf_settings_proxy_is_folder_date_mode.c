/* @k10d dcf_settings_proxy_is_folder_date_mode @ 0x1048326c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool dcf_settings_proxy_is_folder_date_mode(int param_1)

{
  int iVar1;
  
  settings_refresh_working_copy(*(void **)(param_1 + 4));
  iVar1 = setting_get(*(int *)(param_1 + 4),0x3d);
  return iVar1 == 0;
}
