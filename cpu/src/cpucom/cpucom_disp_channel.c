/* ---------------------------------------------------------------------------
 * cpucom_disp_channel.c — CpucomDispChannel class (vtable 0x105a7a9c, 0x58 bytes, 11 methods)
 *
 * Methods (in ROM address order):
 *   cpucom_disp_channel_new         @ 0x10464732
 *   cpucom_disp_channel_delete      @ 0x10464798
 *   cpucom_register_cmd_slot        @ 0x104647d8
 *   cpucom_disp_send_cmd_0x05       @ 0x104647fe
 *   cpucom_disp_send_cmd_0x06       @ 0x10464812
 *   cpucom_disp_send_cmd_0x1f       @ 0x10464826
 *   cpucom_disp_send_cmd_0x2f       @ 0x1046483e
 *   cpucom_disp_alloc_listener_slot @ 0x10464850
 *   cpucom_disp_notify_listeners    @ 0x10464884
 *   cpucom_disp_dispatch_cmd_0x07   @ 0x10464908
 *   cpucom_send_transaction         @ 0x1046494a
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_disp_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_disp_channel_new @ 0x10464732
 * name: verified (ROM-verified: CPUCOM DISP channel constructor, vtable 0x105a7a9c, 0x58 bytes)
 * unit: 141_cpucom_transaction_manager
 * @end */
CpucomDispChannel *cpucom_disp_channel_new(CpucomDispChannel *self)
{
  int slot;

  if (self != NULL || (self = (CpucomDispChannel *)heap_alloc((void *)sizeof(CpucomDispChannel)), self != NULL)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 1, 0x3d);
    self->vtable = 0x105a7a9cu;
    self->sub_vtable = 0x105a7b2cu;
    for (slot = 0; slot < 4; slot++) {
      self->listeners[slot] = NULL;
    }
  }
  return self;
}

/* @k10d cpucom_disp_channel_delete @ 0x10464798
 * name: verified (ROM-verified: CPUCOM DISP channel destructor, vtable 0x105a7a9c)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_disp_channel_delete(CpucomDispChannel *self, uint flags)
{
  if (self != NULL) {
    self->vtable = 0x105a7a9cu;
    self->sub_vtable = 0x105a7b2cu;
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_register_cmd_slot @ 0x104647d8
 * name: verified (ROM-verified: registers unsolicited cmd 0x07 from bRam105a7a44)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_register_cmd_slot(CpucomDispChannel *self)
{
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)(self));
  cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)(self), (uint)bRam105a7a44);
}

/* @k10d cpucom_disp_send_cmd_0x05 @ 0x104647fe
 * name: verified (ROM-verified: cls_105a7a9c, 61B top-LCD/display frame, idx 0)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_disp_send_cmd_0x05(CpucomDispChannel *self, void *reply_ctx, void *payload)
{
  return cpucom_send_transaction(self, (int)reply_ctx, 0, payload, 0);
}

/* @k10d cpucom_disp_send_cmd_0x06 @ 0x10464812
 * name: verified (ROM-verified: cls_105a7a9c, 9B cmd 0x06, idx 2)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_disp_send_cmd_0x06(CpucomDispChannel *self, void *reply_ctx, void *payload)
{
  return cpucom_send_transaction(self, (int)reply_ctx, 2, payload, 0);
}

/* @k10d cpucom_disp_send_cmd_0x1f @ 0x10464826
 * name: verified (ROM-verified: cls_105a7a9c, 2B cmd 0x1f, idx 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_disp_send_cmd_0x1f(CpucomDispChannel *self, void *reply_ctx, uint8_t sub_cmd, uint8_t val)
{
  uint8_t pair[2];

  pair[0] = sub_cmd;
  pair[1] = val;
  return cpucom_send_transaction(self, (int)reply_ctx, 1, &pair[0], 0);
}

/* @k10d cpucom_disp_send_cmd_0x2f @ 0x1046483e
 * name: verified (ROM-verified: cls_105a7a9c, variable sub-cmd 0x2f via len table 0x105a7a48, idx 3)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_disp_send_cmd_0x2f(CpucomDispChannel *self, void *reply_ctx, uint sub_cmd, void *payload)
{
  return cpucom_send_transaction(self, (int)reply_ctx, 3, payload, sub_cmd);
}

/* @k10d cpucom_disp_alloc_listener_slot @ 0x10464850
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, ch_idx < 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_disp_alloc_listener_slot(CpucomDispChannel *self, int ch_idx, uint32_t listener)
{
  int slot;

  if (ch_idx < 1) {
    for (slot = 0; slot < 4; slot++) {
      if (self->listeners[slot] == NULL) {
        self->listeners[slot] = (int *)(uintptr_t)listener;
        return 1;
      }
    }
  }
  return 0;
}

/* @k10d cpucom_disp_notify_listeners @ 0x10464884
 * name: verified (ROM-verified: cls_105a7a9c, 4 slots at +0x48, vtable[2], ch_idx < 1)
 * unit: 141_cpucom_transaction_manager
 * @end */
