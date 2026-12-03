/* @k10d allocate_queue_node_slot @ 0x1000d80e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_queue_node_slot(void)

{
  int iVar1;
  ushort *caller_r8;
  short *caller_r9;
  int caller_r10;
  
  iVar1 = 0;
  if (0 < *caller_r9) {
    do {
      if (*(short *)(iVar1 * 0x10 + DAT_10011d08/*ROM*/) == -2) {
        caller_r10 = (int)(short)((short)iVar1 + 1);
        break;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < *caller_r9);
  }
  if (iVar1 < *caller_r9) {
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
