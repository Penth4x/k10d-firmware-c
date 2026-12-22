/* @k10d write_setting_entry_with_index @ 0x104d3b6a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a setting index from a class object and writes three byte values to the
 *   settings block.
 * summary:
 *   Instantiates a temporary cls_105a6d8c object, initializes it via
 *   cpucom_status_get_pkt_b, and queries two virtual slots (0x2b and 3) to derive an index.
 *   It calls ev_quantize_exposure_value to compute a value, then uses setting_set to write
 *   param_2, the computed value, and param_5 to the settings block at an offset determined
 *   by the index (either fixed 0x6a-0x6c or calculated as (index-1)*0x80 + 0x17a-0x17c).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_exposure_table_helper.h"
#include "camera_settings_store.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"
#include "ev_display_mapping.h"

uint32_t write_setting_entry_with_index(int param_1,uint param_2,uint32_t param_3,uint32_t param_4,uint param_5)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  uVar2 = get_or_init_heap_block();
  uVar3 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 3);
  uVar2 = ev_quantize_exposure_value(uVar2,param_3,param_4,uVar3 & 0xff);
  if (iVar1 < 1) {
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x6a,param_2 & 0xff);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),0x6b,uVar2);
    iVar1 = 0x6c;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80;
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x17a,param_2 & 0xff);
    setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1 + 0x17b,uVar2);
    iVar1 = iVar1 + 0x17c;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_5 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}
