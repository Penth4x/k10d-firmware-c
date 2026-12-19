/* ---------------------------------------------------------------------------
 * cpucom_disp_channel.h — CpucomDispChannel class (vtable 0x105a7a9c, 0x58 bytes, 11 methods)
 *
 * CPUCOM Display/Control Channel (Cmds 0x05/0x06/0x1f/0x2f + unsolicited 0x07, Unit 141).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_DISP_CHANNEL_H
#define CPUCOM_DISP_CHANNEL_H

#include "cpucom_channel.h"

/* CpucomDispChannel (cls_105a7a9c, Unit 141) — sizeof == 0x58 */
typedef struct CpucomDispChannel {
  uint32_t vtable;                          /* +0x00 */
  uint32_t sub_vtable;                      /* +0x04 */
  uint8_t  _pad_08[0x10];                   /* +0x08..+0x17 */
  void    *tx_msg;                          /* +0x18 */
  int      lock_obj[6];                     /* +0x1c..+0x33 */
  uint32_t event_flg[5];                    /* +0x34..+0x47 */
  int     *listeners[4];                    /* +0x48..+0x57 */
} CpucomDispChannel;

typedef char _disp_ch_size_check[(sizeof(CpucomDispChannel) == 0x58) ? 1 : -1];
typedef char _disp_ch_off_vtable_check[(offsetof(CpucomDispChannel, vtable) == 0x00) ? 1 : -1];
typedef char _disp_ch_off_sub_vtable_check[(offsetof(CpucomDispChannel, sub_vtable) == 0x04) ? 1 : -1];
typedef char _disp_ch_off_tx_msg_check[(offsetof(CpucomDispChannel, tx_msg) == 0x18) ? 1 : -1];
typedef char _disp_ch_off_lock_obj_check[(offsetof(CpucomDispChannel, lock_obj) == 0x1c) ? 1 : -1];
typedef char _disp_ch_off_event_flg_check[(offsetof(CpucomDispChannel, event_flg) == 0x34) ? 1 : -1];
typedef char _disp_ch_off_listeners_check[(offsetof(CpucomDispChannel, listeners) == 0x48) ? 1 : -1];

CpucomDispChannel *cpucom_disp_channel_new(CpucomDispChannel *self);
void               cpucom_disp_channel_delete(CpucomDispChannel *self, uint flags);
void               cpucom_register_cmd_slot(CpucomDispChannel *self);
uint32_t           cpucom_disp_send_cmd_0x05(CpucomDispChannel *self, void *reply_ctx, void *payload);
uint32_t           cpucom_disp_send_cmd_0x06(CpucomDispChannel *self, void *reply_ctx, void *payload);
uint32_t           cpucom_disp_send_cmd_0x1f(CpucomDispChannel *self, void *reply_ctx, uint8_t sub_cmd, uint8_t val);
uint32_t           cpucom_disp_send_cmd_0x2f(CpucomDispChannel *self, void *reply_ctx, uint sub_cmd, void *payload);
uint32_t           cpucom_disp_alloc_listener_slot(CpucomDispChannel *self, int ch_idx, uint32_t listener);
void               cpucom_disp_notify_listeners(CpucomDispChannel *self, int ch_idx);
char               cpucom_disp_dispatch_cmd_0x07(CpucomDispChannel *self, char cmd_byte);
uint32_t           cpucom_send_transaction(CpucomDispChannel *self, int reply_ctx, int table_idx, void *payload, uint sub_cmd);

#endif /* CPUCOM_DISP_CHANNEL_H */
