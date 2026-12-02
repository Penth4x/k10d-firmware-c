/* @k10d activate_task_wrapper @ 0x1000dfb2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void activate_task_wrapper(void)

{
  int r2_in;
  short caller_r8;
  int r13_in;
  
  *(uint8_t *)(r13_in + r2_in) = 2;
  ready_list_insert(caller_r8);
  return;
}
