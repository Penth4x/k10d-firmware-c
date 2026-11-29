/* @k10d insert_into_timeout_queue_1000fc34 @ 0x1000fc34
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a node into a priority-based timeout queue at the position determined by its
 *   priority value.
 * summary:
 *   Calculates the queue index by finding the highest set bit in param_2 (priority). Uses
 *   the index to access a linked list head at 0x6a000000 + index*8. Performs a standard
 *   intrusive linked-list insertion by updating the head pointer, the new node's next/prev
 *   pointers, and the previous node's next pointer. Fits the rtos_kernel module's timeout-
 *   queue management role.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_into_timeout_queue_1000fc34(int *node, uint priority)

{
  int bit_pos;
  int bucket_idx;
  int *head_slot;

  bucket_idx = 0;
  bit_pos = 0;
  do {
    if (priority < (uint)(0x20 << ((byte)bit_pos & 0xf)))
      break;
    bit_pos = bit_pos + 3;
    bucket_idx = bucket_idx + 1;
  } while (bit_pos < 0xf);

  head_slot = (int *)(bucket_idx * 8 + 0x6a000000);
  *node = *head_slot;
  *head_slot = (int)node;
  *(int **)(*head_slot + 4) = node;
  node[1] = (int)head_slot;
  return;
}
