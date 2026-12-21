/* CpucomCmd02Channel (3 methods) — Companion CPUCOM Command 0x02 Channel (2B TX). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_cmd02_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_cmd02_channel_new @ 0x10463b78
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105a776c; returns param_1)
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a776c (vtable 0x105a776c, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105a776c; returns param_1
 * @end */
CpucomCmd02Channel *cpucom_cmd02_channel_new(CpucomCmd02Channel *self)
{
  if ((self != NULL) ||
      (self = (CpucomCmd02Channel *)heap_alloc((void *)sizeof(CpucomCmd02Channel)), self != NULL)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0, 2);
    self->vtable = 0x105a776cu/*ROM*/;
    self->reply_vtable = 0x105a77fcu/*ROM*/;
    self->shadow_buf[0] = 0;
    self->shadow_buf[1] = 0;
  }
  return self;
}

/* @k10d cpucom_cmd02_channel_delete @ 0x10463bc6
 * name: verified (structural evidence: stores vtable 0x105a776c to *this; heap_free(this) under (param_2 & 1))
 * unit: 139_cpucom_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a776c (vtable 0x105a776c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a776c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_cmd02_channel_delete(CpucomCmd02Channel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a776cu/*ROM*/;
    self->reply_vtable = 0x105a77fcu/*ROM*/;
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_cmd02_channel_send @ 0x10463d82
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Transmits a data buffer to the companion chip via the CPUCOM SPI interface after a pre-
 *   check.
 * summary:
 *   The function first calls set_pointer_and_clear_flag to validate or prepare the context.
 *   If successful, it sets a command via cpucom_msg_set_cmd, initiates a transfer with
 *   cpucom_msg_set_data_len, and copies data from a virtual object method result into a
 *   local buffer. It then sends the buffer and parameters using cpucom_msg_set_data_ptr,
 *   cpucom_msg_set_reply_ctx, and cpucom_msg_set_event_id, finally calling
 *   cpucom_ch_base_submit_msg and delete_signal_semaphore to finalize the operation.
 * @end */
uint32_t cpucom_cmd02_channel_send(CpucomCmd02Channel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    const uint8_t *tx_buf;
    uint count;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a76e8/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a76e9/*ROM*/);
    tx_buf = (const uint8_t *)cpucom_get_tx_buf(self);
    count = (uint)DAT_105a76e9/*ROM*/;
    while (count != 0) {
      count--;
      self->shadow_buf[count] = tx_buf[count];
    }
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->shadow_buf));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1070001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}
