/* @k10d query_class_property_value @ 0x104aa758
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Instantiates a temporary object, sets a property from param_1, and queries its state
 *   via virtual slot 2.
 * summary:
 *   The function allocates a stack instance of cls_105a5d5c, calls cpucom_batt_info_copy_in to
 *   initialize it with the value at param_1+0xc, and then invokes virtual method slot 2
 *   (cpucom_batt_info_get_field) with argument 3. The return value is clamped to the
 *   range 0-4, mapping any other result to 0. The object is destroyed before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_batt_info.h"

uint32_t battery_monitor_get_body_level(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)(uintptr_t)(*(int *)(param_1 + 0xc)));
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),3);
  if (iVar1 == 1) {
    uVar2 = 1;
  }
  else if (iVar1 == 2) {
    uVar2 = 2;
  }
  else if (iVar1 == 3) {
    uVar2 = 3;
  }
  else if (iVar1 == 4) {
    uVar2 = 4;
  }
  else {
    uVar2 = 0;
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}
