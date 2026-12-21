/* @k10d dispatch_class_state_two_or_three @ 0x104aa6f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 209_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructs a cls_105a5d5c object, queries its state, and dispatches to a handler for
 *   state 2 or 3.
 * summary:
 *   The function allocates a cls_105a5d5c instance on the stack and initializes it using a
 *   value from param_1+0xc. It calls virtual slot 2 (cpucom_batt_info_get_field) to
 *   retrieve a state code. If the code is 2, it calls query_class_property_value; if 3, it
 *   calls query_class_state_value_104aa7c2. The result of the dispatched handler is
 *   returned, and the object is destroyed before exit.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_batt_info.h"

uint32_t battery_monitor_get_active_level(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  cls_105a5d5c acStack_14 [3];
  
  cpucom_batt_info_new((CpucomBattInfo *)(uintptr_t)(acStack_14));
  cpucom_batt_info_copy_in((CpucomBattInfo *)(uintptr_t)(acStack_14),(void *)(uintptr_t)(*(int *)(param_1 + 0xc)));
  iVar1 = cpucom_batt_info_get_field((CpucomBattInfo *)(uintptr_t)(acStack_14),0);
  uVar2 = 0;
  if (iVar1 == 2) {
    uVar2 = battery_monitor_get_body_level(param_1);
  }
  else if (iVar1 == 3) {
    uVar2 = battery_monitor_get_grip_level(param_1);
  }
  cpucom_batt_info_delete((CpucomBattInfo *)(uintptr_t)(acStack_14),2);
  return uVar2;
}
