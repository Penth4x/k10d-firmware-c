/* @k10d remove_node_from_queue @ 0x1000dcf4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Unlinks a node from a doubly-linked list and updates the head pointer if necessary.
 * summary:
 *   The function retrieves a node pointer via compute_tcb_array_offset and manipulates the
 *   'next' and 'prev' pointers (offsets 0x0 and 0x2) to remove it from the list. It updates
 *   the list head (DAT_10011c80) if the removed node was the first element. It calls
 *   ready_list_insert or insert_into_priority_queue depending on a status flag, likely to
 *   handle task termination or state changes after removal.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void remove_node_from_queue(int tcb_array_base, uint32_t tcb_index, int requeue_flag)

{
  int tcb_offset;
  short old_next;
  short prev_index;
  short next_index;
  short *node;

  tcb_offset = ((uint16_t)tcb_index) * 0x44;
  node = (short *)compute_tcb_array_offset(tcb_array_base, (uint)*(byte *)(tcb_offset + 0x6a001c07));
  if (node != (short *)0x0) {
    old_next = *node;
    prev_index = *(short *)(tcb_offset + 0x6a001bea);
    next_index = *(short *)(tcb_offset + 0x6a001be8);
    if (next_index == -1) {
      node[1] = prev_index;
    }
    else {
      *(short *)(next_index * 0x44 + 0x6a001bea) = prev_index;
    }
    if (prev_index == -1) {
      *node = next_index;
    }
    else {
      *(short *)(prev_index * 0x44 + 0x6a001be8) = next_index;
    }
    if (*(char *)(tcb_offset + 0x6a001c06) == '\x02') {
      ready_list_insert(((uint16_t)tcb_index));
      next_index = *node;
    }
    else {
      if (requeue_flag == 1) {
        insert_into_priority_queue(((uint16_t)tcb_index), node);
      }
      next_index = *node;
    }
    if ((next_index != old_next) && (next_index != -1)) {
      if (*(char *)(tcb_offset + 0x6a001c07) == '\x0e') {
        (*(code *)PTR_FUN_10011c84)(tcb_array_base);
      }
      else if (*(char *)(tcb_offset + 0x6a001c07) == '\b') {
        (*DAT_10011c80/*ROM*/)(tcb_array_base);
      }
    }
  }
  return;
}
