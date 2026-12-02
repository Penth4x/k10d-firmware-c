/* @k10d allocate_and_init_queue_node_1000d924 @ 0x1000d924
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_init_queue_node_1000d924(int param_1)

{
  short sVar1;
  int r1_in;
  int r2_in;
  short *r3_in;
  int iVar2;
  uint16_t *caller_r8;
  int caller_r9;
  int caller_r14;
  
  do {
    sVar1 = (short)r1_in;
    r1_in = (int)(short)(sVar1 + 1);
    if (*r3_in <= r1_in) goto allocate_and_init_queue_node_1000d930;
  } while (*(short *)(r1_in * 0x20 + param_1) != -2);
  caller_r9 = (int)(short)(sVar1 + 2);
allocate_and_init_queue_node_1000d930:
  if (r1_in < r2_in) {
    if ((*(int *)(caller_r14 + -4) == 0) &&
       (iVar2 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 2),(uint32_t *)(caller_r14 + -4)), iVar2 != 1)) {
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
