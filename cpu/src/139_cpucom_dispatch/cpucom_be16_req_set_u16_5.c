/* @k10d cpucom_be16_req_set_u16_5 @ 0x10463828
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_be16_req_set_u16_5(void *param_1,uint32_t param_2)

{
  *(char *)((int)param_1 + 10) = (char)((uint)param_2 >> 8);
  *(char *)((int)param_1 + 0xb) = (char)param_2;
  return;
}
