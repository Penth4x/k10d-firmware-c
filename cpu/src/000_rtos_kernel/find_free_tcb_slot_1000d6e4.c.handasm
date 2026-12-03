/* @k10d find_free_tcb_slot_1000d6e4 @ 0x1000d6e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_tcb_slot_1000d6e4(ushort *param_1)

{
  int iVar1;
  int caller_r10;
  
  if ((*param_1 & 0xfff9) == 0) {
    if (*(int *)(param_1 + 6) == 0) {
      caller_r10 = E_PAR;
    }
    else {
      iVar1 = 0;
      if (0 < DAT_10011d38/*ROM*/) {
        do {
          if (*(int *)(iVar1 * 0x1c + DAT_10011cf4/*ROM*/) == 0) {
            caller_r10 = (int)(short)((short)iVar1 + 1);
            break;
          }
          iVar1 = (int)(short)((short)iVar1 + 1);
        } while (iVar1 < DAT_10011d38/*ROM*/);
      }
      if (iVar1 < DAT_10011d38/*ROM*/) {
        insert_into_timeout_queue_1000f6b4((short)caller_r10,param_1);
      }
      else {
        caller_r10 = E_NOID;
      }
    }
  }
  else {
    caller_r10 = E_RSATR;
  }
  return caller_r10;
}
