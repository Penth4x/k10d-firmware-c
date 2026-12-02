/* @k10d create_kernel_task @ 0x1000f3da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void create_kernel_task(void)

{
  task_create_and_readylist(0,_DAT_6a001c28);
  return;
}
