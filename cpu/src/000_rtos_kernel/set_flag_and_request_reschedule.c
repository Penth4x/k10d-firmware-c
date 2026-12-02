/* @k10d set_flag_and_request_reschedule @ 0x1000d248
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_flag_and_request_reschedule(void)

{
  _DAT_6a003aa4 = 0x8000;
  reschedule_raise_dicr();
  return;
}
