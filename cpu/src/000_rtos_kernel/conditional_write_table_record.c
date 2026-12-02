/* @k10d conditional_write_table_record @ 0x1000d9f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void conditional_write_table_record(void)

{
  int r0_in;
  int r1_in;
  uint16_t *caller_r9;
  short caller_r10;
  
  if (r0_in < r1_in) {
    initialize_queue_node_1000f904(caller_r10,caller_r9);
  }
  return;
}
