/* @k10d cpucom_batt_get_active_noload_ad @ 0x1045d5ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a state value and dispatches to one of two handlers based on whether it is 2 or
 *   3.
 * summary:
 *   Calls cpucom_batt_get_kind to obtain an integer state. If the state is 2,
 *   it calls cpucom_batt_get_body_noload_ad with param_1; if 3, it calls
 *   cpucom_batt_get_grip_noload_ad with param_1; otherwise it returns 0. The return value
 *   is the result of the selected handler. The specific subsystem or meaning of the state
 *   values is not determinable from the provided pseudocode and unnamed callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_batt_get_active_noload_ad(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_batt_get_kind((int *)(uint32_t)param_1);
  if (iVar1 == 2) {
    uVar2 = cpucom_batt_get_body_noload_ad(param_1);
  }
  else if (iVar1 == 3) {
    uVar2 = cpucom_batt_get_grip_noload_ad(param_1);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
