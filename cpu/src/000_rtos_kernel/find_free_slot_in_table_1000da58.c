/* @k10d find_free_slot_in_table_1000da58 @ 0x1000da58
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_slot_in_table_1000da58(void)

{
  int iVar1;
  uint16_t *caller_r8;
  short *caller_r9;
  int caller_r10;
  
  iVar1 = 0;
  if (0 < *caller_r9) {
    do {
      if (*(short *)(iVar1 * 10 + DAT_10011d14/*ROM*/) == -2) {
        caller_r10 = (int)(short)((short)iVar1 + 1);
        break;
      }
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < DAT_10011d48/*ROM*/);
  }
  if (iVar1 < *caller_r9) {
    write_task_control_block_entry((short)caller_r10,caller_r8);
  }
  else {
    caller_r10 = E_NOID;
  }
  return caller_r10;
}
