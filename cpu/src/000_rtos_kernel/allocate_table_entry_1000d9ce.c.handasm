/* @k10d allocate_table_entry_1000d9ce @ 0x1000d9ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_table_entry_1000d9ce(void)

{
  int r0_in;
  int r1_in;
  int r3_in;
  short *caller_r8;
  uint16_t *caller_r9;
  int caller_r10;
  
  do {
    if (*(short *)(r0_in * 0xe + r3_in) == -2) {
      caller_r10 = (int)(short)((short)r0_in + 1);
      break;
    }
    r0_in = (int)(short)((short)r0_in + 1);
  } while (r0_in < *caller_r8);
  if (r0_in < r1_in) {
    initialize_queue_node_1000f904((short)caller_r10,caller_r9);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
