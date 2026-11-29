/* @k10d adjust_task_priority @ 0x10010028
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void adjust_task_priority(int caller_tcb_index, uint32_t caller_priority)

{
  int state_desc_addr;
  short next_tcb_index;
  int state_bit;
  int next_tcb_offset;

  /* Load the "next" pointer from the calling task's control block (offset 0x20) */
  next_tcb_index = *(short *)((short)caller_tcb_index * 0x44 + 0x6a001c08);
  while( true ) {
    /* Compute address into the per-task state descriptor table indexed by next_tcb_index */
    state_desc_addr = DAT_10011d04/*ROM*/ + next_tcb_index * 0xe;
    if (*(short *)(state_desc_addr + -6) != 2) {
      return;
    }
    /* Load the "next" pointer from the current task's state descriptor */
    next_tcb_index = *(short *)(state_desc_addr + -2);
    next_tcb_offset = (int)next_tcb_index;
    state_desc_addr = next_tcb_offset * 0x44;
    if ((*(byte *)(state_desc_addr + 0x6a001c06) & 2) != 0) {
      /* Task is on the ready list: compare priorities, swap if needed */
      if (*(short *)(state_desc_addr + 0x6a001c00) <= *(short *)(caller_tcb_index * 0x44 + 0x6a001c00)) {
        return;
      }
      ready_list_unlink(next_tcb_index);
      *(uint16_t *)(state_desc_addr + 0x6a001c00) = *(uint16_t *)(caller_tcb_index * 0x44 + 0x6a001c00);
      ready_list_insert(next_tcb_index);
      return;
    }
    if ((*(byte *)(state_desc_addr + 0x6a001c06) & 4) == 0) {
      /* Task is blocked: just update the stored priority */
      next_tcb_index = *(short *)(caller_tcb_index * 0x44 + 0x6a001c00);
      if (*(short *)(next_tcb_offset * 0x44 + 0x6a001c00) <= next_tcb_index) {
        return;
      }
      *(short *)(next_tcb_offset * 0x44 + 0x6a001c00) = next_tcb_index;
      return;
    }
    /* Task is in a queue: update priority, check state, possibly dequeue */
    next_tcb_index = *(short *)(caller_tcb_index * 0x44 + 0x6a001c00);
    if (*(short *)(state_desc_addr + 0x6a001c00) <= next_tcb_index) break;
    *(short *)(state_desc_addr + 0x6a001c00) = next_tcb_index;
    state_bit = test_task_state_bit((int)*(short *)(state_desc_addr + 0x6a001c08),*(uint8_t *)(state_desc_addr + 0x6a001c07));
    if (state_bit == 1) {
      remove_node_from_queue((int)*(short *)(state_desc_addr + 0x6a001c08),next_tcb_offset,1);
    }
    if (*(char *)(state_desc_addr + 0x6a001c07) != '\a') {
      return;
    }
    /* Follow the chain to the next task in the queue */
    next_tcb_index = *(short *)(state_desc_addr + 0x6a001c08);
  }
  return;
}
