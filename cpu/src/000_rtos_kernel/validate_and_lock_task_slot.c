/* @k10d validate_and_lock_task_slot @ 0x10010edc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and ensures its control block is in a locked/active state before
 *   returning success.
 * summary:
 *   Checks if param_1 is within the range [1, DAT_10011d36]. It calculates an offset into a
 *   table at DAT_10011cf0 (stride 0x18) and checks the value at offset -0x18. If that value
 *   is 0, it returns an error (0xffffffd6). If it is not equal to its own address, it calls
 *   insert_into_timeout_queue_10011644 and sets it to its own address (a self-referential
 *   lock). Returns 0 on success.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t validate_and_lock_task_slot(int task_index)

{
  uint32_t result;
  int slot_offset;
  int slot_base;

  if ((task_index < 1) || (DAT_10011d36/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else {
    slot_offset = (short)task_index * 0x18;
    slot_base = DAT_10011cf0/*ROM*/ + slot_offset;
    if (*(int *)(slot_base + -0x18) == 0) {
      result = E_NOEXS;
    }
    else {
      if (*(int *)(slot_base + -0x18) != slot_base + -0x18) {
        insert_into_timeout_queue_10011644((int *)(slot_base + -0x18));
        slot_offset = DAT_10011cf0/*ROM*/ + slot_offset;
        *(int *)(slot_offset + -0x18) = slot_offset + -0x18;
      }
      result = 0;
    }
  }
  return result;
}
