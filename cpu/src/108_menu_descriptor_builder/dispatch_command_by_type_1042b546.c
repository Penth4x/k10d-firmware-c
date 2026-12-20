/* @k10d dispatch_command_by_type_1042b546 @ 0x1042b546
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Dispatches a command based on a type byte, calling specific handlers and returning
 *   status codes.
 * summary:
 *   Reads a command type from param_3+0x859 and checks a state via
 *   cpucom_status_ctx_get_field. If the state is 2 or 3, it switches on the command type
 *   (0-0x11) to call one of many handler functions (cpucom_cam_cmd_0x90
 *   through cpucom_cam_cmd_0xa0) with parameters derived from param_1
 *   and param_3. Returns 0 on success, 0x82 on handler failure, 0x83 for unknown command,
 *   or 0x84 if the state check fails.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"

/* WARNING: Instruction at (ram,0x1042b648) overlaps instruction at (ram,0x1042b646)
    */

int dispatch_command_by_type_1042b546(cls_1059e7c8 *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  uint32_t uVar4;
  int iVar5;
  uint uVar6;
  /* stock frame offsets 0xc..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    ushort uStack_c;
    uint8_t pad_0_[1];
    byte bStack_9;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(param_1->field_0x10)), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (bVar2) {
    switch(uVar1) {
    case 0:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x90((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x91((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      uVar4 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      frame_.bStack_9 = 0;
      iVar5 = cpucom_cam_cmd_0x92((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), (int)(short)uVar4,(int)&frame_.bStack_9);
      iVar3 = 0;
      if (iVar5 == 0) {
        iVar3 = 0x82;
      }
      if (iVar3 == 0) {
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.bStack_9, 0);
      }
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x93((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xffff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x94((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x95((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 6:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x96((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), (uint)(iVar3 != 0));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 7:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x97((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 8:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x98((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 9:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x99((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 10:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9a((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xb:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9b((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xc:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9c((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xd:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9d((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xe:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9e((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0xf:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x9f((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0x10:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0xa0((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc), uVar6 & 0xffff);
      if (iVar3 == 0) {
        iVar3 = 0x82;
      }
      else {
        iVar3 = 0;
      }
      break;
    case 0x11:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
      frame_.uStack_c = 0;
      cpucom_cam_cmd_0xc3((CpucomCameraChannel *)(uintptr_t)((int *)(param_1->field_0xc)), (ushort *)(&frame_.uStack_c));
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_c, 0);
      iVar3 = 0;
      break;
    default:
      iVar3 = 0x83;
    }
  }
  else {
    iVar3 = 0x84;
  }
  return iVar3;
}
