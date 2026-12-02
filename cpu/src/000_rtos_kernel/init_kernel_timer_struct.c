/* @k10d init_kernel_timer_struct @ 0x1000f3c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void init_kernel_timer_struct(void)

{
  initialize_task_control_block_1000f994(0,(uint16_t *)&DAT_10011c28/*ROM*/,DAT_10011c3c/*ROM*/);
  task_create_and_readylist(0,_DAT_6a001c28);
  return;
}
