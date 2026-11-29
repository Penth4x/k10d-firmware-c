/* @k10d schedule_task_event_10011714 @ 0x10011714
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Writes event parameters to a task control block and triggers a scheduler dispatch.
 * summary:
 *   The function stores four parameters (param_1 through param_4) into a memory block at
 *   offset 0x44 * index + 0x6a001c06, setting specific status bytes to 4 and 3. It then
 *   calls ready_list_unlink with the index, likely to wake or activate the task. Finally,
 *   it checks a flag in a linked list structure at DAT_10011d10 and calls either
 *   remove_node_from_timeout_queue_10011a20 or insert_into_priority_queue, suggesting a
 *   conditional dispatch or queue insertion.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void schedule_task_event_10011714(short task_index, uint32_t event_data,
                                  uint8_t event_flag, void *event_callback)

{
  short task_idx;
  int tcb_base;
  short *node_ptr;

  task_idx = _DAT_6a003758;
  tcb_base = (int)_DAT_6a003758;

  /* TCB field writes: base 0x6a001be8 + index*0x44 + field_offset */
  *(uint8_t *)(tcb_base * 0x44 + 0x6a001c06) = 4;   /* status byte 0 */
  *(uint8_t *)(tcb_base * 0x44 + 0x6a001c07) = 3;   /* status byte 1 */
  *(short  *)(task_idx * 0x44 + 0x6a001c08) = task_index;
  *(uint32_t *)(task_idx * 0x44 + 0x6a001c0c) = event_data;
  *(uint8_t  *)(task_idx * 0x44 + 0x6a001c0b) = event_flag;
  /* NOTE: original stores to FIXED 0x6a001c10 (no index offset) — see FINDINGS */
  *(void **)(task_idx * 0x44 + 0x6a001c10) = event_callback;

  ready_list_unlink(task_idx);

  /* Check bit 0 of the halfword at DAT_10011d10 + index*0xc - 8 */
  tcb_base = DAT_10011d10/*ROM*/ + task_index * 0xc;
  node_ptr = (short *)(tcb_base - 0xc);
  if ((*(ushort *)(tcb_base - 8) & 1) == 0) {
    remove_node_from_timeout_queue_10011a20(node_ptr);
  }
  else {
    insert_into_priority_queue(_DAT_6a003758, node_ptr);
  }
  return;
}
