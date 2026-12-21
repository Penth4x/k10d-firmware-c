/* ---------------------------------------------------------------------------
 * settings_dispatcher.c — SettingsDispatcher class (vtable 0x105a8d00, 0xc8 bytes, 16 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_semaphore.h"
#include "object_base.h"
#include "rtos_msg_task.h"
#include "rtos_task.h"
#include "settings_dispatcher.h"

/* @k10d settings_dispatcher_new @ 0x1046bfea
 * name: verified (structural evidence: heap_alloc(0xc8) when NULL; stores vtable 0x105a8d00; returns param_1)
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8d00 (vtable 0x105a8d00, 0xc8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc8) when NULL; stores vtable 0x105a8d00; returns param_1
 * @end */
SettingsDispatcher *settings_dispatcher_new(SettingsDispatcher *self)
{
  int i;

  if ((self != (SettingsDispatcher *)0x0) ||
      (self = (SettingsDispatcher *)heap_alloc((void *)sizeof(SettingsDispatcher)),
       self != (SettingsDispatcher *)0x0)) {
    subsystem_base_new((SubsystemBase *)(void *)(uintptr_t)((uint32_t *)self));
    rtos_msg_task_new((RtosMsgTask *)self->task_ctx);
    state_listener_base_new((StateListenerBase *)(void *)(uintptr_t)(&self->ack_vtable));
    client_handler_base_new((ClientHandlerBase *)(void *)((cls_1059e4b0 *)&self->client_vtable));
    self->vtable = 0x105a8d00/*ROM*/;
    self->task_vtable = 0x105a8d48/*ROM*/;
    self->ack_vtable = 0x105a8d68/*ROM*/;
    self->client_vtable = 0x105a8d80/*ROM*/;
    rtos_semaphore_new((RtosSemaphore *)(void *)&self->sem_obj);
    rtos_event_flag_new((RtosEventFlag *)(void *)(&self->flg_obj));
    for (i = 0; i < 36; i += 4) {
      self->slots[i]     = (void *)0x0;
      self->slots[i + 1] = (void *)0x0;
      self->slots[i + 2] = (void *)0x0;
      self->slots[i + 3] = (void *)0x0;
    }
  }
  return self;
}

/* @k10d settings_dispatcher_delete @ 0x1046c0a0
 * name: verified (structural evidence: stores vtable 0x105a8d00 to *this; heap_free(this) under (param_2 & 1))
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8d00 (vtable 0x105a8d00): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8d00 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void settings_dispatcher_delete(SettingsDispatcher *self, uint flags)
{
  if (self != (SettingsDispatcher *)0x0) {
    self->vtable = 0x105a8d00/*ROM*/;
    self->task_vtable = 0x105a8d48/*ROM*/;
    self->ack_vtable = 0x105a8d68/*ROM*/;
    self->client_vtable = 0x105a8d80/*ROM*/;
    rtos_event_flag_delete((RtosEventFlag *)(void *)(&self->flg_obj), 2);
    rtos_semaphore_delete((RtosSemaphore *)(void *)&self->sem_obj, 2);
    client_handler_base_delete((ClientHandlerBase *)(void *)((cls_1059e4b0 *)&self->client_vtable), 0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)((cls_1059e478 *)&self->ack_vtable), 0);
    rtos_msg_task_delete((RtosMsgTask *)self->task_ctx, 0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)((cls_1059e4e0 *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d settings_dispatcher_init @ 0x1046c13a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Initializes three fields of a 0xc8-byte object by calling three helper functions with
 *   fixed parameters.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls three unnamed helpers on
 *   different offsets: rtos_task_alloc_and_create on offset 4 with args (0x12, 0x2000, 4),
 *   forward_three_args_to_helper_10459edc on offset 0xb8 with args (8, 8), and wait_flg_obj
 *   on offset 0xc0 with arg 0. It returns 1. The object size matches the class size of 0xc8
 *   bytes, suggesting this is an initialization or setup routine for the object's internal
 *   state.
 * @end */
uint32_t settings_dispatcher_init(SettingsDispatcher *self)
{
  rtos_task_alloc_and_create((RtosTask *)self->task_ctx, 0x12, 0x2000, 4);
  rtos_semaphore_create_auto((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_obj), 8, 8);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)((char *)&self->flg_obj), 0);
  return 1;
}

