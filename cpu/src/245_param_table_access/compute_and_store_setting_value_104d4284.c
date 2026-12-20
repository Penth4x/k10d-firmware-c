/* @k10d compute_and_store_setting_value_104d4284 @ 0x104d4284
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 245_param_table_access (unit names are model-proposed)
 * purpose:
 *   Computes a value from a virtual method call and stores it via setting_set.
 * summary:
 *   Creates a temporary object of class cls_105a6d8c, calls virtual slot 2
 *   (cpucom_body_status_get_field) with argument 0x2b to retrieve a value. If the
 *   result is less than 1, it defaults to 0x50; otherwise it scales the result using the
 *   formula (result - 1) * 0x80 + 0x160. The computed value and the lower byte of param_2
 *   are written to the settings block at offset 0x14 of param_1 using setting_set. The
 *   temporary object is then deleted.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "camera_settings_store.h"
#include "cpucom_body_status.h"
#include "cpucom_status_channel.h"

uint32_t compute_and_store_setting_value_104d4284(int param_1,uint param_2)

{
  int iVar1;
  cls_105a6d8c acStack_24 [7];
  
  cpucom_body_status_new((CpucomBodyStatus *)(uintptr_t)(acStack_24));
  cpucom_status_get_pkt_b((CpucomStatusChannel *)(uintptr_t)(*(int *)(param_1 + 8)),acStack_24);
  iVar1 = cpucom_body_status_get_field((CpucomBodyStatus *)(uintptr_t)(acStack_24), 0x2b);
  if (iVar1 < 1) {
    iVar1 = 0x50;
  }
  else {
    iVar1 = (iVar1 + -1) * 0x80 + 0x160;
  }
  setting_set((CameraSettingsStore *)(uintptr_t)(*(int *)(param_1 + 0x14)),iVar1,param_2 & 0xff);
  cpucom_body_status_delete((CpucomBodyStatus *)(uintptr_t)(acStack_24), 2);
  return 0;
}
