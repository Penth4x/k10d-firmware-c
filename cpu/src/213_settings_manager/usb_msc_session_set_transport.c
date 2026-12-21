/* @k10d store_value_in_struct_field @ 0x104af25e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_mgr.h"

void usb_msc_session_set_transport(void *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_set_transport((ScsiCmdMgr *)(uintptr_t)((int)(uVar1)), (void *)(uintptr_t)(param_2));
  *(uint32_t *)(*(int *)((int)param_1 + 4) + 0xc) = param_2;
  return;
}
