/* @k10d setup_task_stack @ 0x1000e66c
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed initialize_task_stack_frame)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Computes a task's initial stack pointer from its stack base and size, stores it in a
 *   per-task array, and initializes the stack frame via a callee.
 * summary:
 *   The function takes a task index (param_1) and a size/offset (param_2). It calculates an
 *   offset (index * 0x44) into a task control block array at 0x6a001bf8, reads the stack
 *   base and size, and computes the initial stack pointer (base + size - 0x50). This
 *   pointer is stored in an array at 0x6a0018c0. Finally, it calls task_frame_init with the
 *   stack base, the computed initial pointer, and param_2, likely to set up the initial
 *   register context (PSW, etc.) on the stack. This is consistent with a task creation or
 *   activation routine in a µITRON-like RTOS.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void setup_task_stack(int task_index, uint32_t task_arg)
{
  int tcb_offset;
  uint32_t *initial_sp;
  
  tcb_offset = (short)task_index * 0x44;
  initial_sp = (uint32_t *)(*(int *)(tcb_offset + 0x6a001bf8) + *(int *)(tcb_offset + 0x6a001bfc) + -0x50);
  *(uint32_t **)((uint8_t *)&DAT_6a0018c0 + task_index * 4) = initial_sp;
  task_frame_init(*(uint32_t *)(tcb_offset + 0x6a001bf4), initial_sp, task_arg);
  return;
}
