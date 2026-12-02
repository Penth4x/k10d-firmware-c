/* @k10d write_status_byte_to_task_block @ 0x1000dbb6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_status_byte_to_task_block(void)

{
  int r0_in;
  int caller_r9;
  int r12_in;
  
  *(uint8_t *)(r0_in + caller_r9 * r12_in + 0x1e) = 0x10;
  return;
}
