/* @k10d allocate_and_init_queue_node_1000d8e0 @ 0x1000d8e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int allocate_and_init_queue_node_1000d8e0(void)

{
  int iVar1;
  ushort *caller_r8;
  int caller_r9;
  short *caller_r10;
  int caller_r14;
  
  if ((*caller_r8 & 0xfffe) == 0) {
    iVar1 = 0;
    if (0 < *caller_r10) {
      do {
        if (*(short *)(iVar1 * 0x20 + DAT_10011cf8/*ROM*/) == -2) {
          caller_r9 = (int)(short)((short)iVar1 + 1);
          break;
        }
        iVar1 = (int)(short)((short)iVar1 + 1);
      } while (iVar1 < DAT_10011d3a/*ROM*/);
    }
    if (iVar1 < *caller_r10) {
      if ((*(int *)(caller_r14 + -4) == 0) &&
         (iVar1 = allocate_kernel_memory_block(*(uint *)(caller_r8 + 2),(uint32_t *)(caller_r14 + -4)), iVar1 != 1))
      {
        caller_r9 = E_NOMEM;
      }
      else {
        init_timeout_queue_node(caller_r9,caller_r8,*(void **)(caller_r14 + -4));
      }
    }
    else {
      caller_r9 = E_NOID;
    }
  }
  else {
    caller_r9 = E_RSATR;
  }
  return caller_r9;
}
