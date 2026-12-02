/* @k10d request_scheduler_reschedule @ 0x1000f65c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void request_scheduler_reschedule(void)

{
  reschedule_raise_dicr();
  return;
}
