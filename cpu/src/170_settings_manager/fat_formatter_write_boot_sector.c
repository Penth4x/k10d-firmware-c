/* @k10d fat_formatter_write_boot_sector @ 0x1047e9a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 170_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void fat_formatter_write_boot_sector(cls_105aaebc *param_1, uint32_t param_2)
{
  if (param_1->field_0x28 == 0x20) {
    fat_formatter_write_fat32_boot((int *)(uint32_t)param_1,(uint32_t)param_2);
  }
  else {
    fat_formatter_write_fat16_boot((int *)(uint32_t)param_1,(uint32_t)param_2);
  }
  return;
}
