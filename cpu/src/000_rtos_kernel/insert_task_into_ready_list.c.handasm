/* @k10d insert_task_into_ready_list @ 0x1000fa10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_task_into_ready_list(void)

{
  uint32_t caller_r8;
  int caller_r9;
  
  ready_list_insert((short)caller_r9);
  setup_task_stack(caller_r9,caller_r8);
  return;
}
