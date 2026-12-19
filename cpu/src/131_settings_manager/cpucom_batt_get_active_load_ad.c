/* @k10d cpucom_batt_get_active_load_ad @ 0x1045d5da
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 131_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a state query and dispatches to one of two handlers based on whether the result
 *   is 2 or 3.
 * summary:
 *   Invokes cpucom_batt_get_kind to obtain an integer state. If the state is 2,
 *   it calls cpucom_batt_get_body_load_ad with param_1; if 3, it calls
 *   cpucom_batt_get_grip_load_ad with param_1; otherwise it returns 0. The return value
 *   is the result of the selected handler.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t cpucom_batt_get_active_load_ad(void *param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = cpucom_batt_get_kind((int *)(uint32_t)param_1);
  if (iVar1 == 2) {
    uVar2 = cpucom_batt_get_body_load_ad(param_1);
  }
  else if (iVar1 == 3) {
    uVar2 = cpucom_batt_get_grip_load_ad(param_1);
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
