/* @k10d store_task_state_and_reschedule_1000f5a0 @ 0x1000f5a0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_task_state_and_reschedule_1000f5a0(void)

{
  char r0_in;
  short *r1_in;
  short r2_in;
  
  *r1_in = (short)r0_in;
  r1_in[1] = r2_in;
  reschedule_raise_dicr();
  return;
}
