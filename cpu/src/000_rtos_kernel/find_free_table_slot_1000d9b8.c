/* @k10d find_free_table_slot_1000d9b8 @ 0x1000d9b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_table_slot_1000d9b8(void)

{
  int iVar1;
  short *caller_r8;
  uint16_t *caller_r9;
  int caller_r10;
  
  iVar1 = 0;
  if (0 < *caller_r8) {
    do {
      if (*(short *)(iVar1 * 0xe + DAT_10011d04/*ROM*/) == -2) {
        caller_r10 = (int)(short)((short)iVar1 + 1);
        break;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < *caller_r8);
  }
  if (iVar1 < *caller_r8) {
    initialize_queue_node_1000f904((short)caller_r10,caller_r9);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