/* @k10d settings_dispatcher_stub_true @ 0x1046c178
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 150_settings_init (unit names are model-proposed)
 * purpose:
 *   Returns the constant value 1.
 * summary:
 *   This function is a virtual method (slot 3) of class cls_105a8d00 that simply returns 1.
 *   It has no callees and performs no side effects. The specific camera subsystem role is
 *   not determinable from the code alone.
 * @end */
uint32_t settings_dispatcher_stub_true(void)
{
  return 1;
}

/* @k10d settings_dispatcher_stub_noop @ 0x1046c17c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 150_settings_init (address-natural: after settings_dispatcher_stub_true 0x1046c178)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t settings_dispatcher_stub_noop(uint32_t arg)
{
  /* a bare ret: r4 (the first argument) comes back unchanged, and stock callers may read it */
  return arg;
}

/* @k10d settings_dispatcher_post @ 0x1046c17e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 150_settings_init (unit names are model-proposed)
 * @end */
uint32_t settings_dispatcher_post(SettingsDispatcher *self, uint32_t caller_cb, uint32_t snap_ptr)
{
  int ok;
  uint32_t *msg;
  uint32_t ret;

  ok = rtos_semaphore_wait_timed((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_obj), _DAT_105a2bf4/*ROM*/);
  if (ok == 0) {
    ret = 0x82;
  }
  else {
    msg = (uint32_t *)heap_alloc((void *)0x14);
    if (msg != (uint32_t *)0x0) {
      msg[4] = (uint32_t)&DAT_1059e4d0/*ROM*/;
      msg[0] = 0;
      msg[1] = 0;
      msg[2] = 0;
      msg[3] = 0;
      msg[0] = caller_cb;
      msg[1] = snap_ptr;
      rtos_msg_task_send((RtosMsgTask *)((int)(uintptr_t)self->task_ctx), (void *)msg, 0x2);
    }
    ret = 1;
  }
  return ret;
}

/* @k10d settings_dispatcher_on_ack @ 0x1046c206
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 150_settings_init (unit names are model-proposed)
 * @end */
uint32_t settings_dispatcher_on_ack(SettingsDispatcher *self, int event_id, uint32_t err_code)
{
  uint32_t flg;

  if ((event_id == 0x1000000) && (flg = settings_dispatcher_err_to_flag(self, (int)err_code), flg != 0)) {
    rtos_event_flag_set((RtosEventFlag *)(void *)((uint32_t *)&self->flg_obj), flg);
  }
  return 0;
}

/* @k10d settings_dispatcher_register_slot @ 0x1046c236
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 150_settings_init (address-natural: after settings_dispatcher_on_ack 0x1046c206)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool settings_dispatcher_register_slot(SettingsDispatcher *self, int slot_idx, void *handler)
{
  bool empty = (self->slots[slot_idx] == (void *)0x0);
  if (empty) {
    self->slots[slot_idx] = handler;
  }
  return empty;
}

/* @k10d settings_dispatcher_wait_idle @ 0x1046c250
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 151_settings_display_init (unit names are model-proposed)
 * purpose:
 *   Polls a flag at param_1+4 until it is zero, calling a clear routine each iteration.
 * summary:
 *   The function reads a value from the memory location param_1+4 via
 *   rtos_msg_task_has_pending. It loops while this value is non-zero, calling
 *   check_kernel_call_success_10459fea(1) on each pass. Once the value becomes zero, the
 *   loop exits and the function returns 1. The specific roles of the callees are unknown,
 *   but the pattern is a standard busy-wait or polling loop for a status flag.
 * @end */
uint32_t settings_dispatcher_wait_idle(SettingsDispatcher *self)
{
  int busy = rtos_msg_task_has_pending((RtosMsgTask *)((int)(uintptr_t)self->task_ctx));
  while (busy != 0) {
    check_kernel_call_success_10459fea(0x1);
    busy = rtos_msg_task_has_pending((RtosMsgTask *)((int)(uintptr_t)self->task_ctx));
  }
  return 1;
}

