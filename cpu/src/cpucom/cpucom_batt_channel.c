/* ---------------------------------------------------------------------------
 * cpucom_batt_channel.c — CpucomBattChannel (vtable 0x105a5cb4, Unit 130)
 *
 * 11 methods in ROM address order (0x1045ce6c..0x1045d28c).
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "cpucom_msg.h"
#include "cpucom_channel_base.h"
#include "cpucom_batt_info.h"
#include "cpucom_batt_channel.h"
#include "async_listener_slot.h"

/* @k10d cpucom_batt_copy_hook_noop @ 0x1045ce6c
 * CpucomBattChannel: bare-ret hook invoked before copying cached CpucomBattInfo.
 * @end */
uint32_t cpucom_batt_copy_hook_noop(uint32_t dst_pkt, uint32_t src_pkt)
{
  (void)src_pkt;
  return dst_pkt;
}

/* @k10d cpucom_batt_channel_new @ 0x1045ce6e
 * CpucomBattChannel: constructor (0x6c bytes, vtable 0x105a5cb4 / reply 0x105a5d44).
 * @end */
CpucomBattChannel *cpucom_batt_channel_new(CpucomBattChannel *self)
{
  if ((self != (CpucomBattChannel *)0x0) ||
      (self = (CpucomBattChannel *)heap_alloc((void *)0x6c), self != (CpucomBattChannel *)0x0)) {
    cpucom_ch_base_new((CpucomChannelBase *)(uintptr_t)((uint32_t *)(void *)self), 6, 1);
    self->vtable = 0x105a5cb4/*ROM*/;
    self->reply_vtable = 0x105a5d44/*ROM*/;
    cpucom_batt_info_new(&self->cached_info);
    rtos_mutex_new((RtosMutex *)(void *)(uintptr_t)((cls_105a2be0 *)(void *)self->data_lock));
    self->listeners[0] = (int *)0x0;
    self->listeners[1] = (int *)0x0;
    self->listeners[2] = (int *)0x0;
    self->listeners[3] = (int *)0x0;
  }
  return self;
}

/* @k10d cpucom_batt_channel_delete @ 0x1045ced6
 * CpucomBattChannel: deleting destructor (vtable 0x105a5cb4).
 * @end */
