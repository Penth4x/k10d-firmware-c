/* @k10d cpucom_ae_ram_dump_mask_byte @ 0x1045fe48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

byte cpucom_ae_ram_dump_mask_byte(cls_105a6d44 *param_1,int param_2,byte param_3)

{
  return *(byte *)((int)&param_1[1].field_0x0 + param_2) & param_3;
}
