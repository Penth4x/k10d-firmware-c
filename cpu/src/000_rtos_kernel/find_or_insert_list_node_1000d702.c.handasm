/* @k10d find_or_insert_list_node_1000d702 @ 0x1000d702
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_or_insert_list_node_1000d702(void)

{
  int iVar1;
  short *caller_r8;
  ushort *caller_r9;
  int caller_r10;
  
  if (*(int *)(caller_r9 + 6) == 0) {
    caller_r10 = E_PAR;
  }
  else {
    iVar1 = 0;
    if (0 < *caller_r8) {
      do {
        if (*(int *)(iVar1 * 0x1c + DAT_10011cf4/*ROM*/) == 0) {
          caller_r10 = (int)(short)((short)iVar1 + 1);
          break;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < *caller_r8);
    }
    if (iVar1 < *caller_r8) {
      insert_into_timeout_queue_1000f6b4((short)caller_r10,caller_r9);
    }
    else {
      caller_r10 = E_NOID;
    }
  }
  return caller_r10;
}
