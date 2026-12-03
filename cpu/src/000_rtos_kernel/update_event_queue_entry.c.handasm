/* @k10d update_event_queue_entry @ 0x1000fd8a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void update_event_queue_entry(uint32_t param_1,uint32_t param_2,short *param_3)

{
  short sVar1;
  uint16_t r1_in;
  int r2_in;
  short *r3_in;
  
  if (r2_in == -1) {
    *r3_in = *param_3;
  }
  else {
    *(short *)(r2_in * 0x44 + 0x6a001bec) = *param_3;
  }
  sVar1 = *param_3;
  *(uint16_t *)(sVar1 * 0x44 + 0x6a001bec) = r1_in;
  *(short *)(sVar1 * 0x44 + 0x6a001bee) = (short)r2_in;
  *(uint32_t *)(sVar1 * 0x44 + 0x6a001c1c) = param_1;
  return;
}