/* @k10d settings_dispatcher_reset_all @ 0x1046c284
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 151_settings_display_init (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x85c-byte buffer, initializes it, and fills a specific byte at offset
 *   0x216 with a descending sequence of values.
 * summary:
 *   The function first waits for a condition (via rtos_msg_task_recv_poll) to clear. It
 *   then allocates a 0x85c-byte block from the heap and initializes it using
 *   settings_snap_new. It sets the byte at offset 0x859 to 0xff. Finally, it
 *   iterates 8 times, decrementing a counter starting at 0x23 by 4 each time, and calls
 *   settings_dispatcher_invoke_slot four times per iteration with the current and three
 *   preceding values, writing each value to the buffer at offset 0x216 before the call.
 *   Returns 1 on success.
 * @end */
uint32_t settings_dispatcher_reset_all(SettingsDispatcher *self)
{
  int pending;
  SettingsSnapshot *snap;
  byte slot;
  int group;
  int queued_obj;

  queued_obj = 0;
  pending = rtos_msg_task_recv_poll((RtosMsgTask *)((int)(uintptr_t)self->task_ctx), &queued_obj);
  while (pending != 0) {
    if (queued_obj != 0) {
      (((vtbl_entry *)(*(int *)(queued_obj + 0x10)))[1].fn)
                ((int)((vtbl_entry *)(*(int *)(queued_obj + 0x10)))[1].adj + queued_obj, 3);
    }
    check_kernel_call_success_10459fea(0x1);
    pending = rtos_msg_task_recv_poll((RtosMsgTask *)((int)(uintptr_t)self->task_ctx), &queued_obj);
  }
  snap = (SettingsSnapshot *)heap_alloc((void *)sizeof(SettingsSnapshot));
  if (snap != (SettingsSnapshot *)0x0) {
    uint32_t ack_target = (uint32_t)(uintptr_t)&self->ack_vtable;
    settings_snap_new(snap);
    snap->flags = 0xff;
    group = 8;
    slot = 0x23;
    do {
      snap->slot_id = slot;
      settings_dispatcher_invoke_slot(self, (int)(uint)slot, ack_target, snap);
      snap->slot_id = (uint8_t)(slot - 1);
      settings_dispatcher_invoke_slot(self, (int)(uint)(byte)(slot - 1), ack_target, snap);
      snap->slot_id = (uint8_t)(slot - 2);
      settings_dispatcher_invoke_slot(self, (int)(uint)(byte)(slot - 2), ack_target, snap);
      snap->slot_id = (uint8_t)(slot - 3);
      settings_dispatcher_invoke_slot(self, (int)(uint)(byte)(slot - 3), ack_target, snap);
      group = group - 1;
      slot = (byte)(slot - 4);
    } while (-1 < group);
  }
  return 1;
}

/* @k10d settings_dispatcher_handle_req @ 0x1046c378
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 151_settings_display_init (unit names are model-proposed)
 * purpose:
 *   Signals a semaphore and invokes virtual callbacks on two object pointers to report
 *   completion status.
 * summary:
 *   The function first calls settings_dispatcher_dispatch_snap with the first argument and a
 *   derived offset. If the result is 1, it initializes a local variable and calls
 *   eventflag_wai_flg and eventflag_clr_flg on a sub-structure at offset 0xc0, then calls
 *   settings_dispatcher_flag_to_err. It then signals a semaphore object at offset 0xb8 of the
 *   first argument (sig_sem_obj). Finally, it performs two virtual calls: one on the object
 *   pointed to by param_2[4] (slot 1) with argument 3, and another on the object pointed to
 *   by *param_2 (slot 2) with arguments 0x1000000 and the result of the initial check.
 * @end */
void settings_dispatcher_handle_req(SettingsDispatcher *self, int *req)
{
  uint32_t res;
  int *caller;
  int vtbl;
  uint32_t flg_out;

  caller = (int *)req[0];
  res = settings_dispatcher_dispatch_snap(self, (uint32_t)(uintptr_t)&self->ack_vtable,
                                          (SettingsSnapshot *)(uintptr_t)req[1]);
  if (res == 1) {
    flg_out = 0;
    rtos_event_flag_wait_or((RtosEventFlag *)(void *)((uint32_t *)&self->flg_obj), 0x3f, (uint32_t *)(void *)(&flg_out), _DAT_105a2af0/*ROM*/);
    rtos_event_flag_clear((RtosEventFlag *)(void *)((uint32_t *)&self->flg_obj), flg_out);
    res = settings_dispatcher_flag_to_err(self, flg_out);
  }
  if (req != (int *)0x0) {
    (((vtbl_entry *)(req[4]))[1].fn)((int)*(short *)(req[4] + 8) + (int)req, 3);
  }
  rtos_semaphore_signal((RtosSemaphore *)(void *)(uintptr_t)((uint32_t *)&self->sem_obj));
  vtbl = *caller;
  (((vtbl_entry *)vtbl)[2].fn)((int)((vtbl_entry *)vtbl)[2].adj + (int)caller, 0x1000000, res);
}

