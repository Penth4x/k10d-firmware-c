/* @k10d compute_and_store_setting_value_104d3af8 @ 0x104d3af8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 244_menu_context_builder (unit names are model-proposed)
 * purpose:
 *   Computes a value from a virtual method call and stores it via setting_set.
 * summary:
 *   Creates a temporary object of class cls_105a6d8c, passes it to cpucom_status_get_pkt_b
 *   along with a field from param_1. Calls virtual slot 2
 *   (cpucom_body_status_get_field) on the object with argument 0x2b. Clamps the
 *   result to a minimum of 1, then transforms it using the formula (result-1)*0x80 + 0x129
 *   if greater than 1. Finally, calls setting_set to write the computed value and the low
 *   byte of param_2 into the settings block at param_1+0x14. Cleans up the temporary
 *   object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint32_t compute_and_store_setting_value_104d3af8(int param_1,uint param_2)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (iVar1 < 1) {
    iVar1 = 1;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80 + 0x129;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_2 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}
