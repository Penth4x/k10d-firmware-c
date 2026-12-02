/* @k10d delegate_list_node_init @ 0x1000d756
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void delegate_list_node_init(void)

{
  ushort *caller_r9;
  short caller_r10;
  
  insert_into_timeout_queue_1000f6b4(caller_r10,caller_r9);
  return;
}
