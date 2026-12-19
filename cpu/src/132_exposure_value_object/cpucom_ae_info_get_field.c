/* @k10d cpucom_ae_info_get_field @ 0x1045f29e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_ae_info_get_field(cls_105a6abc *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 * 8;
  return (int)(uint)(*(byte *)((int)&param_1[1].field_0x0 + *(int *)(DAT_105a5f04/*ROM*/ + iVar1)) &
                    DAT_105a5f08[iVar1]) >> (DAT_105a5f09[iVar1] & 0x1f);
}
