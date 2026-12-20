/* @k10d exif_jpeg_packer_set_buffer @ 0x1049f660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 205_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t exif_jpeg_packer_set_buffer(cls_105b5bd0 *param_1,int *param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = *param_2;
  param_1->field_0x14 = iVar2;
  iVar1 = param_2[1];
  param_1->field_0x18 = iVar1;
  param_1->field_0x2c = iVar2 + 0xc;
  param_1->field_0x30 = iVar1 + -0xc;
  FUN_104a77a0((int)(&param_1->field_0x28), (uint8_t)(1));
  return 1;
}
