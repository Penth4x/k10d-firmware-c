/* @k10d apply_three_setting_groups @ 0x104d36e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Reads three parameter groups from a source object and writes them to the settings block
 *   via setting_set.
 * summary:
 *   The function creates a temporary object, populates it from param_1, and extracts three
 *   sets of byte values (param_2, param_3, param_4) using helper functions. It then writes
 *   these values into the settings block pointed to by *(param_1 + 0x14) using setting_set,
 *   with indices offset by a calculated base value (iVar1 * 0x80). The specific indices
 *   suggest writing to multiple related settings (e.g., 4,7,10 for the first group).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "camera_settings_store.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"
#include "ev_display_mapping.h"

uint32_t apply_three_setting_groups(int param_1,uint param_2,uint param_3,uint param_4)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  uint uVar4;
  uint32_t uVar5;
  int iVar6;
  int *piVar7;
  uint8_t local_6c [12];
  int iStack_50;
  cls_105a6d8c acStack_30 [7];
  byte auStack_11[9];
  
  piVar7 = (int *)local_6c;
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_30));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_30);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0x2b);
  iVar2 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 3);
  uVar3 = uVar3 & 0xff;
  uVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_30), 0x29);
  uVar4 = uVar4 & 0xff;
  uVar5 = get_or_init_heap_block();
  auStack_11[0] = 0;
  iStack_50 = 0xff;
  auStack_11[2] = 0;
  auStack_11[1] = 0;
  if (0 < (int)param_2) {
    iStack_50 = ev_map_keycode_to_index(uVar5,param_2 & 0xffff);
    *piVar7 = (int)&auStack_11[0];
    piVar7[1] = (int)&auStack_11[2];
    piVar7[2] = (int)&auStack_11[1];
    lookup_three_byte_table_entry_1045a78c(uVar5,iStack_50,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  auStack_11[3] = 0;
  auStack_11[5] = 0;
  auStack_11[4] = 0;
  if (0 < (int)param_3) {
    iVar6 = ev_map_keycode_to_index(uVar5,param_3 & 0xffff);
    *piVar7 = (int)&auStack_11[3];
    piVar7[1] = (int)&auStack_11[5];
    piVar7[2] = (int)&auStack_11[4];
    lookup_three_byte_table_entry_1045a814(uVar5,iVar6,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  auStack_11[6] = 0;
  auStack_11[8] = 0;
  auStack_11[7] = 0;
  if (0 < (int)param_4) {
    iVar6 = ev_map_keycode_to_index(uVar5,param_4 & 0xffff);
    *piVar7 = (int)&auStack_11[6];
    piVar7[1] = (int)&auStack_11[8];
    piVar7[2] = (int)&auStack_11[7];
    lookup_three_byte_table_entry_1045a78c(uVar5,iVar6,uVar4,uVar3,(uint8_t *)*piVar7,(uint8_t *)piVar7[1],
                 (uint8_t *)piVar7[2]);
  }
  if (iVar1 < 1) {
    if (iVar2 == 0xf) {
      if (0 < (int)param_2) {
        setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x69,iStack_50);
      }
    }
    else {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),4,(uint)auStack_11[0]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),7,(uint)auStack_11[1]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),10,(uint)auStack_11[2]);
    }
    if (0 < (int)param_3) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),5,(uint)auStack_11[3]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),8,(uint)auStack_11[4]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xb,(uint)auStack_11[5]);
    }
    if (0 < (int)param_4) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),6,(uint)auStack_11[6]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),9,(uint)auStack_11[7]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0xc,(uint)auStack_11[8]);
    }
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80;
    if (iVar2 == 0xf) {
      if (0 < (int)param_2) {
        setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x179,iStack_50);
      }
    }
    else {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 300,(uint)auStack_11[0]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12f,(uint)auStack_11[1]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x132,(uint)auStack_11[2]);
    }
    if (0 < (int)param_3) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12d,(uint)auStack_11[3]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x130,(uint)auStack_11[4]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x133,(uint)auStack_11[5]);
    }
    if (0 < (int)param_4) {
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x12e,(uint)auStack_11[6]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x131,(uint)auStack_11[7]);
      setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x134,(uint)auStack_11[8]);
    }
  }
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_30), 2);
  return 0;
}
