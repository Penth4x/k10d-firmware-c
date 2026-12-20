/* @k10d cpucom_be16_req_set_u16_7 @ 0x10463844
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_be16_req_set_u16_7(void *param_1,uint32_t param_2)

{
  *(char *)((int)param_1 + 0xe) = (char)((uint)param_2 >> 8);
  *(char *)((int)param_1 + 0xf) = (char)param_2;
  return;
}
