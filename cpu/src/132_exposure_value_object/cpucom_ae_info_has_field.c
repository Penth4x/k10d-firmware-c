/* @k10d cpucom_ae_info_has_field @ 0x1045f2bc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

bool cpucom_ae_info_has_field(cls_105a6abc *param_1,int param_2)

{
  return (*(byte *)((int)&param_1[1].field_0x0 + *(int *)(DAT_105a5f04/*ROM*/ + param_2 * 8)) &
         DAT_105a5f08[param_2 * 8]) != 0;
}
