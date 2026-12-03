/* @k10d allocate_and_init_list_node @ 0x1000d6b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_init_list_node(void)

{
  short sVar1;
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  int caller_r9;
  ushort *caller_r10;
  
  do {
    sVar1 = (short)r0_in;
    r0_in = (int)(short)(sVar1 + 1);
    if (*caller_r8 <= r0_in) goto conditional_initialize_list_node_1000d6c0;
  } while (*(int *)(r0_in * 0x18 + r3_in) != 0);
  caller_r9 = (int)(short)(sVar1 + 2);
conditional_initialize_list_node_1000d6c0:
  if (r0_in < r1_in) {
    insert_timeout_queue_node((short)caller_r9,caller_r10);
  }
  else {
    caller_r9 = E_NOID;
  }
  return caller_r9;
}
