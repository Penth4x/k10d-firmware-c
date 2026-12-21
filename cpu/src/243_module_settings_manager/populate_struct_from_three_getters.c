/* @k10d populate_struct_from_three_getters @ 0x104d1cb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 243_module_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "camera_settings_mgr.h"
#include "cpucom_channel_mgr.h"

uint32_t populate_struct_from_three_getters(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x1c);
  *(uint32_t *)(param_1 + 0x10) = *(uint32_t *)(iVar1 + 8);
  iVar1 = cpucom_cam_ctrl_mgr_instance();
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 4);
  iVar1 = camera_settings_mgr_get_instance();
  *(uint32_t *)(param_1 + 0x14) = *(uint32_t *)(iVar1 + 4);
  return 1;
}
