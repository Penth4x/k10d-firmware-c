/* ---------------------------------------------------------------------------
 * cpucom_task6.c — CpucomTask6 class (vtable 0x105a7d6c, 0x140 bytes, 9 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "mode_event_disp_115.h"
#include "object_base.h"
#include "rtos_task.h"
#include "rtos_mailbox.h"
#include "cpucom_msg.h"
#include "cpucom_registry.h"
#include "cpucom_spi_driver.h"
#include "cpucom_poll_timeout.h"
#include "cpucom_task6.h"

/* @k10d cpucom_task6_new @ 0x10466250
 * name: verified (structural evidence: heap_alloc(0x140) when NULL; stores vtable 0x105a7d6c; returns param_1)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7d6c (vtable 0x105a7d6c, 0x140 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x140) when NULL; stores vtable 0x105a7d6c; returns param_1
 * @end */
CpucomTask6 *cpucom_task6_new(CpucomTask6 *self)
{
  int idx;
  int rem;

  if ((self != (CpucomTask6 *)0x0) ||
      (self = (CpucomTask6 *)heap_alloc((void *)sizeof(CpucomTask6)),
       self != (CpucomTask6 *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    rtos_task_new((RtosTask *)self->task_ctx);
    self->vtable = 0x105a7d6c/*ROM*/;
    self->task_vtable = 0x105a7d9c/*ROM*/;
    rtos_mailbox_new(&self->mailbox);
    self->poll_timeout = (CpucomPollTimeout *)0x0;
    self->spi_driver = (CpucomSpiDriver *)0x0;
    self->rx_msg = (CpucomMsg *)0x0;
    self->init_status = 0;
    self->last_error = 0;
    self->event_listener = (int *)0x0;
    self->irq15_task = (struct CpucomIrq15Task *)0x0;
    self->registry = (CpucomRegistry *)0x0;
    idx = 0;
    rem = 0x3f;
    do {
      self->rx_buf[idx] = 0;
      self->rx_buf[idx + 1] = 0;
      self->rx_buf[idx + 2] = 0;
      self->rx_buf[idx + 3] = 0;
      rem = rem - 1;
      idx = idx + 4;
    } while (-1 < rem);
  }
  return self;
}

/* @k10d cpucom_task6_delete @ 0x104662f6
 * name: verified (structural evidence: stores vtable 0x105a7d6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7d6c (vtable 0x105a7d6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7d6c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_task6_delete(CpucomTask6 *self, uint flags)
{
  if (self != (CpucomTask6 *)0x0) {
    self->vtable = 0x105a7d6c/*ROM*/;
    self->task_vtable = 0x105a7d9c/*ROM*/;
    rtos_mailbox_delete(&self->mailbox, 2);
    rtos_task_delete((RtosTask *)self->task_ctx, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_task6_init @ 0x10466352
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a 0x140-byte object by allocating a 0x18-byte sub-object and registering
 *   the parent in a global structure.
 * summary:
 *   This function is virtual slot 2 of class cls_105a7d6c. It allocates a 0x18-byte heap
 *   object, initializes it via cpucom_msg_new, and stores the pointer at offset 0x28
 *   of the parent object. It then links the parent object into a global structure returned
 *   by cpucom_registry_get_instance at offset 0x400. The specific subsystem role is not
 *   determinable from the provided pseudocode and unverified callees.
 * @end */
uint32_t cpucom_task6_init(CpucomTask6 *self)
{
  CpucomMsg *msg;
  CpucomRegistry *reg;

  rtos_task_alloc_and_create((RtosTask *)self->task_ctx, 8, 0x1000, 5);
  msg = (CpucomMsg *)heap_alloc((void *)sizeof(CpucomMsg));
  if (msg != (CpucomMsg *)0x0) {
    cpucom_msg_new(msg, 0);
  }
  self->rx_msg = msg;
  cpucom_msg_set_data_ptr(msg, self->rx_buf);
  rtos_mailbox_init_default(&self->mailbox);
  reg = cpucom_registry_get_instance();
  self->registry = reg;
  reg->transport = self;
  return 1;
}

/* @k10d cpucom_task6_stub_true @ 0x104663c4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1 with no side effects.
 * summary:
 *   This function is a trivial stub that immediately returns 1. It is virtual method slot 3
 *   of class cls_105a7d6c, which resides in the cpucom_spi_driver module. No callees are
 *   invoked and no memory is accessed.
 * @end */
uint32_t cpucom_task6_stub_true(void)
{
  return 1;
}

/* @k10d cpucom_task6_stub_noop @ 0x104663c8
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 142_cpucom_spi_driver (address-natural: after cpucom_task6_stub_true 0x104663c4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_task6_stub_noop(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d cpucom_repost_request @ 0x104663ca
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed clone_and_send_cpucom_msg)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Creates a copy of a CPUCOM message object and sends it to a mailbox.
 * summary:
 *   The function allocates a new message object using cpucom_msg_new, copies the
 *   command, size, and data payload from the source object (param_2) to the new object, and
 *   then sends the new object to the mailbox specified by param_1 via rtos_mailbox_send. It
 *   acts as a clone-and-dispatch operation for CPUCOM transactions.
 * @end */
uint32_t cpucom_repost_request(CpucomTask6 *self, CpucomMsg *msg)
{
  int idx;
  int idx2;
  int len;
  CpucomMsg *clone;
  uint32_t cmd;
  uint8_t *dst;
  uint8_t *src;
  void *reply_ctx;
  uint32_t event_id;

  len = (int)cpucom_msg_get_data_len(msg);
  clone = cpucom_msg_new((CpucomMsg *)0x0, (uint32_t)len);
  cmd = cpucom_msg_get_cmd(msg);
  cpucom_msg_set_cmd(clone, cmd);
  cpucom_msg_set_data_len(clone, (uint32_t)len);
  dst = cpucom_msg_get_data_ptr(clone);
  src = cpucom_msg_get_data_ptr(msg);
  idx = 0;
  if (len != 0) {
    len = len - 3;
    if (2 < len) {
      do {
        dst[idx] = src[idx];
        idx2 = idx + 2;
        dst[idx + 1] = src[idx + 1];
        idx = idx + 3;
        len = len - 3;
        dst[idx2] = src[idx2];
      } while (-1 < len);
    }
    for (len = len + 2; -1 < len; len = len - 1) {
      dst[idx] = src[idx];
      idx = idx + 1;
    }
  }
  reply_ctx = cpucom_msg_get_reply_ctx(msg);
  cpucom_msg_set_reply_ctx(clone, reply_ctx);
  event_id = cpucom_msg_get_event_id(msg);
  cpucom_msg_set_event_id(clone, event_id);
  return (uint32_t)rtos_mailbox_send(&self->mailbox, clone, 2);
}

/* @k10d ui_task6_body @ 0x104664a8
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed mailbox_task_main_loop)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Initializes a context object and enters an infinite loop receiving mailbox messages and
 *   dispatching each payload to a handler.
 * summary:
 *   The function calls cpucom_spi_driver_reset_hw on the pointer at offset 0x24 of
 *   param_1, stores the result of cpucom_execute_transaction(offset 0x20) at offset 0x12c,
 *   and calls cpucom_task6_notify_event. It then loops, blocking on
 *   mbx_receive_message using the mailbox ID at offset 0x18, and passes the received
 *   payload to cpucom_poll_driver for processing. The module context suggests a driver
 *   task, but the code itself only shows generic mailbox receive/dispatch mechanics.
 * @end */
void ui_task6_body(CpucomTask6 *self)
{
  uint32_t status;
  int got;
  CpucomMsg *tx_msg;

  cpucom_spi_driver_reset_hw(self->spi_driver);
  status = (uint32_t)cpucom_execute_transaction(self->poll_timeout);
  self->init_status = status;
  /* stock 0x104664ce: cmp #0,r6 / beq -> event 0x10002 when the transaction result is 0, else
   * 0x10003; the result itself is forwarded in r6 (qemu FRN_ARITY: callee arity 3) */
  cpucom_task6_notify_event(self, status == 0 ? 0x10002 : 0x10003, status);
  tx_msg = (CpucomMsg *)0x0;
  do {
    do {
      got = rtos_mailbox_recv_timed(&self->mailbox, (uint32_t *)&tx_msg, (uint32_t)uRam105a2b18);
    } while (got == 0);
    cpucom_poll_driver(self, tx_msg);
  } while (true);
}

struct cpucom_error_evt {
  uint32_t status;    /* +0x00 (r14-20): transfer error status (Code:%08x) */
  uint8_t in_cmd;     /* +0x04 (r14-16): incoming/request msg byte 0 (In Cmd:%02x, stb) */
  uint8_t _pad0[3];
  uint32_t in_size;   /* +0x08 (r14-12): incoming/request msg size/data (In Size:%d) */
  uint8_t out_cmd;    /* +0x0c (r14-8):  outgoing/tx_msg byte 0 (Out Cmd:%02x, stb) */
  uint8_t _pad1[3];
  uint32_t out_size;  /* +0x10 (r14-4):  outgoing/tx_msg size/data (Out Size:%d) */
};
_Static_assert(sizeof(struct cpucom_error_evt) == 20, "cpucom_error_evt size");
_Static_assert(offsetof(struct cpucom_error_evt, status) == 0x00, "status offset");
_Static_assert(offsetof(struct cpucom_error_evt, in_cmd) == 0x04, "in_cmd offset");
_Static_assert(offsetof(struct cpucom_error_evt, in_size) == 0x08, "in_size offset");
_Static_assert(offsetof(struct cpucom_error_evt, out_cmd) == 0x0c, "out_cmd offset");
_Static_assert(offsetof(struct cpucom_error_evt, out_size) == 0x10, "out_size offset");

/* @k10d cpucom_poll_driver @ 0x1046650e
 * name: earlier (carried from an earlier Ghidra session, not re-verified; the model, reading only this decompile, proposed complete_cpucom_spi_transaction)
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * purpose:
 *   Executes a CPUCOM SPI transfer, handles errors, and dispatches the response to a
 *   virtual handler.
 * summary:
 *   Calls cpucom_spi_xfer using pointers stored in the transaction context (param_1). If
 *   the transfer fails (non-zero return), it invokes error handling routines
 *   (cpucom_msg_get_cmd, cpucom_msg_get_data_len,
 *   cpucom_task6_notify_event). On success or failure, it retrieves a
 *   handler object and calls a virtual method (slot 2) with the response data and status
 *   flag. Finally, it updates the context state and calls cpucom_spi_cs_deassert.
 * @end */
void cpucom_poll_driver(CpucomTask6 *self, CpucomMsg *tx_msg)
{
  short adj;
  int err;
  int *reply_ctx;
  uint32_t event_id;
  bool failed;
  struct cpucom_error_evt evt;

  err = (int)cpucom_spi_xfer(self->spi_driver, tx_msg, self->rx_msg);
  self->last_error = (uint32_t)err;
  failed = err != (int)_DAT_105a7ce8/*ROM*/;
  if (failed) {
    /* Stock 0x1046654a..0x1046658c: 20-byte event record at r14-20 with byte fields
     * stored via stb at +0x04 (r14-16) and +0x0c (r14-8) for mode_ctrl_on_event 0x10001. */
    evt.status = self->last_error;
    evt.out_cmd = cpucom_msg_get_cmd(tx_msg);
    evt.out_size = cpucom_msg_get_data_len(tx_msg);
    evt.in_cmd = cpucom_msg_get_cmd(self->rx_msg);
    evt.in_size = cpucom_msg_get_data_len(self->rx_msg);
    cpucom_task6_notify_event(self, 0x10001, (uint32_t)&evt);
  }
  reply_ctx = (int *)cpucom_msg_get_reply_ctx(tx_msg);
  err = *reply_ctx;
  adj = *(short *)(err + 0x10);
  event_id = cpucom_msg_get_event_id(tx_msg);
  (((vtbl_entry *)err)[2].fn)((int)reply_ctx + (int)adj, event_id, failed);
  cpucom_msg_delete(tx_msg, 3);
  if (!failed) {
    cpucom_registry_dispatch_rx(self->registry, self->rx_msg);
  }
  cpucom_spi_cs_deassert(self->spi_driver);
}

/* @k10d cpucom_task6_notify_event @ 0x10466604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 142_cpucom_spi_driver (unit names are model-proposed)
 * @end */
/* B-3v FIX (d329): forwards caller's r5 (event) and r6 (arg) unchanged into vtable[3]. */
void cpucom_task6_notify_event(CpucomTask6 *self, uint32_t event, uint32_t arg)
{
  int *listener = self->event_listener;

  if (listener != (int *)0x0) {
    (((vtbl_entry *)(*listener))[3].fn)((int)((vtbl_entry *)(*listener))[3].adj + (int)listener, event, arg);
  }
}
