/* @k10d find_free_list_slot @ 0x1000d69c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_list_slot(void)

{
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  int caller_r9;
  ushort *caller_r10;
  
  do {
    if (*(int *)(r0_in * 0x18 + r3_in) == 0) {
      caller_r9 = (int)(short)((short)r0_in + 1);
      break;
    }
    r0_in = (int)(short)((short)r0_in + 1);
  } while (r0_in < *caller_r8);
  if (r0_in < r1_in) {
    insert_timeout_queue_node((short)caller_r9,caller_r10);
  }
  else {
    caller_r9 = E_NOID;
  }
  return caller_r9;
}
