/* @k10d allocate_and_init_queue_node_1000d90c @ 0x1000d90c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_init_queue_node_1000d90c(int param_1)

{
  int r1_in;
  int r2_in;
  short *r3_in;
  int iVar1;
  uint16_t *caller_r8;
  int caller_r9;
  int caller_r14;
  
  do {
    if (*(short *)(r1_in * 0x20 + param_1) == -2) {
      caller_r9 = (int)(short)((short)r1_in + 1);
      break;
    }
    r1_in = (int)(short)((short)r1_in + 1);
  } while (r1_in < *r3_in);
  if (r1_in < r2_in) {
    if ((*(int *)(caller_r14 + -4) == 0) &&
       (iVar1 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 2),(uint32_t *)(caller_r14 + -4)), iVar1 != 1)) {
      caller_r9 = E_NOMEM;
    }
    else {
      init_timeout_queue_node(caller_r9,caller_r8,*(void **)(caller_r14 + -4));
    }
  }
  else {
    caller_r9 = E_NOID;
  }
  return caller_r9;
}
