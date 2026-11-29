/* @k10d kernel_sig_sem @ 0x10010b38
 * name: verified (structural evidence: d313: disassembly (same sem table 0x10011d14; waiter head -1 -> count path, else dequeue via 0x1001166c))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   uITRON sig_sem service: wake the first waiting task or increment the semaphore count.
 * summary:
 *   VERIFIED: d313: disassembly (same sem table 0x10011d14; waiter head -1 -> count path,
 *   else dequeue via 0x1001166c)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t kernel_sig_sem(int sem_index)

{
  int sem_entry_offset;
  short task_link;
  short waiter_head;
  int waiter_head_int;
  int sem_entry_base;
  uint32_t result;
  int store_offset;

  if ((sem_index < 1) || (DAT_10011d48/*ROM*/ < sem_index)) {
    result = E_ID;
  }
  else {
    sem_entry_offset = (short)sem_index * 10;
    sem_entry_base = DAT_10011d14/*ROM*/ + sem_entry_offset;
    waiter_head = *(short *)(sem_entry_base + -10);
    waiter_head_int = (int)waiter_head;
    if (waiter_head_int == -2) {
      result = E_NOEXS;
    }
    else {
      if (waiter_head_int == -1) {
        /* No waiter queued: increment semaphore count.
           field_0x0a (offset -4) is the count; field_0x0c (offset -2) is the limit. */
        if (*(short *)(sem_entry_base + -4) == *(short *)(sem_entry_base + -2)) {
          return E_QOVR;
        }
        *(short *)(sem_entry_base + -4) = *(short *)(sem_entry_base + -4) + 1;
      }
      else {
        /* Wake the first waiting task (waiter_head is a task ID). */
        remove_task_from_timeout_queue_1001166c(waiter_head);
        waiter_head_int = waiter_head_int * 0x44;
        task_link = *(short *)(waiter_head_int + 0x6a001be8);
        if (task_link == -1) {
          /* Task has no successor in the wait chain: unlink from sem slot. */
          sem_entry_base = DAT_10011d14/*ROM*/ + sem_entry_offset;
          store_offset = -8;
        }
        else {
          /* Splice successor into the sem slot's waiter position. */
          sem_entry_base = task_link * 0x44 + 0x6a001be8;
          store_offset = 2;
        }
        *(uint16_t *)(store_offset + sem_entry_base) = 0xffff;
        *(short *)(DAT_10011d14/*ROM*/ + sem_entry_offset + -10) = task_link;
        if ((*(byte *)(waiter_head_int + 0x6a001c06) & 8) == 0) {
          *(uint8_t *)(waiter_head_int + 0x6a001c06) = 2;
          ready_list_insert(waiter_head);
        }
        else {
          *(uint8_t *)(waiter_head_int + 0x6a001c06) = 8;
        }
      }
      result = 0;
    }
  }
  return result;
}
