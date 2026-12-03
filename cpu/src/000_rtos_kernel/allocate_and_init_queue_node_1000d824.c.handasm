/* @k10d allocate_and_init_queue_node_1000d824 @ 0x1000d824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_init_queue_node_1000d824(void)

{
  int r1_in;
  int r2_in;
  int r3_in;
  ushort *caller_r8;
  short *caller_r9;
  int caller_r10;
  
  do {
    if (*(short *)(r1_in * 0x10 + r3_in) == -2) {
      caller_r10 = (int)(short)((short)r1_in + 1);
      break;
    }
    r1_in = (int)(short)((short)r1_in + 1);
  } while (r1_in < *caller_r9);
  if (r1_in < r2_in) {
    if ((*caller_r8 & 2) != 0) {
      if ((short)caller_r8[1] < 1) {
        return E_PAR;
      }
      *(ushort *)(caller_r10 * 0x10 + DAT_10011d08/*ROM*/ + -10) = caller_r8[1];
    }
    initialize_timeout_queue_node_1000f778(caller_r10,caller_r8);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
