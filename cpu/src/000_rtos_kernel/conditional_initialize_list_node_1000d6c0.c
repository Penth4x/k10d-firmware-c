/* @k10d conditional_initialize_list_node_1000d6c0 @ 0x1000d6c0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void conditional_initialize_list_node_1000d6c0(void)

{
  int r0_in;
  int r1_in;
  short caller_r9;
  ushort *caller_r10;
  
  if (r0_in < r1_in) {
    insert_timeout_queue_node(caller_r9,caller_r10);
  }
  return;
}
