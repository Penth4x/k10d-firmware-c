/* @k10d dispatch_mode_data_transfer @ 0x1042a958
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 108_menu_descriptor_builder (unit names are model-proposed)
 * purpose:
 *   Selects a data transfer mode based on a status flag and copies 12 or 28 bytes from a
 *   source object to a destination buffer.
 * summary:
 *   The function reads a mode selector from param_3 and checks a status code from
 *   cpucom_status_ctx_get_field. If the status is 2 or 3, it dispatches to one of eight
 *   cases. Each case initializes a specific object, calls a helper to populate a stack
 *   buffer, and then loops to copy 12 or 28 bytes to param_3 via
 *   settings_snap_set_word. It returns 0 on success or specific error codes (0x82,
 *   0x83, 0x84) on failure or invalid mode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "settings_snapshot.h"
#include "cpucom_status_ctx.h"
#include "cpucom_camera_channel.h"
#include "cpucom_strobe_pre_bch.h"
#include "cpucom_strobe_pre_ach.h"
#include "cpucom_ae_ram_dump.h"
#include "cpucom_pkt_t.h"
#include "cpucom_pkt_m.h"
#include "cpucom_eeprom_dump_pkt.h"
#include "cpucom_ae_info.h"
#include "cpucom_status_channel.h"

uint32_t dispatch_mode_data_transfer(cls_1059e728 *param_1,uint32_t param_2,int param_3)

{
  uint8_t uVar1;
  bool bVar2;
  int iVar3;
  byte bVar4;
  uint uVar5;
  uint32_t uVar6;
  cls_105a6abc acStack_c4 [5];
  cls_105a6d44 acStack_b0 [5];
  cls_105a6dd4 acStack_9c [5];
  cls_105a6e1c acStack_88 [5];
  cls_105a6bdc acStack_74 [9];
  cls_105a6c24 acStack_50 [9];
  cls_105a6b94 acStack_2c [9];
  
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
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_ae_info_new((CpucomAeInfo *)(acStack_c4));
      cpucom_status_get_pkt_c((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_c4);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_ae_info_mask_byte((CpucomAeInfo *)(acStack_c4),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_ae_info_delete((CpucomAeInfo *)(acStack_c4),2);
      uVar6 = 0;
      break;
    case 1:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_ae_ram_dump_new((CpucomAeRamDump *)(uintptr_t)(acStack_b0));
      cpucom_status_get_pkt_j((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_b0);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_ae_ram_dump_mask_byte((CpucomAeRamDump *)(uintptr_t)(acStack_b0), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_ae_ram_dump_delete((CpucomAeRamDump *)(uintptr_t)(acStack_b0), 2);
      uVar6 = 0;
      break;
    case 2:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_strobe_pre_ach_new((CpucomStrobePreAch *)(uintptr_t)(acStack_9c));
      cpucom_status_get_pkt_k((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_9c);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_strobe_pre_ach_mask_byte((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_strobe_pre_ach_delete((CpucomStrobePreAch *)(uintptr_t)(acStack_9c), 2);
      uVar6 = 0;
      break;
    case 3:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x10);
      cpucom_strobe_pre_bch_new((CpucomStrobePreBch *)(uintptr_t)(acStack_88));
      cpucom_status_get_pkt_l((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_88);
      uVar5 = 0;
      iVar3 = 3;
      do {
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_strobe_pre_bch_mask_byte((CpucomStrobePreBch *)(uintptr_t)(acStack_88), uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_strobe_pre_bch_delete((CpucomStrobePreBch *)(uintptr_t)(acStack_88), 2);
      uVar6 = 0;
      break;
    case 4:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_pkt_m_new((CpucomPktM *)(acStack_74));
      cpucom_status_get_pkt_m((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_74);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_pkt_m_mask_byte((CpucomPktM *)(acStack_74),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_pkt_m_delete((CpucomPktM *)(acStack_74),2);
      uVar6 = 0;
      break;
    case 5:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0);
      iVar3 = cpucom_cam_cmd_0x89((CpucomCameraChannel *)(uintptr_t)((int *)param_1->field_0xc));
      if (iVar3 == 0) {
        uVar6 = 0x82;
      }
      else {
        uVar6 = 0;
      }
      break;
    case 6:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_eeprom_dump_pkt_new((CpucomEepromDumpPkt *)(acStack_50));
      cpucom_status_get_pkt_o((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_50);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_eeprom_dump_pkt_mask_byte((CpucomEepromDumpPkt *)(acStack_50),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_eeprom_dump_pkt_delete((CpucomEepromDumpPkt *)(acStack_50),2);
      uVar6 = 0;
      break;
    case 7:
      settings_snap_set_header_b((SettingsSnapshot *)(uintptr_t)(param_3), 0x20);
      cpucom_pkt_t_new((CpucomPktT *)(acStack_2c));
      cpucom_status_get_pkt_t((CpucomStatusChannel *)(uintptr_t)(param_1->field_0x8),acStack_2c);
      uVar5 = 0;
      iVar3 = 7;
      do {
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 1 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 1);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 2 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 2);
        bVar4 = cpucom_pkt_t_mask_byte((CpucomPktT *)(acStack_2c),uVar5 + 3 & 0xff,0xff);
        settings_snap_set_word((SettingsSnapshot *)(uintptr_t)(param_3), (uint)bVar4, uVar5 + 3);
        iVar3 = iVar3 + -1;
        uVar5 = uVar5 + 4;
      } while (-1 < iVar3);
      cpucom_pkt_t_delete((CpucomPktT *)(acStack_2c),2);
      uVar6 = 0;
      break;
    default:
      uVar6 = 0x83;
    }
  }
  else {
    uVar6 = 0x84;
  }
  return uVar6;
}
