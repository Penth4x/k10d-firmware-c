/* @k10d allocate_free_task_slot @ 0x1000d7f0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_free_task_slot(ushort *param_1)

{
  int iVar1;
  int caller_r10;
  
  if ((*param_1 & 0xfffc) == 0) {
    iVar1 = 0;
    if (0 < DAT_10011d42/*ROM*/) {
      do {
        if (*(short *)(iVar1 * 0x10 + DAT_10011d08/*ROM*/) == -2) {
          caller_r10 = (int)(short)((short)iVar1 + 1);
          break;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < DAT_10011d42/*ROM*/);
    }
    if (iVar1 < DAT_10011d42/*ROM*/) {
      if ((*param_1 & 2) != 0) {
        if ((short)param_1[1] < 1) {
          return E_PAR;
        }
        *(ushort *)(caller_r10 * 0x10 + DAT_10011d08/*ROM*/ + -10) = param_1[1];
      }
      initialize_timeout_queue_node_1000f778(caller_r10,param_1);
    }
    else {
      caller_r10 = E_NOID;
    }
  }
  else {
    caller_r10 = E_RSATR;
  }
  return caller_r10;
}
