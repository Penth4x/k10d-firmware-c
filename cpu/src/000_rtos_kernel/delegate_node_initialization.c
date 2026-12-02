/* @k10d delegate_node_initialization @ 0x1000d7d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void delegate_node_initialization(void)

{
  short caller_r9;
  uint16_t *caller_r10;
  
  write_timeout_queue_node(caller_r9,caller_r10);
  return;
}
