/* @k10d dequeue_timeout_queue_entry @ 0x10010278
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes and returns the head entry from a kernel timeout queue, updating the queue
 *   pointers.
 * summary:
 *   Validates the index param_1 against the queue size in DAT_10011d42. If the queue is
 *   empty (head pointer equals the base at iVar1-8), it returns an error code 0xffffffce.
 *   Otherwise, it dereferences the head pointer, stores the entry value into *param_2, and
 *   advances the head pointer to the next entry or back to the base if the queue becomes
 *   empty. The source module is identified as rtos_kernel, and the logic matches a standard
 *   circular queue dequeue operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t dequeue_timeout_queue_entry(int slot_index, int *out_entry_ptr)
{
  int slot_base;
  uint32_t *head_ptr;
  uint32_t status;

  if ((slot_index < 1) || (DAT_10011d42/*ROM*/ < slot_index)) {
    status = E_ID;
  }
  else {
    slot_index = slot_index * 0x10;
    slot_base = DAT_10011d08/*ROM*/ + slot_index;
    if (*(short *)(slot_base + -0x10) == -2) {
      status = E_NOEXS;
    }
    else {
      head_ptr = *(uint32_t **)(slot_base + -8);
      if (head_ptr == (uint32_t *)(slot_base + -8)) {
        status = E_TMOUT;
      }
      else {
        *out_entry_ptr = (int)head_ptr;
        slot_base = DAT_10011d08/*ROM*/ + slot_index;
        if (head_ptr == *(uint32_t **)(slot_base + -4)) {
          *(int *)(slot_base + -4) = slot_base + -8;
        }
        *(uint32_t *)(DAT_10011d08/*ROM*/ + slot_index + -8) = *head_ptr;
        status = 0;
      }
    }
  }
  return status;
}
