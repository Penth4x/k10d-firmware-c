/* @k10d dcf_settings_proxy_is_file_num_mem_on @ 0x1048329c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool dcf_settings_proxy_is_file_num_mem_on(int param_1)

{
  int iVar1;
  
  settings_refresh_working_copy(*(void **)(param_1 + 4));
  iVar1 = setting_get(*(int *)(param_1 + 4),0x9c);
  return iVar1 == 1;
}
