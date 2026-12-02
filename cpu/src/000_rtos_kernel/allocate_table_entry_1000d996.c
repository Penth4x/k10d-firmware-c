/* @k10d allocate_table_entry_1000d996 @ 0x1000d996
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_table_entry_1000d996(void)

{
  int r0_in;
  int iVar1;
  short *caller_r8;
  uint16_t *caller_r9;
  int caller_r10;
  
  if ((r0_in == 3) && (((short)caller_r9[1] < 1 || (DAT_10011d4c/*ROM*/ < (short)caller_r9[1])))) {
    caller_r10 = E_PAR;
  }
  else {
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
  }
  return caller_r10;
}
