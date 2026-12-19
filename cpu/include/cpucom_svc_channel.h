/* ---------------------------------------------------------------------------
 * cpucom_svc_channel.h — CpucomSvcChannel class (vtable 0x105a7320, Unit 138, 20 methods)
 *
 * CPUCOM Service/Memory/EEPROM (0x60..0x68) & Control Command (0x77..0x7e) Channel.
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_SVC_CHANNEL_H
#define CPUCOM_SVC_CHANNEL_H

#include "cpucom_channel.h"

/* CpucomSvcChannel (cls_105a7320 / ctrl channel, Unit 138) — sizeof == 0x94 */
typedef struct CpucomSvcChannel {
  uint32_t vtable;                          /* +0x00 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[7];                   /* +0x34..+0x4f */
  uint8_t   busy_flag;                      /* +0x50 */
  uint8_t   flag;                           /* +0x51 */
  uint8_t   _pad_52[2];                     /* +0x52..+0x53 */
  int      *listeners[4][4];                /* +0x54..+0x93 */
} CpucomSvcChannel;

typedef char _svc_ch_size_check[(sizeof(CpucomSvcChannel) == 0x94) ? 1 : -1];
typedef char _svc_ch_off_vtable_check[(offsetof(CpucomSvcChannel, vtable) == 0x00) ? 1 : -1];
typedef char _svc_ch_off_reply_vtable_check[(offsetof(CpucomSvcChannel, reply_vtable) == 0x04) ? 1 : -1];
typedef char _svc_ch_off_tx_msg_check[(offsetof(CpucomSvcChannel, tx_msg) == 0x18) ? 1 : -1];
typedef char _svc_ch_off_lock_obj_check[(offsetof(CpucomSvcChannel, lock_obj) == 0x1c) ? 1 : -1];
typedef char _svc_ch_off_event_flg_check[(offsetof(CpucomSvcChannel, event_flg) == 0x34) ? 1 : -1];
typedef char _svc_ch_off_busy_flag_check[(offsetof(CpucomSvcChannel, busy_flag) == 0x50) ? 1 : -1];
typedef char _svc_ch_off_flag_check[(offsetof(CpucomSvcChannel, flag) == 0x51) ? 1 : -1];
typedef char _svc_ch_off_listeners_check[(offsetof(CpucomSvcChannel, listeners) == 0x54) ? 1 : -1];

uint32_t          cpucom_ctrl_cmd_0x77(CpucomSvcChannel *self, void *reply_ctx);
uint8_t           cpucom_ctrl_cmd_0x78_set_busy(CpucomSvcChannel *self, void *reply_ctx);
uint8_t           cpucom_ctrl_get_busy_flag(CpucomSvcChannel *self);
uint8_t           cpucom_ctrl_cmd_0x79_set_flag(CpucomSvcChannel *self, void *reply_ctx);
uint8_t           cpucom_ctrl_cmd_0x7a_set_flag(CpucomSvcChannel *self, void *reply_ctx);
uint8_t           cpucom_ctrl_get_flag(CpucomSvcChannel *self);
uint32_t          cpucom_ctrl_cmd_0x7b(CpucomSvcChannel *self, void *reply_ctx);
uint32_t          cpucom_ctrl_cmd_0x7c(CpucomSvcChannel *self, void *reply_ctx, int enable);
uint32_t          cpucom_ctrl_cmd_0x7d(CpucomSvcChannel *self, void *reply_ctx, int enable);
int               cpucom_ctrl_cmd_0x7e(CpucomSvcChannel *self, void *reply_ctx, int enable);
uint32_t          cpucom_listener_alloc_slot(CpucomSvcChannel *self, int ch_idx, uint32_t listener);
uint32_t          cpucom_signal_event_bit0(CpucomSvcChannel *self);
char              cpucom_dispatch_cmd_byte(CpucomSvcChannel *self, char cmd_byte);
void              cpucom_notify_listeners(CpucomSvcChannel *self, int ch_idx, uint32_t arg);
CpucomSvcChannel *cpucom_svc_channel_new(CpucomSvcChannel *self);
void              cpucom_svc_channel_delete(CpucomSvcChannel *self, uint flags);
void              cpucom_svc_register_cmds(CpucomSvcChannel *self);
int               cpucom_svc_read_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req);
int               cpucom_svc_write_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req);
int               cpucom_svc_read_eeprom_chunk(CpucomSvcChannel *self, void *reply_ctx, uint *req, int is_lens);

#endif /* CPUCOM_SVC_CHANNEL_H */
