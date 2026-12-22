/* ---------------------------------------------------------------------------
 * cpucom_status_ctx.c — CpucomStatusCtx class (vtable 0x105a78c0, 0x64 bytes, 6 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_status_read_buf          @ 0x10464472
 *   cpucom_ctx_notify_listeners     @ 0x104645e4
 *   cpucom_ctx_mark_reply_done      @ 0x10464698
 *   cpucom_status_update_masked_byte @ 0x104646b0
 *   cpucom_status_write_buf         @ 0x104646f4
 *   cpucom_ctx_resubmit             @ 0x104644c8
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_status_ctx.h"
#include "async_listener_slot.h"

/* @k10d cpucom_status_ctx_new @ 0x104641c6
 * name: verified (structural evidence: heap_alloc(0x64) when NULL; stores vtable 0x105a7994; returns param_1)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7994 (vtable 0x105a7994, 0x64 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x64) when NULL; stores vtable 0x105a7994; returns param_1
 * @end */
CpucomStatusCtx *cpucom_status_ctx_new(CpucomStatusCtx *self)
{
  if ((self != NULL) ||
      (self = (CpucomStatusCtx *)heap_alloc((void *)sizeof(CpucomStatusCtx)), self != NULL)) {
    int i;
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0, 5);
    self->vtable = 0x105a7994u/*ROM*/;
    *(uint32_t *)(void *)self->reply_ctx = 0x105a7a24u/*ROM*/;
    self->dirty_flag = 1;
    for (i = 0; i < 5; i++) {
      self->shadow_buf[i] = 0;
    }
    for (i = 0; i < 4; i++) {
      self->listeners[0][i] = (int *)0x0;
    }
  }
  return self;
}

/* @k10d cpucom_status_ctx_delete @ 0x10464248
 * name: verified (structural evidence: stores vtable 0x105a7994 to *this; heap_free(this) under (param_2 & 1))
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7994 (vtable 0x105a7994): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7994 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_status_ctx_delete(CpucomStatusCtx *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7994u/*ROM*/;
    *(uint32_t *)(void *)self->reply_ctx = 0x105a7a24u/*ROM*/;
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_status_ctx_register_cmd @ 0x10464288
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Calls a base-class virtual method and registers a command byte with the CPUCOM
 *   companion-chip interface.
 * summary:
 *   The function takes an object pointer, invokes virtual slot 2 of its base class
 *   cls_105a7bf0 via cpucom_ch_base_init, then calls cpucom_ch_base_register_cmd with the
 *   object and a byte from bRam105a78c2. This appears to be a virtual method (slot 2) of
 *   cls_105a7994 that sets up a command registration on the SPI-like companion channel at
 *   0x5c004040. The specific command byte value is read from a RAM location, so the exact
 *   command is data-dependent.
 * @end */
void cpucom_status_ctx_register_cmd(CpucomStatusCtx *self)
{
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)(self), (uint)bRam105a78c2);
}

