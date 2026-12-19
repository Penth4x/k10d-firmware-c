/* ---------------------------------------------------------------------------
 * cpucom_batt_channel.h — CpucomBattChannel (vtable 0x105a5cb4, Unit 130)
 *
 * Companion-to-Main CPUCOM battery/power channel (0x6c bytes, channel +0x24 of
 * CpucomChannelMgr). Handles companion packets 'E' (0x45, 6B) and 'P' (0x50, 6B),
 * caches CpucomBattInfo under data_lock (+0x54), and notifies up to 4 listeners
 * with event 0x90001.
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_BATT_CHANNEL_H
#define CPUCOM_BATT_CHANNEL_H

#include "cpucom_channel.h"
#include "cpucom_batt_info.h"

typedef struct CpucomBattChannel {
  uint32_t       vtable;          /* +0x00: 0x105a5cb4 */
  union {                         /* +0x04..+0x17 */
    uint32_t     reply_vtable;    /*        0x105a5d44 */
    uint8_t      reply_ctx[0x14];
  };
  void          *tx_msg;          /* +0x18 */
  int            lock_obj[6];     /* +0x1c..+0x33 */
  uint32_t       event_flg[5];    /* +0x34..+0x47 */
  CpucomBattInfo cached_info;     /* +0x48..+0x53 */
  uint32_t       data_lock[2];    /* +0x54..+0x5b: cls_105a2be0 mutex */
  int           *listeners[4];    /* +0x5c..+0x6b */
} CpucomBattChannel;

_Static_assert(sizeof(CpucomBattChannel) == 0x6c, "CpucomBattChannel sizeof");
_Static_assert(offsetof(CpucomBattChannel, vtable) == 0x00, "vtable offset");
_Static_assert(offsetof(CpucomBattChannel, tx_msg) == 0x18, "tx_msg offset");
_Static_assert(offsetof(CpucomBattChannel, lock_obj) == 0x1c, "lock_obj offset");
_Static_assert(offsetof(CpucomBattChannel, event_flg) == 0x34, "event_flg offset");
_Static_assert(offsetof(CpucomBattChannel, cached_info) == 0x48, "cached_info offset");
_Static_assert(offsetof(CpucomBattChannel, data_lock) == 0x54, "data_lock offset");
_Static_assert(offsetof(CpucomBattChannel, listeners) == 0x5c, "listeners offset");

/* Methods (in ROM address order, 11 methods in Unit 130) */
uint32_t           cpucom_batt_copy_hook_noop(uint32_t dst_pkt, uint32_t src_pkt);
CpucomBattChannel *cpucom_batt_channel_new(CpucomBattChannel *self);
void               cpucom_batt_channel_delete(CpucomBattChannel *self, uint flags);
void               cpucom_batt_channel_register_cmds(CpucomBattChannel *self);
void               cpucom_batt_get_info(CpucomBattChannel *self, void *dst_pkt);
uint32_t           cpucom_batt_alloc_listener_slot(CpucomBattChannel *self, uint32_t listener);
uint32_t           cpucom_batt_send_cmd(CpucomBattChannel *self, void *req_ctx, int cmd_sel, uint8_t payload_byte);
uint32_t           cpucom_batt_signal_tx_done(CpucomBattChannel *self);
char               cpucom_batt_dispatch_cmd_letter(CpucomBattChannel *self, char cmd_letter);
void               cpucom_batt_notify_listeners(CpucomBattChannel *self, uint32_t evt_arg1, uint32_t evt_arg2);
void               cpucom_batt_update_cached_info(CpucomBattChannel *self, const void *rx_buf);

#endif /* CPUCOM_BATT_CHANNEL_H */
