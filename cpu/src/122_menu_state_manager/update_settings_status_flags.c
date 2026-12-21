/* @k10d update_settings_status_flags @ 0x1043499a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 122_menu_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "media_drive_mgr.h"
#include "top_lcd_ctrl.h"
#include "top_lcd_subsystem.h"
#include "camera_settings_store.h"

void update_settings_status_flags(int param_1,int param_2)

{
  struct {
    uint32_t uStack_14;
    uint32_t uStack_10;
    uint32_t uStack_c;
  } _cfg_14;
  bool bVar3;
  int iVar1;
  int iVar2;
  uint32_t uVar4;
  int *piVar5;
  uint32_t auStack_2c[1];
  piVar5 = (int *)auStack_2c;
  media_drive_mgr_dispatch_cmd2((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),(uint)(*(int *)(param_1 + 0x40) == 1),2);
  if (param_2 == 0) {
    bVar3 = camera_settings_store_is_dirty((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
    if (bVar3) {
      settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0xc)));
    }
    _cfg_14.uStack_14 = 0;
    _cfg_14.uStack_10 = 0;
    _cfg_14.uStack_c = 0;
    *piVar5 = (int)&_cfg_14.uStack_c;
    iVar1 = media_drive_mgr_get_slot_info((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),0,&_cfg_14.uStack_14,&_cfg_14.uStack_10,(uint32_t *)*piVar5);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_14,0);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_10,0);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_c,0);
    *piVar5 = (int)&_cfg_14.uStack_c;
    iVar2 = media_drive_mgr_get_slot_info((MediaDriveMgr *)(uintptr_t)(*(int **)(param_1 + 0x5c)),1,&_cfg_14.uStack_14,&_cfg_14.uStack_10,(uint32_t *)*piVar5);
    camera_settings_store_set_slot_field_a((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_14,1);
    camera_settings_store_set_slot_field_b((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_10,1);
    camera_settings_store_set_slot_field_c((CameraSettingsStore *)(uintptr_t)(*(uint32_t *)(param_1 + 0xc)),_cfg_14.uStack_c,1);
    if (iVar1 == 0) {
      if (iVar2 == 0) {
        uVar4 = 0;
      }
      else {
        uVar4 = 2;
      }
    }
    else if (iVar2 == 0) {
      uVar4 = 1;
    }
    else {
      uVar4 = 3;
    }
  }
  else {
    uVar4 = 0;
  }
  iVar1 = (int)(uintptr_t)top_lcd_subsystem_get_instance();
  top_lcd_ctrl_set_icon_pair((TopLcdCtrl *)(uintptr_t)(*(uint32_t *)(iVar1 + 4)),uVar4);
  return;
}
