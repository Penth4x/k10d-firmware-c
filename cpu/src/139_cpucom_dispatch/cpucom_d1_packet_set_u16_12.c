/* @k10d cpucom_d1_packet_set_u16_12 @ 0x10463996
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_d1_packet_set_u16_12(void *param_1,uint32_t param_2)

{
  *(char *)((int)param_1 + 0x18) = (char)((uint)param_2 >> 8);
  *(char *)((int)param_1 + 0x19) = (char)param_2;
  return;
}
