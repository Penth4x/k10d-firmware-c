/* @k10d kernel_timeout_queue_insert @ 0x10011008
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a timeout entry into the kernel's timeout queue, handling list head/tail and
 *   priority ordering.
 * summary:
 *   The function validates index arguments (r10, r9) against a limit (DAT_10011d40) and
 *   returns specific error codes (0xffffffee, 0xffffffef, 0xffffffd6, 0xffffffe4,
 *   0xffffffce) for invalid states. It manipulates a linked list structure at 0x6a001c00
 *   with 0x44-byte entries, updating pointers and calling helper functions
 *   (ready_list_unlink, ready_list_insert, insert_into_timeout_queue_1000fc60,
 *   subtract_timeout_from_queue, enqueue_timeout_event_10011a74, adjust_task_priority) to
 *   manage the queue state. The source module is identified as rtos_kernel, and the logic
 *   fits a timeout/ready-list management routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t kernel_timeout_queue_insert(void)
{
  short entry_field_0x04;
  short current_tcb_index;
  uint32_t result;
  int entry_addr;
  int timeout_delta;
  int task_index;
  short entry_offset;
  int *entry_base_ptr;
  int frame_base;

  if ((task_index < 1) || (DAT_10011d40/*ROM*/ < task_index)) {
    result = E_ID;
  }
  else if (timeout_delta < -1) {
    result = E_PAR;
  }
  else {
    entry_offset = (short)task_index;
    /* entry_offset * 14 = byte offset into the 14-byte entry table */
    *(int *)(frame_base + -8) = entry_offset * 0xe;
    current_tcb_index = _DAT_6a003758;
    entry_addr = *entry_base_ptr + entry_offset * 0xe;
    if (*(short *)(entry_addr + -0xe) == -2) {
      result = E_NOEXS;
    }
    else if ((*(short *)(entry_addr + -6) == 3) &&
            (*(short *)(_DAT_6a003758 * 0x44 + 0x6a001c04) < *(short *)(entry_addr + -4))) {
      result = E_ILUSE;
    }
    else if (*(short *)(entry_addr + -2) == _DAT_6a003758) {
      result = E_ILUSE;
    }
    else if (*(short *)(entry_addr + -2) == 0) {
      if ((*(short *)(entry_addr + -6) == 3) &&
         (entry_field_0x04 = *(short *)(entry_addr + -4),
          entry_addr = (int)_DAT_6a003758,
          *(uint32_t *)(frame_base + -4) = 0x44,
          entry_field_0x04 < *(short *)(entry_addr * 0x44 + 0x6a001c00))) {
        ready_list_unlink(current_tcb_index);
        current_tcb_index = _DAT_6a003758;
        *(uint16_t *)
         ((int)_DAT_6a003758 * (int)(short)*(uint32_t *)(frame_base + -4) + 0x6a001c00) =
             *(uint16_t *)(*entry_base_ptr + *(int *)(frame_base + -8) + -4);
        ready_list_insert(current_tcb_index);
      }
      *(short *)(*entry_base_ptr + *(int *)(frame_base + -8) + -2) = _DAT_6a003758;
      insert_into_timeout_queue_1000fc60(_DAT_6a003758, entry_offset);
      result = 0;
    }
    else {
      if (timeout_delta == -1) {
        *(uint32_t *)(_DAT_6a003758 * 0x44 + 0x6a001c1c) = 0xffffffff;
      }
      else {
        if (timeout_delta == 0) {
          return E_TMOUT;
        }
        subtract_timeout_from_queue(timeout_delta);
      }
      enqueue_timeout_event_10011a74(entry_offset);
      adjust_task_priority((int)_DAT_6a003758, (int)*(short *)(_DAT_6a003758 * 0x44 + 0x6a001c00));
      result = 0;
    }
  }
  return result;
}
