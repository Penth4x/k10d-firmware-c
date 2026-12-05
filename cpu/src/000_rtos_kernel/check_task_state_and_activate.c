/* @k10d check_task_state_and_activate @ 0x1001194c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* reached by a tail jump from check_task_state_transition (asm), which leaves the start argument in r5;
 * stock keeps it in r9 and passes it to cre_tsk_insert_setup */
uint32_t check_task_state_and_activate(int task_id, uint32_t stacd)
{
  int elem_offset;
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d4a/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else {
    /* 68-byte task-control entries at 0x6a001be8;
       offset 0 = 16-bit state, offset 0x1e = 8-bit status */
    elem_offset = (short)task_id * 0x44;
    if (*(short *)(elem_offset + 0x6a001be8) == -2) {
      result = E_NOEXS;
    }
    else if (*(char *)(elem_offset + 0x6a001c06) == '\x10') {
      cre_tsk_insert_setup(task_id, stacd);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  return result;
}
