/* @k10d conditional_write_event_record @ 0x1000da9a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void conditional_write_event_record(void)

{
  int r1_in;
  int r2_in;
  uint16_t *caller_r8;
  short caller_r10;
  
  if (r1_in < r2_in) {
    write_task_control_block_entry(caller_r10,caller_r8);
  }
  return;
}
