/* @k10d rtos_context_switch @ 0x1000d5cc
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_ready_task_chain)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Walks a linked list of task control blocks, invoking each task's entry point and
 *   updating its state.
 * summary:
 *   The function iterates through a chain of structures linked via offset 0x3c. For each
 *   node, it calls lens_fw_update_stub_105370e8 with arguments from offsets 0x3c and 0x40,
 *   executes the function pointer at offset 0x38, and calls lens_fw_update_stub_105370f6.
 *   It clears the link pointer (0x3c) after processing and updates a status byte at offset
 *   0x22. The module context suggests this is part of the RTOS scheduler or task dispatch
 *   logic.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint64_t rtos_context_switch(void)

{
  int next_link;
  int task_arg;
  code *task_entry;
  int *stack_anchor;
  int *stack_slot;
  uint in_ps;
  uint32_t tcb_base_offset;
  uint32_t tcb_ptr;

  /* TCB base = *(uint16_t*)0x6a003758 * 68 + 0x6a001be8 */
  tcb_base_offset = (uint32_t)_DAT_6a003758 * 0x44;
  tcb_ptr = tcb_base_offset + 0x6a001be8;

  /* Save and clear the next-link; set status byte to 1 */
  next_link = *(int *)(tcb_base_offset + 0x6a001c24);
  *(uint32_t *)(tcb_base_offset + 0x6a001c24) = 0;
  *(uint8_t *)(tcb_base_offset + 0x6a001c0a) = 1;

  stack_anchor = (int *)&stack0xffffffb8;

  while (true) {
    task_arg = *(uint32_t *)(tcb_ptr + 0x40);
    task_entry = *(code **)(tcb_ptr + 0x38);

    /* Push TCB pointer onto the stack frame */
    stack_slot = stack_anchor - 1;
    *stack_slot = (int)tcb_ptr;

    lens_fw_update_stub_105370e8(next_link, task_arg);
    (*task_entry)();
    lens_fw_update_stub_105370f6();

    /* Pop TCB pointer (same value, restored from delay-slot pop) */
    tcb_ptr = (uint32_t)*stack_slot;
    stack_anchor = stack_slot + 1;

    /* Follow the next link; clear it before looping */
    next_link = *(int *)(tcb_ptr + 0x3c);
    if (next_link == 0) break;
    *(uint32_t *)(tcb_ptr + 0x3c) = 0;
  }

  /* Clear status byte unless it is 3 */
  if (*(char *)(tcb_ptr + 0x22) != '\x03') {
    *(uint8_t *)(tcb_ptr + 0x22) = 0;
  }

  /* Merge PS bits 16-20 into the saved PS word on the stack */
  stack_slot[2] = stack_slot[2] & 0xffe0ffffU | in_ps & 0x1f0000;
  stack_slot[1] = stack_slot[1];
  return *(uint64_t *)(stack_slot + 6);
}
