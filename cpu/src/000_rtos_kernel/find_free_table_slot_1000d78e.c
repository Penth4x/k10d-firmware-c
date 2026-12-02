/* @k10d find_free_table_slot_1000d78e @ 0x1000d78e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_table_slot_1000d78e(void)

{
  int iVar1;
  short *caller_r8;
  int caller_r9;
  uint16_t *caller_r10;
  
  iVar1 = 0;
  if (0 < *caller_r8) {
    do {
      if (*(short *)(iVar1 * 0xc + DAT_10011d10/*ROM*/) == -2) {
        caller_r9 = (int)(short)((short)iVar1 + 1);
        break;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < *caller_r8);
  }
  if (iVar1 < *caller_r8) {
    write_timeout_queue_node((short)caller_r9,caller_r10);
  }
  else {
    caller_r9 = E_NOID;
  }
  return caller_r9;
}
