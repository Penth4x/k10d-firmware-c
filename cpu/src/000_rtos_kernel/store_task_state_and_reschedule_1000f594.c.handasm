/* @k10d store_task_state_and_reschedule_1000f594 @ 0x1000f594
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_task_state_and_reschedule_1000f594(uint16_t param_1,uint32_t param_2,int param_3)

{
  int r0_in;
  uint16_t *r1_in;
  int r2_in;
  int r3_in;
  int r13_in;
  
  *(uint16_t *)(r2_in * r0_in + param_3) = param_1;
  *(uint16_t *)(r13_in + r3_in) = param_1;
  *r1_in = 0xffff;
  r1_in[1] = (short)r2_in;
  reschedule_raise_dicr();
  return;
}
