/* @k10d cpucom_cam_cmd_handler_init @ 0x10497280
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_channel_mgr.h"

uint32_t cpucom_cam_cmd_handler_init(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = cpucom_channel_mgr_get_instance();
  *(uint32_t *)(param_1 + 8) = *(uint32_t *)(iVar1 + 0x28);
  *(uint32_t *)(param_1 + 0xc) = *(uint32_t *)(iVar1 + 8);
  return 1;
}
