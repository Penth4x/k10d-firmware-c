/* @k10d find_free_node_slot_1000d726 @ 0x1000d726
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_node_slot_1000d726(void)

{
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  ushort *caller_r9;
  int caller_r10;
  
  do {
    if (*(int *)(r0_in * 0x1c + r3_in) == 0) {
      caller_r10 = (int)(short)((short)r0_in + 1);
      break;
    }
    r0_in = (int)(short)((short)r0_in + 1);
  } while (r0_in < *caller_r8);
  if (r0_in < r1_in) {
    insert_into_timeout_queue_1000f6b4((short)caller_r10,caller_r9);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