void cpucom_batt_channel_delete(CpucomBattChannel *self, uint flags)
{
  if (self != (CpucomBattChannel *)0x0) {
    self->vtable = 0x105a5cb4/*ROM*/;
    self->reply_vtable = 0x105a5d44/*ROM*/;
    rtos_mutex_delete((RtosMutex *)(void *)(uintptr_t)((void *)self->data_lock), 2);
    cpucom_batt_info_delete(&self->cached_info, 2);
    cpucom_ch_base_delete((CpucomChannelBase *)(uintptr_t)((cls_105a7bf0 *)(void *)self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d cpucom_batt_channel_register_cmds @ 0x1045cf2c
 * CpucomBattChannel: vtable[2] registers companion CPUCOM commands 'E' (0x45) and 'P' (0x50).
 * @end */
void cpucom_batt_channel_register_cmds(CpucomBattChannel *self)
{
  cpucom_ch_base_init((CpucomChannelBase *)(uintptr_t)((void *)self));
  rtos_mutex_create_auto((RtosMutex *)(void *)(uintptr_t)((char *)self->data_lock), 1, 0x1f);
  cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)((void *)self), (uint)bRam105a5c60);
  cpucom_ch_base_register_cmd((CpucomChannelBase *)(uintptr_t)((void *)self), (uint)bRam105a5c62);
}

/* @k10d cpucom_batt_get_info @ 0x1045cf74
 * CpucomBattChannel: copy 6-byte cached CpucomBattInfo payload to dst_pkt under data_lock.
 * @end */
void cpucom_batt_get_info(CpucomBattChannel *self, void *dst_pkt)
{
  int idx;

  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  cpucom_batt_copy_hook_noop((uint32_t)(uintptr_t)dst_pkt, (uint32_t)(uintptr_t)&self->cached_info);
  for (idx = 5; idx >= 0; idx--) {
    *((uint8_t *)dst_pkt + idx + 4) = self->cached_info.data[idx];
  }
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}

/* @k10d cpucom_batt_alloc_listener_slot @ 0x1045cfb2
 * CpucomBattChannel: allocate first free listener slot (0..3) at +0x5c.
 * @end */
uint32_t cpucom_batt_alloc_listener_slot(CpucomBattChannel *self, uint32_t listener)
{
  int slot;

  for (slot = 0; slot < 4; slot++) {
    if (self->listeners[slot] == (int *)0x0) {
      self->listeners[slot] = (int *)(uintptr_t)listener;
      return 1;
    }
  }
  return 0;
}

/* @k10d cpucom_batt_send_cmd @ 0x1045cfdc
 * CpucomBattChannel: send a battery/power CPUCOM request via ROM table 0x105a5c5c and wait on event_flg.
 * @end */
uint32_t cpucom_batt_send_cmd(CpucomBattChannel *self, void *req_ctx, int cmd_sel, uint8_t payload_byte)
{
  bool locked;
  void *tx_buf;
  int tbl_off;
  int sent;
  uint32_t ok;

  ok = 0;
  locked = async_listener_slot_attach((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, req_ctx);
  if (locked) {
    ok = 1;
    cpucom_msg_set_byte((void *)self, 0, payload_byte, 0xff);
    tbl_off = (int)((uint)(cmd_sel != 0) * 2);
    cpucom_msg_set_cmd((CpucomMsg *)(uintptr_t)(self->tx_msg), DAT_105a5c5c[tbl_off]);
    cpucom_msg_set_data_len((CpucomMsg *)(uintptr_t)(self->tx_msg), (uint)(byte)DAT_105a5c5d[tbl_off]);
    tx_buf = cpucom_get_tx_buf((void *)self);
    cpucom_msg_set_data_ptr((CpucomMsg *)(uintptr_t)(self->tx_msg), (void *)(uintptr_t)(tx_buf));
    cpucom_msg_set_reply_ctx((CpucomMsg *)(uintptr_t)(self->tx_msg), (void *)self->reply_ctx);
    cpucom_msg_set_event_id((CpucomMsg *)(uintptr_t)(self->tx_msg), 0x1020001);
    rtos_event_flag_clear((RtosEventFlag *)(void *)(self->event_flg), 1);
    sent = cpucom_ch_base_submit_msg((CpucomChannelBase *)(uintptr_t)((void *)self), (CpucomMsg *)(uintptr_t)((uint32_t)(uintptr_t)self->tx_msg));
    if (sent == 0) {
      async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, 0x1020001, 0);
      async_listener_slot_dispatch_and_release((AsyncListenerSlot *)(AsyncListenerSlot *)self->lock_obj, 0x01020002, 0);
    }
    else {
      rtos_event_flag_wait_and((RtosEventFlag *)(void *)(self->event_flg), 1, (uint32_t *)(void *)((void *)0x0), _DAT_105a2af0/*ROM*/);
      async_listener_slot_notify((AsyncListenerSlot *)self->lock_obj, 0x1020001, 1);
      ok = 1;
    }
  }
  return ok;
}

/* @k10d cpucom_batt_signal_tx_done @ 0x1045d114
 * CpucomBattChannel: signal event_flg bit 0x1 on TX completion.
 * @end */
uint32_t cpucom_batt_signal_tx_done(CpucomBattChannel *self)
{
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x1);
  return 0;
}

/* @k10d cpucom_batt_dispatch_cmd_letter @ 0x1045d12c
 * CpucomBattChannel: match incoming command byte against 'E'/'P' (0x105a5c60), update cached
 * CpucomBattInfo, signal lock_obj with 0x01020002, and set event_flg bit 0x2.
 * @end */
char cpucom_batt_dispatch_cmd_letter(CpucomBattChannel *self, char cmd_letter)
{
  int idx;
  char matched;
  uint32_t rx_buf;

  matched = 2;
  for (idx = 0; idx < 2; idx++) {
    if (cmd_letter == *(const char *)(idx * 2 + 0x105a5c60/*ROM*/)) {
      matched = (char)idx;
      break;
    }
  }
  if ((matched == 0) || (matched == 1)) {
    rx_buf = (uint32_t)(uintptr_t)cpucom_ch_base_get_rx_buf((CpucomChannelBase *)(uintptr_t)((int)(uintptr_t)self));
    cpucom_batt_update_cached_info(self, (const void *)(uintptr_t)rx_buf);
    async_listener_slot_dispatch_and_release((AsyncListenerSlot *)self->lock_obj, 0x01020002, 0);
  }
  rtos_event_flag_set((RtosEventFlag *)(void *)(self->event_flg), 0x2);
  return matched;
}

/* @k10d cpucom_batt_notify_listeners @ 0x1045d19a
 * CpucomBattChannel: notify active battery listeners (slots 0..3) with event 0x90001.
 * Note: slot 0 vtable[2] preserves stock 2-arg arity; slots 1..3 use 0-arg listener_is_active.
 * @end */
void cpucom_batt_notify_listeners(CpucomBattChannel *self, uint32_t evt_arg1, uint32_t evt_arg2)
{
  int *listener;
  int slot;

  listener = self->listeners[0];
  if (listener != (int *)0x0) {
    const vtbl_entry *vt = *(const vtbl_entry *const *)listener;
    if (vt[2].fn((uint8_t *)listener + vt[2].adj, evt_arg1, evt_arg2) != 0) {
      listener_on_event(self->listeners[0], 0x90001, evt_arg2);
    }
  }
  for (slot = 1; slot < 4; slot++) {
    listener = self->listeners[slot];
    if ((listener != (int *)0x0) && listener_is_active(listener)) {
      listener_on_event(self->listeners[slot], 0x90001, evt_arg2);
    }
  }
}

/* @k10d cpucom_batt_update_cached_info @ 0x1045d28c
 * CpucomBattChannel: copy 6-byte companion RX payload into cached_info under data_lock.
 * @end */
void cpucom_batt_update_cached_info(CpucomBattChannel *self, const void *rx_buf)
{
  rtos_mutex_lock((RtosMutex *)(void *)self->data_lock);
  cpucom_batt_info_copy_in(&self->cached_info, rx_buf);
  rtos_mutex_unlock((RtosMutex *)(void *)self->data_lock);
}
