/* @k10d extract_bitfield_from_byte_array @ 0x1045f29e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int extract_bitfield_from_byte_array(cls_105a6abc *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = param_2 * 8;
  return (int)(uint)(*(byte *)((int)&param_1[1].field_0x0 + *(int *)((uint8_t *)&DAT_105a5f04/*ROM*/ + iVar1)) &
                    ((uint8_t *)&DAT_105a5f08/*ROM*/)[iVar1]) >> (((uint8_t *)&DAT_105a5f09/*ROM*/)[iVar1] & 0x1f);
}
