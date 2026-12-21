/* @k10d dispatch_command_by_type_byte @ 0x104d2476
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_cam_ctrl.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"

uint32_t dispatch_command_by_type_byte(cls_105b9e6c *param_1,uint32_t param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  uint32_t uVar5;
  
  cVar1 = *(char *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    if (cVar1 == '\x06') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp2f_02((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else if (cVar1 == '\a') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp2f_03((CpucomCamCtrl *)(uintptr_t)(uVar5),iVar3 != 0,uVar4 & 0xff);
    }
    else if (cVar1 == '\b') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_02((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else if (cVar1 == '\t') {
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_39((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    else {
      if (cVar1 != '\n') {
        return 0x81;
      }
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar5 = param_1->field_0xc;
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      cpucom_cam_ctrl_disp1f_2e((CpucomCamCtrl *)(uintptr_t)(uVar5),uVar4 & 0xff);
    }
    uVar5 = 0;
  }
  else {
    uVar5 = 0x84;
  }
  return uVar5;
}
