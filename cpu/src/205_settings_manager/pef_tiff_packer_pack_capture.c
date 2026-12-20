/* @k10d pef_tiff_packer_pack_capture @ 0x104a159c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t pef_tiff_packer_pack_capture(cls_105b5d3c *param_1,int *param_2)

{
  int iVar1;
  uint32_t uVar2;
  uint32_t *puVar3;
  
  param_1->field_0x4 = (uint32_t)(param_2);
  puVar3 = (uint32_t *)*param_2;
  param_1->field_0xc = (uint32_t)(puVar3);
  param_1->field_0x10 = puVar3[4];
  iVar1 = pef_tiff_packer_build_capture((uint32_t)param_1);
  if (iVar1 == 0) {
    uVar2 = 0;
  }
  else {
    uVar2 = (((vtbl_entry*)(param_1->field_0x1c))[8].fn)
                      ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x1c))[8].adj);
  }
  return uVar2;
}
