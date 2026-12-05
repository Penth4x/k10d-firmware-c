/* @k10d store_value_and_dispatch_callback @ 0x1036e982
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 026_sr_mode_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_value_and_dispatch_callback(cls_10557f3c *obj, uint32_t value)
{
  uint8_t status_byte;

  obj->field_0xb0 = value;
  status_byte = (*(code *)0x1036ff30/*ROM*/)(obj);
  set_setting_0x70((int *)(0x800158d4/*SDRAM*/), (uint32_t)(status_byte));
  return;
}
