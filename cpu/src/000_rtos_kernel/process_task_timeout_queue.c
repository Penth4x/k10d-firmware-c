/* @k10d process_task_timeout_queue @ 0x1000ddbc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Walks a per-task timeout/ready list and invokes a handler for each entry, updating
 *   linked-list pointers and status flags.
 * summary:
 *   The function iterates over a doubly-linked list of entries associated with task_id
 *   (likely a task ID or queue index). For each entry, it calls
 *   allocate_heap_block_1000e82c to process the item; if successful, it calls
 *   remove_task_from_timeout_queue_1001166c and ready_list_insert, and updates the next-
 *   pointer in the list structure at 0x6a001be8. It manipulates a status byte at
 *   0x6a001c06, toggling between values 2 and 8. The source module is identified as
 *   rtos_kernel, and the structure resembles a timeout queue or ready list management
 *   routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

void process_task_timeout_queue(int task_id)

{
  int entry_offset;
  short next_entry_id;
  int *current_node;
  int task_offset;
  int next_id;
  int addr_base;
  int alloc_result;
  int entry_id;
  uint32_t *node_data_ptr;
  int addr_offset;
  int *saved_node;
  int tcb_base;

  task_offset = task_id * 0x20;
  tcb_base = DAT_10011cf8/*ROM*/ + task_offset;
  if (*(int **)(tcb_base - 0x1c) != (int *)(tcb_base - 0x1c)) {
    next_entry_id = *(short *)(tcb_base - 0x20);
    current_node = *(int **)(tcb_base - 0x1c);
    while (next_entry_id != -1) {
      saved_node = (int *)*current_node;
      entry_id = (int)next_entry_id;
      do {
        if (entry_id == -1) goto LAB_1000deb8;
        entry_offset = entry_id * 0x44;
        node_data_ptr = *(uint32_t **)(entry_offset + 0x6a001c10);
        next_entry_id = *(short *)(entry_offset + 0x6a001be8);
        next_id = (int)next_entry_id;
        alloc_result = allocate_heap_block_1000e82c(node_data_ptr, current_node,
                        *(uint *)(entry_offset + 0x6a001c0c), task_id);
        if (alloc_result != 1) goto LAB_1000deb8;
        remove_task_from_timeout_queue_1001166c((short)entry_id);
        if (next_id == -1) {
          addr_offset = -0x1e;
          addr_base = task_offset;
          alloc_result = DAT_10011cf8/*ROM*/;
        }
        else {
          addr_offset = 2;
          alloc_result = next_id * 0x44;
          addr_base = 0x6a001be8;
        }
        *(uint16_t *)(addr_offset + alloc_result + addr_base) = 0xffff;
        *(short *)(DAT_10011cf8/*ROM*/ + task_offset - 0x20) = next_entry_id;
        if ((*(byte *)(entry_offset + 0x6a001c06) & 8) == 0) {
          *(uint8_t *)(entry_offset + 0x6a001c06) = 2;
          ready_list_insert((short)entry_id);
        }
        else {
          *(uint8_t *)(entry_offset + 0x6a001c06) = 8;
        }
        entry_id = next_id;
      } while ((int *)*node_data_ptr != current_node);
      saved_node = *(int **)(DAT_10011cf8/*ROM*/ + task_offset - 0x1c);
LAB_1000deb8:
      if (saved_node == (int *)(DAT_10011cf8/*ROM*/ + task_offset - 0x1c)) {
        return;
      }
      current_node = saved_node;
      next_entry_id = *(short *)(DAT_10011cf8/*ROM*/ + task_offset - 0x20);
    }
  }
  return;
}
