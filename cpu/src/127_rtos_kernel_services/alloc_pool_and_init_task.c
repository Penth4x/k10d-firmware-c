/* @k10d alloc_pool_and_init_task @ 0x1045a056
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a block from a kernel memory pool and initializes a task control block via
 *   create_message_box_1045a190.
 * summary:
 *   Retrieves the system heap descriptor and allocates a block from the pool specified by
 *   param_3. It stores the pool ID in a local variable and calls
 *   create_message_box_1045a190 with the allocated block and other parameters. If the
 *   initialization fails, it releases the allocated block and returns -1; otherwise, it
 *   returns the result of the initialization call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int alloc_pool_and_init_task(cls_105b7994 *task_ctrl, int task_id, int pool_idx, int stack_size)

{
  uint32_t heap_desc;
  uint32_t *block_ptr;
  int result;

  heap_desc = get_system_heap();
  /* B-3 dropped-arg: the decompiler emitted mempool_get_block(heap, pool_idx, pool_idx) leaving the
   * 4th parameter (stack_size) unused. The ORIGINAL (0x1045a072 disasm) passes p3 as arg2 and p4 as
   * arg3: `mov r6,r8; ... mov r8,r5` (arg2=p3) then `mov r7,r9; ... mov r9,r6` (arg3=p4). arg3 is the
   * bounds-checked pool index mempool_get_block uses to pick the heap pool entry; passing pool_idx
   * (p3) instead of stack_size (p4) selected the wrong/empty pool, the alloc returned 0, the
   * block_ptr==0 branch was taken, create_message_box was SKIPPED, the task-ID field (obj+0) stayed
   * 0, and kernel_diag_taskstack's `if (0 < *task_obj)` guard then skipped sta_tsk -> the task was
   * never activated (no act_tsk, dead event layer, no menu). Pass the 4th param as arg3. */
  block_ptr = (uint32_t *)mempool_get_block((uint8_t *)heap_desc, (void *)pool_idx, stack_size);
  if (block_ptr == (uint32_t *)0x0) {
    result = -1;
  }
  else {
    result = create_message_box_1045a190((int *)task_ctrl, 0, task_id, block_ptr, pool_idx);
    if (result < 0) {
      mempool_release_block((void *)heap_desc, (cls_105c0074 *)block_ptr);
    }
  }
  return result;
}
