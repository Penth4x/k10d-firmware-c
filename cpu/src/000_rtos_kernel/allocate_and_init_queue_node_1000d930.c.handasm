/* @k10d allocate_and_init_queue_node_1000d930 @ 0x1000d930
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void allocate_and_init_queue_node_1000d930(void)

{
  int r1_in;
  int r2_in;
  int iVar1;
  uint16_t *caller_r8;
  int caller_r9;
  int caller_r14;
  
  if ((r1_in < r2_in) &&
     ((*(int *)(caller_r14 + -4) != 0 ||
      (iVar1 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 2),(uint32_t *)(caller_r14 + -4)), iVar1 == 1))))
  {
    init_timeout_queue_node(caller_r9,caller_r8,*(void **)(caller_r14 + -4));
  }
  return;
}
