/* @k10d dispatch_mode_command_1042bce0 @ 0x1042bce0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_ctx_mgr_109.h"
#include "capture_param_mgr.h"
#include "rtos_event_flag.h"
#include "cpucom_cam_ctrl_mgr.h"
#include "cpucom_cam_ctrl.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"
#include "cpucom_ctrl_channel.h"
#include "cpucom_status_at_pkt.h"
#include "cpucom_batt_channel.h"
#include "cpucom_status_channel.h"
#include "cpucom_svc_channel.h"

/* WARNING: Instruction at (ram,0x1042bf3e) overlaps instruction at (ram,0x1042bf3c)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int dispatch_mode_command_1042bce0(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint8_t auStack_10 [8];
  
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), 1);
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
    uVar4 = read_two_values_from_object_1042d8a4(param_1,(void*)(uVar4));
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
    iVar3 = 0;
    break;
  case 1:
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    if (iVar3 == 1) {
      uVar4 = 1;
    }
    else if (iVar3 == 2) {
      uVar4 = 2;
    }
    else if (iVar3 == 3) {
      uVar4 = 3;
    }
    else {
      uVar4 = 0;
    }
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1);
    iVar5 = cpucom_batt_send_cmd((CpucomBattChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x1c))),(char *)(param_1 + 8),1,uVar4);
    iVar3 = 0;
    if (iVar5 == 0) {
      iVar3 = 0x82;
    }
    if (iVar3 == 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      uVar4 = (int)(uintptr_t)settings_snap_data_ptr((SettingsSnapshot *)(uintptr_t)(param_3));
      uVar4 = read_two_values_from_object_1042d8a4(param_1,(void*)(uVar4));
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), uVar4);
    }
    break;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = *(uint32_t *)(param_1 + 0x24);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_dispatch_sr_cmd((CpucomCamCtrl *)(uintptr_t)(uVar4),iVar3 != 0,0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 5:
    iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x18))), 2);
    if ((iVar3 == 0) && (iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((void*)(*(uint32_t *)(param_1 + 0x18))), 0), iVar3 == 2)) {
      iVar3 = **(int **)(param_1 + 0x28);
      iVar3 = (((vtbl_entry*)(iVar3))[8].fn)
                        ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar3))[8].adj);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = **(int **)(param_1 + 0x28);
        iVar3 = (((vtbl_entry*)(iVar3))[9].fn)
                          ((int)*(int **)(param_1 + 0x28) + (int)((vtbl_entry*)(iVar3))[9].adj,param_2,
                           param_3);
      }
    }
    else {
      iVar3 = 0x82;
    }
    break;
  case 6:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_72_77((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),1);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 1);
    iVar3 = cpucom_ctrl_cmd_0x73((CpucomCtrlChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (char *)(param_1 + 8));
    iVar5 = 0;
    if (iVar3 == 0) {
      iVar5 = 0x82;
    }
    if (iVar5 != 0) {
      return iVar5;
    }
    uVar4 = 1;
    goto code_r0x1042c150;
  case 8:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_72_77((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 10:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = *(uint32_t *)(param_1 + 0x24);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_dispatch_sr_cmd((CpucomCamCtrl *)(uintptr_t)(uVar4),iVar3 != 0,1);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0xb:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    cpucom_status_at_pkt_new((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)));
    cpucom_status_get_pkt_at((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),auStack_10);
    iVar3 = cpucom_status_at_pkt_get_field((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)), 0x14);
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), iVar3, 0);
    cpucom_status_at_pkt_delete((CpucomStatusAtPkt *)(uintptr_t)((void*)(auStack_10)), 2);
    iVar3 = 0;
    break;
  case 0xc:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_send_ctrl_7c_7d((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),iVar3 != 0);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0xd:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = 2;
    if (iVar3 == 0) {
      uVar4 = 0;
    }
    iVar3 = cpucom_cam_ctrl_send_ctrl_7c_7d((CpucomCamCtrl *)(uintptr_t)(*(uint32_t *)(param_1 + 0x24)),uVar4);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x11:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_cam_ctrl_mgr_instance();
    iVar3 = init_and_start_timer_object(*(uint32_t *)(iVar3 + 8));
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x12:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    uVar4 = 3;
    if (iVar3 == 0) {
      uVar4 = 0xff;
    }
    iVar3 = cpucom_cam_cmd_0x84((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0x20)), uVar4);
    if (iVar3 == 0) {
      iVar3 = 0x82;
    }
    else {
      iVar3 = 0;
    }
    break;
  case 0x13:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), 2);
    uVar4 = *(uint32_t *)(param_1 + 0x14);
    iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    iVar3 = cpucom_ctrl_cmd_0x7e((CpucomCtrlChannel *)(uintptr_t)((void*)(uVar4)), (char *)(param_1 + 8),iVar3 != 0);
    iVar5 = 0;
    if (iVar3 == 0) {
      iVar5 = 0x82;
    }
    if (iVar5 != 0) {
      return iVar5;
    }
    uVar4 = 2;
code_r0x1042c150:
    iVar3 = 0;
    rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x2c)), uVar4, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
    break;
  default:
  case 2:
  case 3:
  case 9:
  case 0xe:
  case 0xf:
  case 0x10:
    iVar3 = 0x83;
  }
  return iVar3;
}
