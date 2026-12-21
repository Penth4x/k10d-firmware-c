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
 *   object when this is NULL, initialises RtosTask base + embedded RtosMailbox, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a2b50; returns param_1
 * @end */

RtosMsgTask *rtos_msg_task_new(RtosMsgTask *self)
{
  /* If self is NULL, allocate a 0x1c-byte object; abort on OOM. */
  if ((self != (RtosMsgTask *)0x0) ||
      (self = (RtosMsgTask *)heap_alloc((void *)sizeof(RtosMsgTask)), self != (RtosMsgTask *)0x0)) {
    rtos_task_new(&self->task);
    self->task.vtable = (uint32_t)&DAT_105a2b50/*ROM*/;
    rtos_mailbox_new(&self->mailbox);
    rtos_mailbox_init_default(&self->mailbox);
  }
  return self;
}

/* @k10d rtos_msg_task_delete @ 0x10459a78
 * name: verified (structural evidence: stores vtable 0x105a2b50 to *this; heap_free(this) under (param_2 & 1))
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a2b50 (vtable 0x105a2b50): resets the vtable,
 *   destroys embedded mailbox + RtosTask base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a2b50 to *this; heap_free(this) under (param_2 & 1)
 * @end */

void rtos_msg_task_delete(RtosMsgTask *self, uint flags)
{
  if (self != (RtosMsgTask *)0x0) {
    self->task.vtable = (uint32_t)&DAT_105a2b50/*ROM*/;
    rtos_mailbox_delete(&self->mailbox, 2);
    rtos_task_delete(&self->task, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d rtos_msg_task_send @ 0x10459abe
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Sends a message to self->mailbox via rtos_mailbox_send.
 * B-3 FIX (d327): original bytes (0x10459abe) remap r4 -> self+0x14 (&self->mailbox) and
 *   pass r5 (payload) and r6 (priority) through unchanged to rtos_mailbox_send.
 * @end */

int rtos_msg_task_send(RtosMsgTask *self, void *payload, uint32_t priority)
{
  return rtos_mailbox_send(&self->mailbox, payload, priority);
}

/* @k10d rtos_msg_task_recv_poll @ 0x10459ad2
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Polls self->mailbox via rtos_mailbox_recv_poll.
 * @end */

uint32_t rtos_msg_task_recv_poll(RtosMsgTask *self, uint32_t *out_payload)
{
  return rtos_mailbox_recv_poll(&self->mailbox, out_payload);
}

/* @k10d rtos_msg_task_has_pending @ 0x10459ae6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Checks whether self->mailbox has a pending message via rtos_mailbox_has_pending.
 * @end */

uint32_t rtos_msg_task_has_pending(RtosMsgTask *self)
{
  return rtos_mailbox_has_pending(&self->mailbox);
}

/* @k10d rtos_msg_task_run_loop @ 0x10459afa
 * name: earlier (carried from an earlier Ghidra session)
 * unit: 127_rtos_kernel_services (unit names are model-proposed)
 * purpose:
 *   Infinite message pump: blocks on rtos_mailbox_recv_timed(&self->mailbox, ...) and
 *   dispatches each received 32-bit payload to virtual slot 3 (on_message).
 * @end */

void rtos_msg_task_run_loop(RtosMsgTask *self)
{
  int iVar1;
  uint32_t msg_payload;

  msg_payload = 0;
  do {
    do {
      iVar1 = rtos_mailbox_recv_timed(&self->mailbox, &msg_payload, uRam105a2b18);
    } while (iVar1 == 0);
    (((vtbl_entry *)(self->task.vtable))[3].fn)
              ((int)self + (int)((vtbl_entry *)(self->task.vtable))[3].adj, msg_payload);
  } while (true);
}
