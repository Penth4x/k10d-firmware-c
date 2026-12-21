/* @k10d init_object_with_heap_buffer_104af168 @ 0x104af168
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_mgr.h"

void init_object_with_heap_buffer_104af168(int *param_1,uint32_t param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = (uint32_t)(uintptr_t)scsi_cmd_mgr_get_instance();
  scsi_cmd_mgr_init((ScsiCmdMgr *)(uintptr_t)(uVar1),param_2);
  iVar2 = heap_alloc_2(0x10000);
  param_1[2] = iVar2;
  iVar2 = (uintptr_t)(init_system_parameter_block(0));
  param_1[1] = iVar2;
  scsi_cmd_mgr_bind_dispatcher((ScsiCmdMgr *)(uintptr_t)(uVar1), iVar2);
  FUN_10536214((uint32_t *)(param_1[1]),param_1[2],0x10000);
  iVar2 = cls_105b7838_new((cls_105b7838 *)0x0);
  *(int *)(iVar2 + 0xc) = param_1[1];
  *param_1 = iVar2;
  return;
}