/* @k10d cpucom_status_ctx_set_field @ 0x104642ae
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
void cpucom_status_ctx_set_field(CpucomStatusCtx *self, int field_idx, uint val)
{
  if (field_idx == 0x18) {
    cpucom_msg_set_byte(self, 0, (uint8_t)(((int)val >> 24) & 0xff), 0xff);
    cpucom_msg_set_byte(self, 1, (uint8_t)(((int)val >> 16) & 0xff), 0xff);
    cpucom_msg_set_byte(self, 2, (uint8_t)(((int)val >> 8) & 0xff), 0xff);
    cpucom_msg_set_byte(self, 3, (uint8_t)(val & 0xffu), 0xff);
  } else if (field_idx == 0x19) {
    cpucom_msg_set_byte(self, 4, (uint8_t)(((int)val >> 24) & 0xff), 0xff);
  } else {
    int desc = field_idx * 8;
    cpucom_msg_set_byte(
        self,
        (int)(*(uint *)(DAT_105a78c4 + desc) & 0xffu),
        (uint8_t)((val << (DAT_105a78c4[desc + 5] & 0x1fu)) & 0xffu),
        DAT_105a78c4[desc + 4]);
  }
}

/* @k10d cpucom_status_ctx_get_field @ 0x1046437a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Reads a specific field from an object via a virtual getter and shifts the result based
 *   on a lookup table.
 * summary:
 *   The function dispatches to a virtual method (slot 11) of the object in param_1 to
 *   retrieve a value. It handles three cases: param_2 == 0x18 reads four consecutive fields
 *   (indices 0-3) and passes them to cpucom_ch_base_pack_u32_bytes; param_2 == 0x19 reads field 4 and
 *   passes it to cpucom_ch_base_pack_u32_bytes with other arguments zeroed; otherwise it uses a
 *   lookup table at 0x105a78c4 to determine the field index and shift amount, reads the
 *   field, and returns the shifted value directly. The role of the specific data being read
 *   is not determinable from the pseudocode alone.
 * @end */
uint cpucom_status_ctx_get_field(CpucomStatusCtx *self, int field_idx)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  uint b0;
  int b1;
  int b2;
  uint8_t b3;
  if (field_idx == 0x18) {
    b0 = (uint)vt[11].fn((uint8_t *)self + vt[11].adj, 3, 0xff);
    b1 = (int)vt[11].fn((uint8_t *)self + vt[11].adj, 2, 0xff);
    b2 = (int)vt[11].fn((uint8_t *)self + vt[11].adj, 1, 0xff);
    b3 = (uint8_t)vt[11].fn((uint8_t *)self + vt[11].adj, 0, 0xff);
    return cpucom_ch_base_pack_u32_bytes((CpucomChannelBase *)(uintptr_t)(self), b0, b1, b2, b3);
  }
  if (field_idx == 0x19) {
    b3 = (uint8_t)vt[11].fn((uint8_t *)self + vt[11].adj, 4, 0xff);
    return cpucom_ch_base_pack_u32_bytes((CpucomChannelBase *)(uintptr_t)(self), 0, 0, 0, b3);
  }
  {
    int desc = field_idx * 8;
    int raw = (int)vt[11].fn(
        (uint8_t *)self + vt[11].adj,
        *(uint *)(DAT_105a78c4 + desc) & 0xffu,
        DAT_105a78c4[desc + 4]);
    return (uint)(raw >> (DAT_105a78c4[desc + 5] & 0x1fu));
  }
}

/* @k10d cpucom_status_ctx_set_dirty @ 0x1046444e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Calls two helpers on an object and stores a byte at offset 0x60.
 * summary:
 *   The function takes an object pointer and a byte value. It calls cpucom_ch_base_lock_tx
 *   with the object, writes the byte to offset 0x60 of the object, and then calls
 *   cpucom_ch_base_unlock_tx with the object. The specific roles of the helpers and the
 *   object are unknown.
 * @end */
void cpucom_status_ctx_set_dirty(CpucomStatusCtx *self, uint8_t dirty)
{
  cpucom_ch_base_lock_tx((CpucomChannelBase *)(uintptr_t)(self));
  self->dirty_flag = dirty;
  cpucom_ch_base_unlock_tx((CpucomChannelBase *)(uintptr_t)(self));
}

