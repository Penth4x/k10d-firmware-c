/* @k10d dispatch_sensor_readout_mode @ 0x10429d28
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Dispatches sensor data readout based on a mode byte, copying pixel data to a
 *   destination buffer.
 * summary:
 *   Reads a mode selector from param_3+0x859 and validates a status code from
 *   cpucom_status_ctx_get_field. Depending on the mode (0-7), it initializes a temporary
 *   buffer object, calls a mode-specific data retrieval function, and copies the resulting
 *   bytes into param_3 via settings_snap_set_word. Modes 0-3 handle bulk pixel data (48
 *   or 24 bytes), while modes 4-7 handle single-byte or specific status reads.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"
#include "cpucom_strobe_info.h"
#include "cpucom_pkt_z.h"
#include "cpucom_lens_info.h"
#include "cpucom_status_channel.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t dispatch_sensor_readout_mode(int param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  cls_105a6cfc *puVar4;
  byte bVar8;
  cls_105a6ef4 *puVar5;
  uint uVar6;
  uint32_t uVar7;
  /* stock frame offsets 0xf0..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    cls_105a6cfc obj_f0;
    uint8_t pad_f0_[72];
    cls_105a6cfc obj_a4;
    uint8_t pad_a4_[72];
    cls_105a6ef4 obj_58;
    uint8_t pad_58_[28];
    cls_105a6ef4 obj_38;
    uint8_t pad_38_[28];
    cls_105a70ec obj_18;
    uint8_t pad_18_[2];
    ushort uStack_a;
  } frame_;
  uVar1 = *(uint8_t *)(param_3 + 0x859);
  settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
  iVar3 = cpucom_status_ctx_get_field((CpucomStatusCtx *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x14))), (int)(1));
  bVar2 = false;
  if ((iVar3 == 2) || (iVar3 == 3)) {
    bVar2 = true;
  }
  if (!bVar2) {
    return 0x84;
  }
  switch(uVar1) {
  case 0:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x45);
    puVar4 = &frame_.obj_f0;
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(puVar4));
    cpucom_status_get_pkt_fh((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar4);
    uVar6 = 0;
    iVar3 = 0x16;
    do {
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_f0), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
    goto LAB_10429ebe;
  case 1:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x45);
    puVar4 = &frame_.obj_a4;
    cpucom_lens_info_new((CpucomLensInfo *)(uintptr_t)(puVar4));
    cpucom_cam_cmd_0xc5((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int *)(puVar4));
    uVar6 = 0;
    iVar3 = 0x16;
    do {
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_lens_info_mask_byte((CpucomLensInfo *)(uintptr_t)(&frame_.obj_a4), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
LAB_10429ebe:
    cpucom_lens_info_delete((CpucomLensInfo *)(uintptr_t)(puVar4), 2);
    return 0;
  case 2:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x1b);
    puVar5 = &frame_.obj_58;
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(puVar5));
    cpucom_status_get_pkt_gi((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),puVar5);
    uVar6 = 0;
    iVar3 = 8;
    do {
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_58), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
    goto LAB_1042a008;
  case 3:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x1b);
    puVar5 = &frame_.obj_38;
    cpucom_strobe_info_new((CpucomStrobeInfo *)(uintptr_t)(puVar5));
    cpucom_cam_cmd_0xc6((CpucomCameraChannel *)(uintptr_t)((int *)(*(uint32_t *)(param_1 + 0x10))), (int *)(puVar5));
    uVar6 = 0;
    iVar3 = 8;
    do {
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 + 1 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 1);
      bVar8 = cpucom_strobe_info_mask_byte((CpucomStrobeInfo *)(uintptr_t)(&frame_.obj_38), uVar6 + 2 & 0xff,0xff);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar8, uVar6 + 2);
      iVar3 = iVar3 + -1;
      uVar6 = uVar6 + 3;
    } while (-1 < iVar3);
LAB_1042a008:
    cpucom_strobe_info_delete((CpucomStrobeInfo *)(uintptr_t)(puVar5), 2);
    return 0;
  case 4:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 1);
    frame_.uStack_a = 0;
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xca((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff),(ushort *)(&frame_.uStack_a));
    settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)frame_.uStack_a, 0);
    break;
  case 5:
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xa7((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff));
    break;
  case 6:
    uVar7 = *(uint32_t *)(param_1 + 0x10);
    uVar6 = settings_snap_get_word((SettingsSnapshot *)(uintptr_t)(param_3), 0);
    cpucom_cam_cmd_0xa8((CpucomCameraChannel *)(uintptr_t)((int *)(uVar7)), (uint32_t)(uVar6 & 0xff));
    break;
  case 7:
    settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 2);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), 1);
    iVar3 = cpucom_status_request_pkt((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),(char *)(param_1 + 8),0x18);
    if (iVar3 != 0) {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)((uint32_t *)(param_1 + 0x18)), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      cpucom_pkt_z_new((CpucomPktZ *)(uintptr_t)(&frame_.obj_18));
      cpucom_status_get_pkt_z((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 0xc)),&frame_.obj_18);
      uVar7 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 2);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 0);
      uVar7 = cpucom_pkt_z_get_field((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 3);
      settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), uVar7, 1);
      cpucom_pkt_z_delete((CpucomPktZ *)(uintptr_t)(&frame_.obj_18), 2);
      return 0;
    }
    return 0x82;
  default:
    return 0x83;
  }
  return 0;
}
