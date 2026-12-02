/* @k10d validate_queue_node_index @ 0x1000d83c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int validate_queue_node_index(void)

{
  short sVar1;
  int r1_in;
  int r2_in;
  int r3_in;
  ushort *caller_r8;
  short *caller_r9;
  int caller_r10;
  
  do {
    sVar1 = (short)r1_in;
    r1_in = (int)(short)(sVar1 + 1);
    if (*caller_r9 <= r1_in) goto store_queue_node_state_1000d848;
  } while (*(short *)(r1_in * 0x10 + r3_in) != -2);
  caller_r10 = (int)(short)(sVar1 + 2);
store_queue_node_state_1000d848:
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
