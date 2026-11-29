/* @k10d enqueue_timeout_event_10011a74 @ 0x10011a74
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Writes a timeout descriptor into a per-slot queue and dispatches it to the scheduler.
 * summary:
 *   The function uses the index in param_1 to compute an offset into a 0x44-byte stride
 *   table at 0x6a001c06, writing a type code (4), a sub-code (7), and the parameter value.
 *   It then calls ready_list_unlink with the index, and conditionally calls either
 *   remove_node_from_timeout_queue_10011a20 or insert_into_priority_queue based on a flag
 *   in a table at DAT_10011d04. The module context (rtos_kernel, scheduler/timeout-queue)
 *   and the mechanical pattern of writing to a queue slot and invoking a dispatch routine
 *   strongly suggest this is a timeout or event enqueue operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void enqueue_timeout_event_10011a74(short task_index)

{
  short slot_index;
  int desc_base;

  slot_index = _DAT_6a003758;
  desc_base = (int)_DAT_6a003758;
  *(uint8_t *)(_DAT_6a003758 * 0x44 + 0x6a001c06) = 4;
  *(uint8_t *)(desc_base * 0x44 + 0x6a001c07) = 7;
  *(short *)(slot_index * 0x44 + 0x6a001c08) = task_index;
  ready_list_unlink(slot_index);
  desc_base = DAT_10011d04/*ROM*/ + task_index * 0xe;
  if (*(short *)(desc_base - 6) == 0) {
    remove_node_from_timeout_queue_10011a20((short *)(desc_base - 0xe));
  }
  else {
    insert_into_priority_queue(_DAT_6a003758, (short *)(desc_base - 0xe));
  }
  return;
}