/* @k10d settings_dispatcher_stub_one @ 0x1046c410
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 151_settings_display_init (address-natural: after settings_dispatcher_handle_req 0x1046c378)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t settings_dispatcher_stub_one(void)
{
  return 1;
}

/* @k10d settings_dispatcher_dispatch_snap @ 0x1046c414
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts the byte at offset 0x858 from param_3 and forwards it to
 *   settings_dispatcher_invoke_slot with param_1, param_2, and param_3.
 * summary:
 *   This function acts as a thin wrapper around settings_dispatcher_invoke_slot. It reads a
 *   single byte from the memory location param_3 + 0x858 and passes it as the second
 *   argument to the callee. The return value of settings_dispatcher_invoke_slot is returned
 *   directly. The specific role of the byte at offset 0x858 and the behavior of
 *   settings_dispatcher_invoke_slot are not known from the provided context.
 * @end */
uint32_t settings_dispatcher_dispatch_snap(SettingsDispatcher *self, uint32_t ack_target, SettingsSnapshot *snap)
{
  return settings_dispatcher_invoke_slot(self, (int)snap->slot_id, ack_target, snap);
}

/* @k10d settings_dispatcher_invoke_slot @ 0x1046c428
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 152_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual method call on an object pointer stored in an array, returning a
 *   status code.
 * summary:
 *   The function retrieves an object pointer from an array at offset 0x28 in param_1,
 *   indexed by param_2. It first calls virtual slot 2 (offset 0x14) to check a condition;
 *   if the result is non-zero, it calls virtual slot 3 (offset 0x1c) with param_3 and
 *   param_4. Returns 0x81 if the object is null, 0x82 if the first check fails, or the
 *   result of the second call otherwise.
 * @end */
uint32_t settings_dispatcher_invoke_slot(SettingsDispatcher *self, int slot_idx, uint32_t ack_target, void *snap)
{
  uint32_t ret = 0x81;
  int *handler = (int *)self->slots[slot_idx];

  if (handler != (int *)0x0) {
    int ready = (((vtbl_entry *)(*handler))[2].fn)((int)((vtbl_entry *)(*handler))[2].adj + (int)handler);
    if (ready == 0) {
      ret = 0x82;
    }
    else {
      int vtbl;
      handler = (int *)self->slots[slot_idx];
      vtbl = *handler;
      ret = (((vtbl_entry *)vtbl)[3].fn)((int)handler + (int)((vtbl_entry *)vtbl)[3].adj, ack_target, snap);
    }
  }
  return ret;
}

/* @k10d settings_dispatcher_flag_to_err @ 0x1046c480
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
uint32_t settings_dispatcher_flag_to_err(SettingsDispatcher *self, uint32_t flg_bits)
{
  uint32_t err;
  (void)self;

  switch (flg_bits) {
  case 1:
    err = 0;
    break;
  case 2:
    err = 0x80;
    break;
  case 4:
    err = 0x81;
    break;
  case 8:
    err = 0x82;
    break;
  case 0x10:
    err = 0x83;
    break;
  case 0x20:
    err = 0x84;
    break;
  default:
    err = 0;
    break;
  }
  return err;
}

/* @k10d settings_dispatcher_err_to_flag @ 0x1046c4b0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 152_settings_manager (unit names are model-proposed)
 * @end */
uint32_t settings_dispatcher_err_to_flag(SettingsDispatcher *self, int err_code)
{
  uint32_t flg;
  (void)self;

  if (err_code == 0x81) {
    flg = 4;
  }
  else if (err_code < 0x82) {
    if (err_code == 0) {
      flg = 1;
    }
    else if (err_code == 1) {
      flg = 0;
    }
    else {
      flg = 2;
    }
  }
  else if (err_code == 0x82) {
    flg = 8;
  }
  else if (err_code == 0x83) {
    flg = 0x10;
  }
  else if (err_code == 0x84) {
    flg = 0x20;
  }
  else {
    flg = 2;
  }
  return flg;
}
