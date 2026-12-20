/* @k10d cpucom_cmd03_hi_byte @ 0x104641be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint cpucom_cmd03_hi_byte(void *param_1,int param_2)

{
  return param_2 >> 8 & 0xff;
}
