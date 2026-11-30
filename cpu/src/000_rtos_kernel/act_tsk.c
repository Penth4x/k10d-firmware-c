/* @k10d act_tsk @ 0x1000e6ac
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed activate_task_entry)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Activates a task by writing a status value into two task-control-block fields.
 * summary:
 *   Takes a task index (param_1) and a status value (param_2). It writes param_2 into the
 *   task's status field at DAT_6a0018c0 + index*4 via act_tsk_framewrite, and into a second
 *   field at 0x6a003778 + index*4 via store_word_to_pointer_1000d41a. This matches the
 *   µITRON act_tsk primitive which updates the task state to ready/active.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void act_tsk(int task_index, uint32_t status)

{
  /* B-9: original uses byte offset (lsl #2 = ×4), not C pointer arithmetic.
   * ldi:32 0x6a0018c0,r12 / lsl 0x2,r8 / addn r8,r12 / ld @r12,r4
   * -> r4 = *(int*)(0x6a0018c0 + task_index*4) */
  act_tsk_framewrite(*(int *)((uint8_t *)&DAT_6a0018c0 + task_index * 4), status);
  /* second status field: word at [0x6a003778 + index*4] */
  store_word_to_pointer_1000d41a((uint32_t *)(task_index * 4 + 0x6a003778), status);
  return;
}
