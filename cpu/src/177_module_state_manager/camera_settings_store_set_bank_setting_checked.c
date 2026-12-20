/* @k10d camera_settings_store_set_bank_setting_checked @ 0x10484c3c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void camera_settings_store_set_bank_setting_checked(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  FUN_104289aa((int)(param_1 + 0x14), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  FUN_104289aa((int)(*(uint32_t *)(param_1 + 0xc)), (int)(param_2), (uint8_t)(param_3), (int)(param_4));
  return;
}
