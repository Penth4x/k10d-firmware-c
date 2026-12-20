/* @k10d cpucom_be16_req_set_u16_3 @ 0x1046380c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_be16_req_set_u16_3(void *param_1,uint32_t param_2)

{
  *(char *)((int)param_1 + 6) = (char)((uint)param_2 >> 8);
  *(char *)((int)param_1 + 7) = (char)param_2;
  return;
}
