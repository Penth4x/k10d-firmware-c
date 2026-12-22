/* @k10d build_settings_output_array @ 0x104d345a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Populates a 30-element integer array with values extracted from a settings object and
 *   helper calculations.
 * summary:
 *   The function refreshes the settings working copy, instantiates a temporary object
 *   (cls_105a6d8c), and fills param_2 with 30 integers. Most values are retrieved via
 *   virtual method slot 2 (cpucom_body_status_get_field) from the temporary object
 *   using specific indices, while others are derived from setting_get and helper functions
 *   lookup_two_byte_table_entry_1045a6c0 and ev_map_code_to_value. It returns the constant
 *   0x1e (30), indicating the number of elements written.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "camera_settings_store.h"
#include "camera_settings_mgr.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"
#include "ev_display_mapping.h"

uint32_t build_settings_output_array(int param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  int iVar5;
  uint uVar6;
  ushort uVar7;
  uint8_t *puVar8;
  uint8_t auStack_44 [4];
  cls_105a6d8c acStack_24 [7];
  
  puVar8 = auStack_44;
  settings_refresh_working_copy((CameraSettingsStore *)(uintptr_t)(*(void **)(param_1 + 0x14)));
  iVar1 = camera_settings_mgr_get_instance();
  iVar1 = *(int *)(iVar1 + 4);
  uVar2 = get_or_init_heap_block();
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
  iVar1 = setting_get((CameraSettingsStore *)(uintptr_t)(iVar1),0xb3);
  iVar4 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0);
  *param_2 = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 1);
  param_2[1] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  param_2[2] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 6);
  param_2[3] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 7);
  param_2[4] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 8);
  param_2[5] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 9);
  param_2[6] = iVar5;
  iVar5 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 10);
  param_2[7] = iVar5;
  uVar6 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xb);
  puVar8[3] = (char)iVar4;
  uVar7 = lookup_two_byte_table_entry_1045a6c0(uVar2,uVar6 & 0xff,iVar1,uVar3 & 0xff,puVar8[3]);
  param_2[8] = (uint)uVar7;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xc);
  param_2[9] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xd);
  param_2[10] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xe);
  param_2[0xb] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0xf);
  param_2[0xc] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x10);
  param_2[0xd] = iVar1;
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x11);
  iVar1 = ev_map_code_to_value(uVar2,uVar3 & 0xff);
  param_2[0xe] = iVar1;
  param_2[0xf] = 10;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x12);
  param_2[0x10] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x13);
  param_2[0x11] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x14);
  param_2[0x12] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x15);
  param_2[0x13] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x16);
  param_2[0x14] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x19);
  param_2[0x15] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1a);
  param_2[0x16] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1d);
  param_2[0x17] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x1e);
  param_2[0x18] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x27);
  param_2[0x19] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x28);
  param_2[0x1a] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  param_2[0x1b] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2c);
  param_2[0x1c] = iVar1;
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2d);
  param_2[0x1d] = iVar1;
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0x1e;
}
