/* @k10d find_free_queue_slot_1000d978 @ 0x1000d978
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_queue_slot_1000d978(ushort *param_1)

{
  int iVar1;
  int caller_r10;
  
  if ((*param_1 & 0xfffc) == 0) {
    if ((*param_1 == 3) && (((short)param_1[1] < 1 || (DAT_10011d4c/*ROM*/ < (short)param_1[1])))) {
      caller_r10 = E_PAR;
    }
    else {
      iVar1 = 0;
      if (0 < DAT_10011d40/*ROM*/) {
        do {
          if (*(short *)(iVar1 * 0xe + DAT_10011d04/*ROM*/) == -2) {
            caller_r10 = (int)(short)((short)iVar1 + 1);
            break;
          }
          iVar1 = (int)(short)((short)iVar1 + 1);
        } while (iVar1 < DAT_10011d40/*ROM*/);
      }
      if (iVar1 < DAT_10011d40/*ROM*/) {
        initialize_queue_node_1000f904((short)caller_r10,param_1);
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
