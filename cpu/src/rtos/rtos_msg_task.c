#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mailbox.h"
#include "rtos_task.h"
#include "rtos_msg_task.h"

/* @k10d rtos_msg_task_new @ 0x10459a2a
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a2b50; returns param_1)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a2b50 (vtable 0x105a2b50, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a2b50; returns param_1
 * @end */

int rtos_msg_task_new(cls_105a2b50 *self)
{
  /* If self is NULL, allocate a 0x1c-byte object; abort on OOM. */
  if ((self != (cls_105a2b50 *)0x0) ||
      (self = (cls_105a2b50 *)heap_alloc((void *)0x1c), self != (cls_105a2b50 *)0x0)) {
    rtos_task_new(&self->base_105a2c1c);
    self->field_0x10 = (uintptr_t)(&DAT_105a2b50/*ROM*/);
    rtos_mailbox_new((RtosMailbox *)(&self->base_105a2b30));
    rtos_mailbox_init_default((RtosMailbox *)&self->field_0x14);
  }
  return (int)self;
}

/* @k10d rtos_msg_task_delete @ 0x10459a78
 * name: verified (structural evidence: stores vtable 0x105a2b50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2b50 (vtable 0x105a2b50): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2b50 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void rtos_msg_task_delete(cls_105a2b50 *param_1,uint param_2)

{
  if (param_1 != (cls_105a2b50 *)0x0) {
    *(uint32_t *)&param_1->field_0x10 = (uint32_t)&DAT_105a2b50/*ROM*/;
    rtos_mailbox_delete((RtosMailbox *)(&param_1->field_0x14),2);
    rtos_task_delete(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d rtos_msg_task_send @ 0x10459abe
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed rtos_mailbox_init_default)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sends a message to the mailbox whose id is stored at param_1+0x14 via rtos_mailbox_send.
 * summary:
 *   One-call wrapper in the rtos_wrappers_and_heap module that forwards r5/r6 as the
 *   payload/code to rtos_mailbox_send, targeting the mailbox id at offset 0x14 of the object
 *   in param_1. Returns the kernel send status. No camera-specific role is evident from the
 *   code or callees.
 * B-3 FIX (d327): original bytes (verified static decode of 0x10459abe) only remap r4 ->
 *   param_1+0x14; r5 and r6 are passed THROUGH unchanged to rtos_mailbox_send. The decompile
 *   dropped them (r5_in/r6_in read as uninitialised locals), and every caller was emitted with
 *   a single argument, so the payload+code never reached the mailbox. Restore the two forwarded
 *   params; callers must be fixed to pass the built packet (r5) and code (r6).
 * @end */

/* Register-framework enqueue (internal command bus; interval engine + AE writers use it).
   payload -> r5 (message payload), priority -> r6 (message code). */

int rtos_msg_task_send(int ctx, void *payload, uint32_t priority)

{
  return rtos_mailbox_send((RtosMailbox *)(ctx + 0x14), payload, priority);
}

/* @k10d rtos_msg_task_recv_poll @ 0x10459ad2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Passes a pointer offset by 0x14 from param_1 to rtos_mailbox_recv_poll and
 *   returns its result.
 * summary:
 *   A thin one-call wrapper in the rtos_wrappers_and_heap module. It computes param_1 +
 *   0x14 and forwards it (along with in_r5) to rtos_mailbox_recv_poll, returning that
 *   callee's value unchanged. The role of rtos_mailbox_recv_poll is not yet known, so
 *   the specific kernel operation cannot be identified.
 * @end */

uint32_t rtos_msg_task_recv_poll(int param_1,uint32_t *param_2)

{
  uint32_t uVar1;
  
  uVar1 = rtos_mailbox_recv_poll((RtosMailbox *)(param_1 + 0x14),param_2);
  return uVar1;
}

/* @k10d rtos_msg_task_has_pending @ 0x10459ae6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Invokes virtual method slot 2 of the object at param_1+0x14 and returns its result.
 * summary:
 *   The function loads the vtable pointer from the object at param_1+0x14, then calls the
 *   third entry (slot 2) of that vtable with the object as the this pointer. It is a one-
 *   line thunk that forwards the return value. The callee at 0x104599ac is not in the
 *   database, but the pattern matches a virtual call idiom. No camera-specific behavior is
 *   evident from the code alone.
 * @end */

uint32_t rtos_msg_task_has_pending(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = rtos_mailbox_has_pending((RtosMailbox *)(param_1 + 0x14));
  return uVar1;
}

/* @k10d rtos_msg_task_run_loop @ 0x10459afa
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed dispatch_message_loop)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Infinite loop that blocks on a mailbox receive and dispatches the payload via a virtual
 *   method call.
 * summary:
 *   The function enters a do-while loop that calls mbx_receive_message using the mailbox ID
 *   stored at param_1 + 0x14. It stores the received 32-bit payload in a local variable and
 *   then invokes virtual slot 2 of the object pointed to by *(param_1 + 0x10), passing the
 *   payload as the argument. This acts as a standard message pump or event handler for the
 *   object.
 * @end */

void rtos_msg_task_run_loop(cls_105a2b50 *param_1)

{
  int iVar1;
  uint32_t uStack_c;
  
  uStack_c = 0;
  do {
    do {
      iVar1 = rtos_mailbox_recv_timed((RtosMailbox *)(&param_1->field_0x14),&uStack_c,uRam105a2b18);
    } while (iVar1 == 0);
    (((vtbl_entry*)(param_1->field_0x10))[3].fn)
              ((int)&param_1->field_0x0 + (int)((vtbl_entry*)(param_1->field_0x10))[3].adj,uStack_c);
  } while( true );
}
