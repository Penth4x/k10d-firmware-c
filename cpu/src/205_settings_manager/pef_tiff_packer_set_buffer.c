/* @k10d pef_tiff_packer_set_buffer @ 0x104a1564
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t pef_tiff_packer_set_buffer(cls_105b5d3c *param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  param_1->field_0x14 = *param_2;
  uVar1 = param_2[1];
  param_1->field_0x18 = uVar1;
  param_1->field_0x28 = param_1->field_0x14;
  param_1->field_0x2c = uVar1;
  FUN_104a77a0((int)(&param_1->field_0x24), (uint8_t)(1));
  return 1;
}
