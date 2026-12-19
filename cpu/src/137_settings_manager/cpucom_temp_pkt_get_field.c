/* @k10d cpucom_temp_pkt_get_field @ 0x10460694
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int cpucom_temp_pkt_get_field(cls_105a6f3c *param_1,int param_2)

{
  return (int)(signed char)((uint8_t *)((uint8_t *)param_1 + 0x4))[param_2];
}
