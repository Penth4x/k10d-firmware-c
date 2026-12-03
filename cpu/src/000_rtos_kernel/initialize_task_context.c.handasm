/* @k10d initialize_task_context @ 0x1000f3f6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void initialize_task_context(void)

{
  uint32_t caller_r8;
  int caller_r9;
  
  if (DAT_10011d4c/*ROM*/ < 0x400) {
    ready_list_insert((short)caller_r9);
  }
  setup_task_stack(caller_r9,caller_r8);
  return;
}
