/* ---------------------------------------------------------------------------
 * cpucom_ctrl_channel.h — CpucomCtrlChannel (cls_105a7230, 0xe4 B, 25 methods)
 *
 * Companion CPUCOM Control Command Channel (commands 0x70..0x7f, 9x4 listeners).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CTRL_CHANNEL_H
#define CPUCOM_CTRL_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomCtrlChannel {
  uint32_t vtable;                          /* +0x00: 0x105a7230 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a72c0 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
  uint32_t  sub_obj[2];                     /* +0x48..+0x4f (cls_105a2be0) */
  uint8_t   busy_flag;                      /* +0x50 */
  uint8_t   flag;                           /* +0x51 */
  uint8_t   _pad_52[2];                     /* +0x52..+0x53 */
  int      *listeners[9][4];                /* +0x54..+0xe3 (9 cmds x 4 slots) */
} CpucomCtrlChannel;

typedef char _ctrl_ch_size_check[(sizeof(CpucomCtrlChannel) == 0xe4) ? 1 : -1];
typedef char _ctrl_ch_off_event_flg_check[(offsetof(CpucomCtrlChannel, event_flg) == 0x34) ? 1 : -1];
typedef char _ctrl_ch_off_sub_obj_check[(offsetof(CpucomCtrlChannel, sub_obj) == 0x48) ? 1 : -1];
typedef char _ctrl_ch_off_busy_flag_check[(offsetof(CpucomCtrlChannel, busy_flag) == 0x50) ? 1 : -1];
typedef char _ctrl_ch_off_flag_check[(offsetof(CpucomCtrlChannel, flag) == 0x51) ? 1 : -1];
typedef char _ctrl_ch_off_listeners_check[(offsetof(CpucomCtrlChannel, listeners) == 0x54) ? 1 : -1];

CpucomCtrlChannel *cpucom_ctrl_channel_new(CpucomCtrlChannel *self);
void               cpucom_ctrl_channel_delete(CpucomCtrlChannel *self, uint flags);
void               cpucom_ctrl_register_cmds(CpucomCtrlChannel *self);
uint32_t           cpucom_ctrl_cmd_0x70(CpucomCtrlChannel *self, void *reply_ctx, uint32_t payload_ptr);
uint32_t           cpucom_ctrl_cmd_0x71(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x72(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x73(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x74(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x75(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x76(CpucomCtrlChannel *self, void *reply_ctx);
int                cpucom_ctrl_cmd_0x7f(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x77(CpucomCtrlChannel *self, void *reply_ctx);
uint8_t            cpucom_ctrl_cmd_0x78_set_busy(CpucomCtrlChannel *self, void *reply_ctx);
uint8_t            cpucom_ctrl_get_busy_flag(CpucomCtrlChannel *self);
uint8_t            cpucom_ctrl_cmd_0x79_set_flag(CpucomCtrlChannel *self, void *reply_ctx);
uint8_t            cpucom_ctrl_cmd_0x7a_set_flag(CpucomCtrlChannel *self, void *reply_ctx);
uint8_t            cpucom_ctrl_get_flag(CpucomCtrlChannel *self);
uint32_t           cpucom_ctrl_cmd_0x7b(CpucomCtrlChannel *self, void *reply_ctx);
uint32_t           cpucom_ctrl_cmd_0x7c(CpucomCtrlChannel *self, void *reply_ctx, int enable);
uint32_t           cpucom_ctrl_cmd_0x7d(CpucomCtrlChannel *self, void *reply_ctx, int enable);
int                cpucom_ctrl_cmd_0x7e(CpucomCtrlChannel *self, void *reply_ctx, int enable);
uint32_t           cpucom_listener_alloc_slot(CpucomCtrlChannel *self, int ch_idx, uint32_t listener);
uint32_t           cpucom_signal_event_bit0(CpucomCtrlChannel *self);
char               cpucom_dispatch_cmd_byte(CpucomCtrlChannel *self, char cmd_byte);
void               cpucom_notify_listeners(CpucomCtrlChannel *self, int ch_idx, uint32_t arg);

#endif /* CPUCOM_CTRL_CHANNEL_H */
