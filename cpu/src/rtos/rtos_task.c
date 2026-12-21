#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_heap_pool.h"
#include "rtos_task.h"

/* @k10d rtos_task_new @ 0x1045a000
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a2c1c; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2c1c (vtable 0x105a2c1c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a2c1c; returns param_1
 * @end */

void rtos_task_new(cls_105a2c1c *obj)

{
  if ((obj != NULL) ||
     (obj = (cls_105a2c1c *)heap_alloc((void *)0x14), obj != NULL)) {
    obj->field_0x10 = (uint32_t)&DAT_105a2c1c/*ROM*/;
    obj->field_0x0  = 0;
    obj->field_0x4  = 0;
    obj->field_0x8  = 0;
    obj->field_0xc  = 0;
  }
  return;
}

/* @k10d rtos_task_delete @ 0x1045a034
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105a2c1c: resets the vtable pointer and frees the
 *   object if the flag bit is set.
 * summary:
 *   Takes a pointer to a cls_105a2c1c object and a flags word. If the pointer is non-null,
 *   it overwrites the vtable pointer at offset 0x10 with the class vtable address
 *   (0x105a2c1c). If bit 0 of the flags parameter is set, it calls heap_free to release the
 *   object. This is the standard C++ deleting destructor pattern for this class.
 * @end */

void rtos_task_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 0x10) = &DAT_105a2c1c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d rtos_task_alloc_and_create @ 0x1045a056
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a block from a kernel memory pool and initializes a task control block via
 *   rtos_task_create.
 * summary:
 *   Retrieves the system heap descriptor and allocates a block from the pool specified by
 *   param_3. It stores the pool ID in a local variable and calls
 *   rtos_task_create with the allocated block and other parameters. If the
 *   initialization fails, it releases the allocated block and returns -1; otherwise, it
 *   returns the result of the initialization call.
 * @end */

int rtos_task_alloc_and_create(cls_105a2c1c *task_ctrl, int task_id, int pool_idx, int stack_size)

{
  uint8_t *heap_desc;
  uint32_t *block_ptr;
  int result;

  heap_desc = (uint8_t *)get_system_heap();
  /* B-3 dropped-arg: the decompiler emitted mempool_get_block(heap, pool_idx, pool_idx) leaving the
   * 4th parameter (stack_size) unused. The ORIGINAL (0x1045a072 disasm) passes p3 as arg2 and p4 as
   * arg3: `mov r6,r8; ... mov r8,r5` (arg2=p3) then `mov r7,r9; ... mov r9,r6` (arg3=p4). arg3 is the
   * bounds-checked pool index mempool_get_block uses to pick the heap pool entry; passing pool_idx
   * (p3) instead of stack_size (p4) selected the wrong/empty pool, the alloc returned 0, the
   * block_ptr==0 branch was taken, create_message_box was SKIPPED, the task-ID field (obj+0) stayed
   * 0, and rtos_task_start's `if (0 < *task_obj)` guard then skipped sta_tsk -> the task was
   * never activated (no act_tsk, dead event layer, no menu). Pass the 4th param as arg3. */
  block_ptr = (uint32_t *)mempool_get_block(heap_desc, (void *)pool_idx, stack_size);
  if (block_ptr == (uint32_t *)0x0) {
    result = -1;
  }
  else {
    result = rtos_task_create((int *)task_ctrl, 0, task_id, block_ptr, pool_idx);
    if (result < 0) {
      mempool_release_block((void *)heap_desc, (cls_105c0074 *)block_ptr);
    }
  }
  return result;
}

/* @k10d rtos_task_start @ 0x1045a0b2
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed check_task_stack_overflow)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Checks whether the task identified by the object's stored task ID has a valid stack,
 *   returning true if the kernel reports no overflow.
 * summary:
 *   Reads a 16-bit task ID from the object pointed to by param_1. If the ID is positive, it
 *   calls __trap_check_task_state_transition(a kernel wrapper in the rtos_wrappers_and_heap
 *   module) with that ID. Returns true if the callee returns 0, indicating the stack check
 *   passed. The prior note about 'rtos_task_start' and stack-overflow strings is
 *   consistent with this being a µITRON-style task stack validity check.
 * @end */

/* Kernel diagnostics: task-stack-overflow checks (strings 0x105a2c34/64/94), 0x5aa55aa5 magic. 48
   callers. Called by service-path ctors */

bool rtos_task_start(cls_105a2c1c *task_obj)

{
  int check_result;

  check_result = -3;
  if (0 < (int)task_obj->field_0x0) {
    check_result = __trap_check_task_state_transition((int)(short)task_obj->field_0x0, (uint32_t)task_obj);
  }
  return check_result == 0;
}

/* @k10d rtos_task_entry_trampoline @ 0x1045a16a
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed invoke_virtual_slot_then_call_helper)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object via its vtable pointer, then calls a single helper
 *   function.
 * summary:
 *   The function takes an object pointer in param_1, dereferences the vtable pointer at
 *   offset 0x10, and calls virtual slot 2 (offset 0x14 in the vtable) with a this-
 *   adjustment from the short at vtable offset 0x10. It then calls rtos_sched_start_gate
 *   with no arguments. The prior notes suggest this is a common body for UI sub-tasks, but
 *   the code itself only shows a virtual call followed by a helper call.
 * @end */

void rtos_task_entry_trampoline(int param_1)

{
  (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[2].fn)
            (((vtbl_entry*)(*(int *)(param_1 + 0x10)))[2].adj + param_1);
  __trap_rtos_sched_start_gate();
  return;
}

/* @k10d rtos_task_create @ 0x1045a190
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates a message box kernel object, optionally with a pre-allocated ID, and stores the
 *   result in the caller's handle field.
 * summary:
 *   Populates a local parameter block with the size, priority, and a callback pointer
 *   (rtos_task_entry_trampoline) before calling __trap_allocate_kernel_task_slot_1000dac0(create) or
 *   __trap_validate_and_store_task_params(create with ID). The return value is normalized to 0
 *   (success) or negative error codes (-1, -2, -3) and written back to param_1[0]. The
 *   magic value 0x5aa55aa5 is written to param_4, likely as a sentinel or header for the
 *   message box structure.
 * @end */

int rtos_task_create(int *msg_box, int task_id, int priority,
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
   * stores: +4 = msg_box (st r8,@(r14,-20)); +8 = rtos_task_entry_trampoline (st r12,@(r14,-16));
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
  task_param_block.field_0x8 = (uint32_t)rtos_task_entry_trampoline;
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
