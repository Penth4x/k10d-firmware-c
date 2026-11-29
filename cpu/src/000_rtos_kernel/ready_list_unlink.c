/* @k10d ready_list_unlink @ 0x1000f5b4
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed unlink_task_from_ready_list)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Removes a task from its priority ready-list, clears the priority's ready bit if the
 *   list becomes empty, and triggers a reschedule.
 * summary:
 *   The function takes a task index (param_1), computes its TCB address (index * 0x44), and
 *   reads the task's priority (offset 0x18) and its current next/prev pointers (offsets
 *   0x1e/0x20). It patches the doubly-linked list by updating the head/tail pointers at
 *   0x6a0036d0/0x6a0036d2 or the neighboring task's pointers. If the priority list becomes
 *   empty, it clears the corresponding bit in the ready bitmap at 0x6a003750. Finally, it
 *   calls reschedule_raise_dicr, which likely performs the scheduler's reschedule or
 *   context switch.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void ready_list_unlink(short task_index)

{
  short prev_task;
  short next_task;
  int task_priority;
  uint priority_slot;
  uint ready_word;
  int tcb_byte_offset;

  tcb_byte_offset = task_index * 0x44;
  task_priority = (int)*(short *)(tcb_byte_offset + 0x6a001c00);
  prev_task = *(short *)(tcb_byte_offset + 0x6a001be8);
  next_task = *(short *)(tcb_byte_offset + 0x6a001bea);
  if (prev_task == -1) {
    *(short *)((task_priority + -1) * 4 + 0x6a0036d2) = next_task;
  }
  else {
    *(short *)(prev_task * 0x44 + 0x6a001bea) = next_task;
  }
  if (next_task == -1) {
    *(short *)((task_priority + -1) * 4 + 0x6a0036d0) = prev_task;
  }
  else {
    *(short *)(next_task * 0x44 + 0x6a001be8) = prev_task;
  }
  priority_slot = task_priority - 1;
  if (*(short *)(priority_slot * 4 + 0x6a0036d2) == -1) {
    tcb_byte_offset = ((int)priority_slot >> 5) * 4;
    ready_word = *(uint *)(tcb_byte_offset + 0x6a003750) & (0x80000000U >> (priority_slot & 0x1f) ^ 0xffffffff);
    *(uint *)(tcb_byte_offset + 0x6a003750) = ready_word;
    if (ready_word == 0) {
      _DAT_6a003754 = _DAT_6a003754 & (0x80000000U >> ((int)priority_slot >> 5 & 0x1fU) ^ 0xffffffff);
    }
  }
  reschedule_raise_dicr();
  return;
}
