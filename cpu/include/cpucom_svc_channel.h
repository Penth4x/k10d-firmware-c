/* ---------------------------------------------------------------------------
 * cpucom_svc_channel.h — CpucomSvcChannel (cls_105a7320, 0x48 B, 12 methods)
 *
 * Companion CPUCOM Service/Memory/EEPROM Channel (commands 0x60..0x68).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_SVC_CHANNEL_H
#define CPUCOM_SVC_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomSvcChannel {
  uint32_t vtable;                          /* +0x00: 0x105a7320 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a73b0 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
} CpucomSvcChannel;

typedef char _svc_ch_size_check[(sizeof(CpucomSvcChannel) == 0x48) ? 1 : -1];
typedef char _svc_ch_off_vtable_check[(offsetof(CpucomSvcChannel, vtable) == 0x00) ? 1 : -1];
typedef char _svc_ch_off_reply_vtable_check[(offsetof(CpucomSvcChannel, reply_vtable) == 0x04) ? 1 : -1];
typedef char _svc_ch_off_tx_msg_check[(offsetof(CpucomSvcChannel, tx_msg) == 0x18) ? 1 : -1];
typedef char _svc_ch_off_lock_obj_check[(offsetof(CpucomSvcChannel, lock_obj) == 0x1c) ? 1 : -1];
typedef char _svc_ch_off_event_flg_check[(offsetof(CpucomSvcChannel, event_flg) == 0x34) ? 1 : -1];

CpucomSvcChannel *cpucom_svc_channel_new(CpucomSvcChannel *self);
void              cpucom_svc_channel_delete(CpucomSvcChannel *self, uint flags);
void              cpucom_svc_register_cmds(CpucomSvcChannel *self);
int               cpucom_svc_read_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req);
int               cpucom_svc_write_companion_chunk(CpucomSvcChannel *self, void *reply_ctx, int *req);
int               cpucom_svc_read_eeprom_chunk(CpucomSvcChannel *self, void *reply_ctx, uint *req, int is_lens);
int               cpucom_svc_write_eeprom_chunk(CpucomSvcChannel *self, void *reply_ctx, uint *req, int is_lens);
int               cpucom_svc_cmd_0x64(CpucomSvcChannel *self, void *reply_ctx);
int               cpucom_svc_cmd_0x65(CpucomSvcChannel *self, void *reply_ctx);
int               cpucom_svc_cmd_0x66(CpucomSvcChannel *self, void *reply_ctx);
uint32_t          cpucom_svc_signal_event_bit0(CpucomSvcChannel *self);
uint32_t          cpucom_svc_signal_event_bit1(CpucomSvcChannel *self);

#endif /* CPUCOM_SVC_CHANNEL_H */
