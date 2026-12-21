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

void rtos_task_new(RtosTask *self)
{
  if ((self != (RtosTask *)0x0) ||
     (self = (RtosTask *)heap_alloc((void *)sizeof(RtosTask)), self != (RtosTask *)0x0)) {
    self->vtable     = (uint32_t)&DAT_105a2c1c/*ROM*/;
    self->task_id    = 0;
    self->priority   = 0;
    self->stack_base = (uint32_t *)0x0;
    self->stack_size = 0;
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

void rtos_task_delete(RtosTask *self, uint flags)
{
  if ((self != (RtosTask *)0x0) &&
     (self->vtable = (uint32_t)&DAT_105a2c1c/*ROM*/, (flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d rtos_task_alloc_and_create @ 0x1045a056
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Allocates a task stack from the specified memory pool and creates the task via
 *   rtos_task_create.
 * summary:
 *   Retrieves the system heap descriptor and allocates a stack block of stack_size bytes
 *   from pool_idx, then calls rtos_task_create. Releases the block on failure.
 * @end */

int rtos_task_alloc_and_create(RtosTask *self, int priority, int stack_size, int pool_idx)
{
  RtosHeapPool *heap_desc;
  uint32_t *block_ptr;
  int result;

  heap_desc = get_system_heap();
  /* B-3 dropped-arg fix preserved: arg2=stack_size (p3), arg3=pool_idx (p4). */
  block_ptr = (uint32_t *)mempool_get_block(heap_desc, (void *)stack_size, pool_idx);
  if (block_ptr == (uint32_t *)0x0) {
    result = -1;
  }
  else {
    result = rtos_task_create(self, 0, priority, block_ptr, stack_size);
    if (result < 0) {
      mempool_release_block(heap_desc, (void *)block_ptr);
    }
  }
  return result;
}

/* @k10d rtos_task_start @ 0x1045a0b2
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Activates (sta_tsk) the task identified by self->task_id, passing self as exinf.
 * @end */

bool rtos_task_start(RtosTask *self)
{
  int check_result;

  check_result = -3;
  if (0 < self->task_id) {
    check_result = __trap_check_task_state_transition((int)(short)self->task_id, (uint32_t)self);
  }
  return check_result == 0;
}

/* @k10d rtos_task_entry_trampoline @ 0x1045a16a
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Common REALOS task entry trampoline: invokes virtual slot 2 (run) on self, then calls
 *   ext_tsk (__trap_rtos_sched_start_gate).
 * @end */

void rtos_task_entry_trampoline(RtosTask *self)
{
  vtbl_entry *vt = (vtbl_entry *)self->vtable;

  (vt[2].fn)(vt[2].adj + (int)self);
  __trap_rtos_sched_start_gate();
  return;
}

/* @k10d rtos_task_create @ 0x1045a190
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates a REALOS task (acre_tsk when task_id == 0, cre_tsk otherwise), writes the
 *   0x5aa55aa5 stack canary, and stores task_id/priority/stack_base/stack_size in self.
 * @end */

int rtos_task_create(RtosTask *self, int task_id, int priority,
                     uint32_t *stack_base, int stack_size)
{
  struct {
    uint32_t attr;
    uint32_t exinf;
    uint32_t task_fn;
    uint32_t prio_hi16;
    uint32_t stksz;
    uint32_t stk;
  } task_param_block;
  int trap_result;

  self->priority   = priority;
  self->stack_base = stack_base;
  self->stack_size = stack_size;
  *stack_base      = 0x5aa55aa5;
  self->task_id    = 0;

  /* B-1 descriptor layout verified against stock 0x1045a190 disasm:
   * +0=0, +4=exinf(self), +8=rtos_task_entry_trampoline, +0xc=priority<<16 (big-endian lduh),
   * +0x10=stack_size, +0x14=stack_base. */
  task_param_block.attr      = 0;
  task_param_block.exinf     = (uint32_t)self;
  task_param_block.task_fn   = (uint32_t)rtos_task_entry_trampoline;
  task_param_block.prio_hi16 = (uint32_t)priority << 0x10;
  task_param_block.stksz     = (uint32_t)stack_size;
  task_param_block.stk       = (uint32_t)stack_base;

  if (task_id == 0) {
    trap_result = __trap_allocate_kernel_task_slot_1000dac0(&task_param_block.attr);
    if (0 < trap_result) {
      self->task_id = trap_result;
      return trap_result;
    }
  }
  else {
    self->task_id = task_id;
    trap_result = __trap_validate_and_store_task_params((int)(short)task_id,
                                                        &task_param_block.attr);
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
