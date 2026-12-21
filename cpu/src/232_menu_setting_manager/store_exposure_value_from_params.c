/* @k10d store_exposure_value_from_params @ 0x104c4480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 232_menu_setting_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
uint32_t store_exposure_value_from_params(cls_105b9574 *param_1,int param_2,int *param_3)

{
  int iVar1;
  uint32_t bit;
  
  if (param_2 != 0x10009) {
    if (param_2 < 0x1000a) {
      if (param_2 != 0x10008) {
        return 0;
      }
    }
    else if ((param_2 != 0x1000d) && (param_2 != 0x41000)) {
      return 0;
    }
  }
  iVar1 = *param_3;
  if (iVar1 == 3) {
    param_1->field_0x3c = (param_3[2] * 100) / param_3[3];
    bit = 0x1000000;
  }
  else if (iVar1 == 0) {
    param_1->field_0x40 = 1;
    bit = 0x2000000;
  }
  else if (iVar1 == 1) {
    param_1->field_0x44 = param_3[1];
    param_1->field_0x40 = 0;
    bit = 0x4000000;
  }
  else {
    if (iVar1 != 2) {
      return 0;
    }
    param_1->field_0x40 = 1;
    bit = 0x8000000;
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0x34), bit);
  return 0;
}
