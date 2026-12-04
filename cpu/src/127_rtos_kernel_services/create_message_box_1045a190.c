/* @k10d create_message_box_1045a190 @ 0x1045a190
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates a message box kernel object, optionally with a pre-allocated ID, and stores the
 *   result in the caller's handle field.
 * summary:
 *   Populates a local parameter block with the size, priority, and a callback pointer
 *   (ui_task_body_common) before calling __trap_allocate_kernel_task_slot_1000dac0(create) or
 *   __trap_validate_and_store_task_params(create with ID). The return value is normalized to 0
 *   (success) or negative error codes (-1, -2, -3) and written back to param_1[0]. The
 *   magic value 0x5aa55aa5 is written to param_4, likely as a sentinel or header for the
 *   message box structure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"

int create_message_box_1045a190(int *msg_box, int task_id, int priority,
                                uint32_t *magic_out, int stack_size)
{
  struct {
    uint32_t field_0x0;
    uint32_t field_0x4;
    uint32_t field_0x8;
    uint32_t field_0xc;
    uint32_t field_0x10;
    uint32_t field_0x14;
  } task_param_block;
  int trap_result;

  msg_box[1] = priority;
  msg_box[2] = (int)magic_out;
  msg_box[3] = stack_size;
  *magic_out = 0x5aa55aa5;
  msg_box[0] = 0;

  /* B-1 descriptor field scramble: the decompiler mis-assigned three fields of the on-stack task
   * descriptor passed to the allocate trap. The ORIGINAL (0x1045a190 disasm, desc base = r14-24)
   * stores: +4 = msg_box (st r8,@(r14,-20)); +8 = ui_task_body_common (st r12,@(r14,-16));
   * +0xc = priority: a pre-zeroed word then sth r6,@(r14,-12). On BIG-ENDIAN an sth to the word's
   *   start address writes the HIGH halfword, so the 32-bit field value is (priority << 16) and the
   *   kernel's `lduh @+0xc` reads it back as priority; replicate with `priority << 0x10`, NOT a plain
   *   word store (which would put priority in the low halfword, lduh would read 0, priority<1 -> the
   *   allocate handler's blt error path -> E_PAR/-17);
   * +0x10 = stack_size (st r1,@(r14,-8)); +0x14 = magic_out (st r7,@(r14,-4)). The decompile had
   * field_0x4=priority<<16, field_0xc=stack_size, field_0x10=msg_box — a scramble that made the
   * kernel allocate_kernel_task_slot trap read garbage task params and reject (returned <=0), so the
   * created task id was never stored, the task-id field stayed 0, and the task was never activated.
   * Verified by boot: the allocate trap now returns a valid id. */
  task_param_block.field_0x0 = 0;
  task_param_block.field_0x4 = (uint32_t)msg_box;
  task_param_block.field_0x8 = (uint32_t)ui_task_body_common;
  task_param_block.field_0xc = (uint32_t)priority << 0x10;
  task_param_block.field_0x10 = (uint32_t)stack_size;
  task_param_block.field_0x14 = (uint32_t)magic_out;

  if (task_id == 0) {
    trap_result = __trap_allocate_kernel_task_slot_1000dac0(&task_param_block.field_0x0);
    if (0 < trap_result) {
      msg_box[0] = trap_result;
      return trap_result;
    }
  }
  else {
    msg_box[0] = task_id;
    trap_result = __trap_validate_and_store_task_params((int)(short)task_id,
                                                        &task_param_block.field_0x0);
  }

  if (trap_result == 0) {
    trap_result = 0;
  }
  else if (trap_result == -0x21) {
    trap_result = -1;
  }
  else if (trap_result == -0x11) {
    trap_result = -2;
  }
  else {
    trap_result = -3;
  }
  return trap_result;
}
