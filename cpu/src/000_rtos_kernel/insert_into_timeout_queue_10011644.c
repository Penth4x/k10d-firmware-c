/* @k10d insert_into_timeout_queue_10011644 @ 0x10011644
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a task control block into a kernel timeout queue by updating the head pointer
 *   and linking the node.
 * summary:
 *   The function takes a pointer to a task control block (param_1) and a queue head pointer
 *   (*param_1). It updates a counter at offset 8 of the queue head (unless it is a sentinel
 *   value) and performs a standard singly-linked list insertion by setting the new node's
 *   next pointer and updating the head. This is consistent with the rtos_kernel module's
 *   timeout-queue management.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_into_timeout_queue_10011644(int *node)

{
  uint8_t *head = (uint8_t *)*node;

  if (head != (uint8_t *)&DAT_6a0036bc) {
    *(int *)(head + 8) = *(int *)(head + 8) + node[2];
  }
  *(int *)((int)*node + 4) = node[1];
  *(int *)node[1] = *node;
  return;
}