void cpucom_disp_notify_listeners(CpucomDispChannel *self, int ch_idx)
{
  int slot;

  if (ch_idx < 1) {
    for (slot = 0; slot < 4; slot++) {
      int *listener = self->listeners[slot];
      if (listener != NULL) {
        listener_notify_slot2(listener);
      }
    }
  }
}

/* @k10d cpucom_disp_dispatch_cmd_0x07 @ 0x10464908
 * name: verified (ROM-verified: cls_105a7a9c, matches unsolicited cmd 0x07 from 0x105a7a44, signals +0x34 bit 2)
 * unit: 141_cpucom_transaction_manager
 * @end */
char cpucom_disp_dispatch_cmd_0x07(CpucomDispChannel *self, char cmd_byte)
{
  char match = (cmd_byte == *(char *)(0x105a7a44/*ROM*/)) ? 0 : 1;

  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return match;
}

/* @k10d cpucom_send_transaction @ 0x1046494a
 * name: verified (ROM-verified: Display/Control channel TX builder for cmds 0x05/0x06/0x1f/0x2f)
 * unit: 141_cpucom_transaction_manager
 * @end */
uint32_t cpucom_send_transaction(CpucomDispChannel *self, int reply_ctx, int table_idx, void *payload, uint sub_cmd)
{
  bool acquired;
  void *tx_msg;
  uint32_t ret = 0;
  uint len;
  uint var_len;
  uint8_t *tx_buf;
  const uint8_t *src;
  uint j;

  acquired = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, (void *)reply_ctx);
  if (acquired) {
    tx_msg = self->tx_msg;
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(tx_msg), *(uint8_t *)(table_idx * 2 + 0x105a7a3c/*ROM*/));
    len = (uint)(byte)DAT_105a7a3d[table_idx * 2];
    if (len == 0xff) {
      var_len = *(uint *)(DAT_105a7a48/*ROM*/ + sub_cmd * 4) & 0xff;
      len = var_len + 1;
      cpucom_msg_set_byte(self, 0, sub_cmd & 0xff, 0xff);
      tx_buf = (uint8_t *)cpucom_get_tx_buf(self);
      src = (const uint8_t *)payload;
      for (j = 0; j < var_len; j++) {
        tx_buf[j + 1] = src[j];
      }
    } else {
      cpucom_msg_set_bytes(self, payload, (int)len);
    }
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(tx_msg), len);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(tx_msg), (void *)(uintptr_t)(cpucom_get_tx_buf(self)));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(tx_msg), (void *)reply_ctx);
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(tx_msg), 0x10a0001);
    ret = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((int *)(void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)tx_msg));
    async_listener_slot_detach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj);
  }
  return ret;
}
