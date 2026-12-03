/* @k10d store_queue_node_state_1000d848 @ 0x1000d848
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_queue_node_state_1000d848(void)

{
  int r1_in;
  int r2_in;
  ushort *caller_r8;
  int caller_r10;
  
  if (r1_in < r2_in) {
    if ((*caller_r8 & 2) != 0) {
      if ((short)caller_r8[1] < 1) {
        return;
      }
      *(ushort *)(caller_r10 * 0x10 + DAT_10011d08/*ROM*/ + -10) = caller_r8[1];
    }
    initialize_timeout_queue_node_1000f778(caller_r10,caller_r8);
  }
  return;
}
