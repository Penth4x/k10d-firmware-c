#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "syscall_traps.h"
#include "rtos_alarm.h"

/* @k10d rtos_alarm_new @ 0x10459380
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a2a8c; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2a8c (vtable 0x105a2a8c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a2a8c; returns param_1
 * @end */

void rtos_alarm_new(cls_105a2a8c *obj)

{
  if ((obj != 0) ||
     (obj = (cls_105a2a8c *)heap_alloc((void *)8), obj != 0)) {
    obj->field_0x4 = (uint32_t)&DAT_105a2a8c/*ROM*/;  /* vtable pointer */
    obj->field_0x0 = 0;
  }
  return;
}

/* @k10d rtos_alarm_delete @ 0x104593a6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor for class cls_105a2a8c: resets the vtable pointer and frees the
 *   object when the flag bit is set.
 * summary:
 *   This is virtual slot 1 (the deleting destructor) of class cls_105a2a8c. It writes the
 *   class vtable address (0x105a2a8c) into the object's first word to mark it as destroyed,
 *   then calls heap_free on the object if param_2 bit 0 is set. It is called by the
 *   deleting destructors of several other classes, indicating cls_105a2a8c is a base class
 *   or member that is cleaned up during their destruction.
 * @end */

void rtos_alarm_delete(void *param_1,uint param_2)

{
  if ((param_1 != 0) &&
     (*(void **)((int)param_1 + 4) = &DAT_105a2a8c/*ROM*/, (param_2 & 1) != 0)) {
    heap_free((void *)param_1);
  }
  return;
}

/* @k10d rtos_alarm_create @ 0x104593c8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Creates a kernel object via find_free_queue_slot_1000d66c and stores the returned ID in
 *   the caller's pointer.
 * summary:
 *   Initializes a stack structure with a zero value and a function pointer to
 *   rtos_alarm_trampoline, then calls find_free_queue_slot_1000d66c to
 *   create a kernel object. If the call returns a positive ID, it stores that ID in the
 *   memory pointed to by param_1 and returns true; otherwise, it leaves param_1 as zero and
 *   returns false. This is a standard wrapper for creating a REALOS kernel object (like a
 *   task, mailbox, or semaphore).
 * @end */

bool rtos_alarm_create(int *param_1)

{
  int iVar1;
  /* Descriptor-split bug (same class as alloc_or_acquire_heap_block): the kernel reads a 3-word
   * descriptor {attr@+0, exinf@+4, handler@+8} (insert_timeout_queue_node copies +4 and +8), but the
   * decompiler emitted the fields as NON-adjacent, DESCENDING stack locals (uStack_10@sp+0x10,
   * piStack_c@sp+0xc, pcStack_8@sp+8) and passed &uStack_10, so +4/+8 landed on uninitialized slots
   * -> the created cyclic handler got a garbage handler/exinf; when activated it corrupted SP and
   * derailed (act_tsk path). Stock descriptor = {0, exinf=param_1, handler=0x10459448}; lay the
   * three words out contiguously. */
  uint32_t desc[3];

  desc[0] = 0;                                               /* attr */
  desc[1] = (uint32_t)param_1;                               /* exinf */
  desc[2] = (uint32_t)rtos_alarm_trampoline;  /* handler (0x10459448) */
  *param_1 = 0;
  iVar1 = __trap_find_free_queue_slot_1000d66c((void *)desc);
  if (0 < iVar1) {
    *param_1 = iVar1;
  }
  return 0 < iVar1;
}

/* @k10d rtos_alarm_start @ 0x10459400
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Validates that a heap allocation request is positive and returns true if the underlying
 *   allocator succeeds.
 * summary:
 *   Checks that both the pointer to the size and the size itself are positive. If valid, it
 *   calls store_value_in_kernel_table_slot with the size (cast to short) and returns true
 *   if the callee returns 0. Given the module context (rtos_wrappers_and_heap), this is
 *   likely a wrapper around a heap allocation or memory check routine.
 * @end */

bool rtos_alarm_start(int *count_ptr, int timeout)

{
  int result;

  result = -3; /* 0xfd sign-extended: initial failure code when validation fails */
  if ((0 < *count_ptr) && (0 < timeout)) {
    /* sign-extend the 16-bit count to int before passing to the kernel trap */
    result = __trap_store_value_in_kernel_table_slot((int)(short)*count_ptr, timeout);
  }
  return result == 0;
}

/* @k10d rtos_alarm_stop @ 0x10459426
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Returns true if the 16-bit kernel object id in *param_1 is non-zero and passes a
 *   validity check via validate_and_lock_task_slot.
 * summary:
 *   Reads a short from the first word of param_1. If it is positive, calls
 *   validate_and_lock_task_slot with that id and returns whether the result is zero;
 *   otherwise returns false. Lives in the rtos_wrappers_and_heap module alongside heap and
 *   mailbox wrappers, consistent with a ÂµITRON kernel-object id validity probe.
 * @end */

bool rtos_alarm_stop(int *param_1)

{
  int iVar1;
  
  iVar1 = -3;
  if (0 < *param_1) {
    iVar1 = __trap_validate_and_lock_task_slot((int)(short)*param_1);
  }
  return iVar1 == 0;
}

/* @k10d rtos_alarm_trampoline @ 0x10459448
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * @end */

void rtos_alarm_trampoline(void *param_1)

{
  (((vtbl_entry*)(*(int *)((int)param_1 + 4)))[2].fn)
            ((int)((vtbl_entry*)(*(int *)((int)param_1 + 4)))[2].adj + (int)param_1);
  return;
}
