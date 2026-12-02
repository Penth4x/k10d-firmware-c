/* @k10d validate_and_find_free_slot @ 0x1000da36
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int validate_and_find_free_slot(void)

{
  uint uVar1;
  int iVar2;
  uint16_t *caller_r8;
  short *caller_r9;
  int caller_r10;
  
  if ((((*(uint *)(caller_r8 + 2) < 0x10000) && (uVar1 = *(uint *)(caller_r8 + 4), uVar1 != 0)) &&
      (uVar1 < 0x10000)) && (*(uint *)(caller_r8 + 2) <= uVar1)) {
    iVar2 = 0;
    if (0 < *caller_r9) {
      do {
        if (*(short *)(iVar2 * 10 + DAT_10011d14/*ROM*/) == -2) {
          caller_r10 = (int)(short)((short)iVar2 + 1);
          break;
        }
        iVar2 = (int)(short)((short)iVar2 + 1);
      } while (iVar2 < DAT_10011d48/*ROM*/);
    }
    if (iVar2 < *caller_r9) {
      write_task_control_block_entry((short)caller_r10,caller_r8);
    }
    else {
      caller_r10 = E_NOID;
    }
  }
  else {
    caller_r10 = E_PAR;
  }
  return caller_r10;
}
