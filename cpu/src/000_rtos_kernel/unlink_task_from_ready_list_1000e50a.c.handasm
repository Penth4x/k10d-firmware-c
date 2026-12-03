/* @k10d unlink_task_from_ready_list_1000e50a @ 0x1000e50a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t unlink_task_from_ready_list_1000e50a(void)

{
  int iVar1;
  int caller_r8;
  
  ready_list_unlink(_DAT_6a003758);
  iVar1 = (int)_DAT_6a003758;
  *(uint8_t *)(_DAT_6a003758 * 0x44 + 0x6a001c06) = 4;
  *(uint8_t *)(iVar1 * 0x44 + 0x6a001c07) = 1;
  subtract_timeout_from_queue(caller_r8);
  return 0;
}
