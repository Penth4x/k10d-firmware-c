/* CpucomCmd03Channel (8 methods) — Companion CPUCOM Command 0x03 Channel (7B TX). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_mutex.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_cmd03_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_cmd03_channel_new @ 0x10463e3a
 * name: verified (structural evidence: heap_alloc(0x58) when NULL; stores vtable 0x105a7818; returns param_1)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7818 (vtable 0x105a7818, 0x58 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x58) when NULL; stores vtable 0x105a7818; returns param_1
 * @end */
CpucomCmd03Channel *cpucom_cmd03_channel_new(CpucomCmd03Channel *self)
{
  if ((self != NULL) ||
      (self = (CpucomCmd03Channel *)heap_alloc((void *)sizeof(CpucomCmd03Channel)), self != NULL)) {
    int i;
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 0, 7);
    self->vtable = 0x105a7818u/*ROM*/;
    self->reply_vtable = 0x105a78a8u/*ROM*/;
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(void *)self->sub_obj));
    for (i = 0; i < 7; i++) {
      self->shadow_buf[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_cmd03_channel_delete @ 0x10463eb4
 * name: verified (structural evidence: stores vtable 0x105a7818 to *this; heap_free(this) under (param_2 & 1))
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7818 (vtable 0x105a7818): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7818 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_cmd03_channel_delete(CpucomCmd03Channel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7818u/*ROM*/;
    self->reply_vtable = 0x105a78a8u/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((char *)(void *)self->sub_obj), 2);
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_cmd03_channel_init @ 0x10463f02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
uint32_t cpucom_cmd03_channel_init(CpucomCmd03Channel *self)
{
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)(void *)self->sub_obj), 1, 0x1f);
  return 1;
}

/* @k10d cpucom_cmd03_channel_set_field @ 0x10463f28
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Dispatches a property update to a virtual method based on a selector index.
 * summary:
 *   The function selects a virtual method slot at offset 0x4c of the object pointed to by
 *   *param_1. It passes a derived 'this' pointer (param_1 + offset 0x48), a selector index
 *   (0-6) derived from param_2, and a value derived from param_3. For selectors 0, 1, 2,
 *   and 3, it calls helper functions cpucom_cmd03_hi_byte and cpucom_cmd03_lo_byte
 *   to process the value before the virtual call. The specific meaning of the properties
 *   and the object type is not determinable from the pseudocode alone.
 * @end */
void cpucom_cmd03_channel_set_field(CpucomCmd03Channel *self, int field_idx, uint val)
{
  if (field_idx == 0) {
    uint hi = cpucom_cmd03_hi_byte(self, (int)(val & 0xffffu));
    uint8_t lo = cpucom_cmd03_lo_byte(self, (uint8_t)(val & 0xffffu));
    cpucom_msg_set_byte(self, 0, (uint8_t)hi, 0xff);
    cpucom_msg_set_byte(self, 1, lo, 0xff);
  } else if (field_idx == 1) {
    cpucom_msg_set_byte(self, 2, (uint8_t)(val & 0xffu), 0xff);
  } else if (field_idx == 2) {
    uint hi = cpucom_cmd03_hi_byte(self, (int)(val & 0xffffu));
    uint8_t lo = cpucom_cmd03_lo_byte(self, (uint8_t)(val & 0xffffu));
    cpucom_msg_set_byte(self, 3, (uint8_t)hi, 0xff);
    cpucom_msg_set_byte(self, 4, lo, 0xff);
  } else if (field_idx == 3) {
    cpucom_msg_set_byte(self, 5, (uint8_t)(val & 0xffu), 0xff);
  } else if (field_idx == 4) {
    cpucom_msg_set_byte(self, 6, (uint8_t)(val & 0xffu), 0xff);
  }
}

/* @k10d cpucom_cmd03_channel_get_field @ 0x1046402a
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 140_property_access (unit names are model-proposed)
 * purpose:
 *   Dispatches a virtual method call on an object based on an index parameter, combining
 *   two results for some cases.
 * summary:
 *   The function uses a switch on param_2 to select which virtual slot (offset 0x5c) to
 *   call on the object pointed to by param_1. For indices 0 and 2, it calls the virtual
 *   method twice with different arguments and passes the results to
 *   cpucom_ch_base_pack_u16. For indices 1, 3, and 4, it returns the result of a
 *   single virtual call directly. The virtual call idiom indicates slot 9 (0x5c/8 - 1). The
 *   specific camera subsystem is not determinable from the pseudocode alone.
 * @end */
uint cpucom_cmd03_channel_get_field(CpucomCmd03Channel *self, int field_idx)
{
  const vtbl_entry *vt = *(const vtbl_entry *const *)self;
  ushort lo;
  short hi;
  if (field_idx == 0) {
    lo = (ushort)vt[11].fn((uint8_t *)self + vt[11].adj, 1, 0xff);
    hi = (short)vt[11].fn((uint8_t *)self + vt[11].adj, 0, 0xff);
    return (uint)cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), lo, hi);
  }
  if (field_idx == 1) {
    return (uint)vt[11].fn((uint8_t *)self + vt[11].adj, 2, 0xff);
  }
  if (field_idx == 2) {
    lo = (ushort)vt[11].fn((uint8_t *)self + vt[11].adj, 4, 0xff);
    hi = (short)vt[11].fn((uint8_t *)self + vt[11].adj, 3, 0xff);
    return (uint)cpucom_ch_base_pack_u16((CpucomChannelBase *)(uintptr_t)(self), lo, hi);
  }
  if (field_idx == 3) {
    return (uint)vt[11].fn((uint8_t *)self + vt[11].adj, 5, 0xff);
  }
  if (field_idx == 4) {
    return (uint)vt[11].fn((uint8_t *)self + vt[11].adj, 6, 0xff);
  }
  return 0u;
}

/* @k10d cpucom_cmd03_channel_send @ 0x10464100
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
uint32_t cpucom_cmd03_channel_send(CpucomCmd03Channel *self, void *reply_ctx)
{
  uint32_t ret = 0;
  if (async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, reply_ctx)) {
    void *tx_msg = self->tx_msg;
    const uint8_t *tx_buf;
    uint count;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), uRam105a7814);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), (uint)bRam105a7815);
    tx_buf = (const uint8_t *)cpucom_get_tx_buf(self);
    count = (uint)bRam105a7815;
    while (count != 0) {
      count--;
      self->shadow_buf[count] = tx_buf[count];
    }
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(self->shadow_buf));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(reply_ctx));
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x1080001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}

/* @k10d cpucom_cmd03_lo_byte @ 0x104641b8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
uint8_t cpucom_cmd03_lo_byte(CpucomCmd03Channel *self, uint8_t val)
{
  (void)self;
  return val;
}

/* @k10d cpucom_cmd03_hi_byte @ 0x104641be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 140_property_access (unit names are model-proposed)
 * @end */
uint cpucom_cmd03_hi_byte(CpucomCmd03Channel *self, int val)
{
  (void)self;
  return (uint)((val >> 8) & 0xff);
}