/* @k10d cpucom_status_read_buf @ 0x10464472
 * name: verified (ROM-verified: CPUCOM Cmd 0x01 5B Status Poll, copies TX/RX buf from vtable[13] under lock)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_read_buf(CpucomStatusCtx *self, int dst_buf)
{
  bool acquired;
  uint8_t *tx_buf;
  uint8_t *dst;
  uint j;

  acquired = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, self->reply_ctx);
  if (acquired) {
    tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
    dst = (uint8_t *)dst_buf;
    for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
      dst[j] = tx_buf[j];
    }
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
}

/* @k10d cpucom_ctx_notify_listeners @ 0x104645e4
 * name: verified (ROM-verified: notifies listeners[ch][0..3] at +0x50 with evt 0x0c0001; resubmits if none active)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_ctx_notify_listeners(CpucomStatusCtx *self, int ch_idx, uint32_t arg)
{
  bool any_active = false;
  int slot;

  for (slot = 0; slot < 4; slot++) {
    int *listener = self->listeners[ch_idx][slot];
    if (listener != NULL && listener_is_active(listener)) {
      listener_on_event(listener, 0x0c0001, arg);
      any_active = true;
    }
  }
  if (!any_active) {
    cpucom_ctx_resubmit(self, self->reply_ctx);
  }
}

/* @k10d cpucom_ctx_mark_reply_done @ 0x10464698
 * name: verified (ROM-verified: signals eventflag +0x34 bit 2)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_ctx_mark_reply_done(CpucomStatusCtx *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return 0;
}

/* @k10d cpucom_status_update_masked_byte @ 0x104646b0
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, masked byte write to buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_update_masked_byte(CpucomStatusCtx *self, int offset, byte val, byte mask)
{
  uint8_t *buf_ptr;

  cpucom_ch_base_lock_tx((CpucomChannelBase *)(uintptr_t)(self));
  buf_ptr = self->buf_ptr;
  if (buf_ptr != NULL) {
    buf_ptr[offset] = (buf_ptr[offset] & (byte)(mask ^ 0xff)) | (val & mask);
    self->dirty_flag = 1;
  }
  cpucom_ch_base_unlock_tx((CpucomChannelBase *)(uintptr_t)(self));
}

/* @k10d cpucom_status_write_buf @ 0x104646f4
 * name: verified (ROM-verified: CPUCOM Cmd 0x01, bulk byte copy into buf at +0x10, sets dirty +0x60 = 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_status_write_buf(CpucomStatusCtx *self, int src_buf, int len)
{
  uint8_t *buf_ptr;
  const uint8_t *src;
  uint j;

  cpucom_ch_base_lock_tx((CpucomChannelBase *)(uintptr_t)(self));
  buf_ptr = self->buf_ptr;
  if (buf_ptr != NULL) {
    src = (const uint8_t *)src_buf;
    for (j = 0; j < (uint)len; j++) {
      buf_ptr[j] = src[j];
    }
    self->dirty_flag = 1;
  }
  cpucom_ch_base_unlock_tx((CpucomChannelBase *)(uintptr_t)(self));
}

/* @k10d cpucom_ctx_resubmit @ 0x104644c8
 * name: verified (ROM-verified: cls_105a78c0, locks +0x1c, copies 5B shadow +0x48, posts 0x1090001)
 * unit: 141_cpucom_transaction_manager
 * @end */
int cpucom_ctx_resubmit(CpucomStatusCtx *self, void *reply_ctx)
{
  bool acquired;
  void *tx_msg;
  uint8_t *tx_buf;
  int ret = 0;
  uint j;

  acquired = async_listener_slot_attach((AsyncListenerSlot *)self->lock_obj, reply_ctx);
  if (acquired) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), DAT_105a78c0/*ROM*/);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)DAT_105a78c1/*ROM*/);
    tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
    if (tx_buf != NULL) {
      cpucom_ch_base_lock_tx((CpucomChannelBase *)(uintptr_t)(self));
      for (j = 0; j < DAT_105a78c1/*ROM*/; j++) {
        self->shadow_buf[j] = tx_buf[j];
      }
      self->dirty_flag = 0;
      cpucom_ch_base_unlock_tx((CpucomChannelBase *)(uintptr_t)(self));
    }
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->shadow_buf));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1090001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    if (ret == 0) {
      self->dirty_flag = 1;
    }
    async_listener_slot_detach((AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}
