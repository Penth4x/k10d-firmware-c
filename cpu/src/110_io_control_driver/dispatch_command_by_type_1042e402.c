/* @k10d dispatch_command_by_type_1042e402 @ 0x1042e402
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 110_io_control_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"
#include "cpucom_release_count.h"
#include "cpucom_status_channel.h"

uint32_t dispatch_command_by_type_1042e402(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  uint uVar5;
  int *piVar6;
  uint32_t uVar7;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    int aiStack_14[2];
    uint8_t pad_0_[2];
    ushort uStack_a;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    switch(uVar1) {
    case 0:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar7 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      iVar3 = cpucom_cam_cmd_0x8a((CpucomCameraChannel *)(uintptr_t)(*(int **)(param_1 + 0xc)), (char)uVar7,(char)uVar4);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8b((CpucomCameraChannel *)(uintptr_t)(piVar6), uVar5 & 0xff);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      uVar5 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8c((CpucomCameraChannel *)(uintptr_t)(piVar6), uVar5 & 0xff);
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      piVar6 = *(int **)(param_1 + 0xc);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x8d((CpucomCameraChannel *)(uintptr_t)(piVar6), (uint)(iVar3 != 0));
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      else {
        uVar7 = 0;
      }
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      frame_.uStack_a = 0;
      uVar7 = *(uint32_t *)(param_1 + 0xc);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0xcb((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (int)(iVar3 != 0),(ushort *)(&frame_.uStack_a));
      uVar7 = 0;
      if (iVar3 == 0) {
        uVar7 = 0x82;
      }
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_a, 0);
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      cpucom_release_count_new((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)frame_.aiStack_14));
      cpucom_status_get_pkt_r((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),frame_.aiStack_14);
      uVar7 = cpucom_release_count_get_value((CpucomReleaseCount *)(uintptr_t)(frame_.aiStack_14));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 0);
      cpucom_release_count_delete((CpucomReleaseCount *)(uintptr_t)((cls_105a6e64 *)frame_.aiStack_14), 2);
      uVar7 = 0;
      break;
    default:
      uVar7 = 0x81;
    }
  }
  else {
    uVar7 = 0x84;
  }
  return uVar7;
}
