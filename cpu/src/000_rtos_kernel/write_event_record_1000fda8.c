/* @k10d write_event_record_1000fda8 @ 0x1000fda8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_event_record_1000fda8(uint32_t param_1,uint32_t param_2,short *param_3)

{
  short sVar1;
  uint16_t r1_in;
  uint16_t r2_in;
  
  sVar1 = *param_3;
  *(uint16_t *)(sVar1 * 0x44 + 0x6a001bec) = r1_in;
  *(uint16_t *)(sVar1 * 0x44 + 0x6a001bee) = r2_in;
  *(uint32_t *)(sVar1 * 0x44 + 0x6a001c1c) = param_1;
  return;
}
