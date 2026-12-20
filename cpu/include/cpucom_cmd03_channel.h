/* ---------------------------------------------------------------------------
 * cpucom_cmd03_channel.h — CpucomCmd03Channel (cls_105a7818, 0x58 B, 8 methods)
 *
 * Companion CPUCOM Command 0x03 Channel (7-byte shadow TX payload, RTOS evt 0x1080001).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CMD03_CHANNEL_H
#define CPUCOM_CMD03_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomCmd03Channel {
  uint32_t vtable;                          /* +0x00: 0x105a7818 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a78a8 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
  uint8_t   shadow_buf[7];                  /* +0x48..+0x4e */
  uint8_t   _pad_4f;                        /* +0x4f */
  uint32_t  sub_obj[2];                     /* +0x50..+0x57 (cls_105a2be0) */
} CpucomCmd03Channel;

typedef char _cmd03_ch_size_check[(sizeof(CpucomCmd03Channel) == 0x58) ? 1 : -1];
typedef char _cmd03_ch_off_shadow_check[(offsetof(CpucomCmd03Channel, shadow_buf) == 0x48) ? 1 : -1];
typedef char _cmd03_ch_off_sub_check[(offsetof(CpucomCmd03Channel, sub_obj) == 0x50) ? 1 : -1];

CpucomCmd03Channel *cpucom_cmd03_channel_new(CpucomCmd03Channel *self);
void                cpucom_cmd03_channel_delete(CpucomCmd03Channel *self, uint flags);
uint32_t            cpucom_cmd03_channel_init(CpucomCmd03Channel *self);
void                cpucom_cmd03_channel_set_field(CpucomCmd03Channel *self, int field_idx, uint val);
uint                cpucom_cmd03_channel_get_field(CpucomCmd03Channel *self, int field_idx);
uint32_t            cpucom_cmd03_channel_send(CpucomCmd03Channel *self, void *reply_ctx);
uint8_t             cpucom_cmd03_lo_byte(CpucomCmd03Channel *self, uint8_t val);
uint                cpucom_cmd03_hi_byte(CpucomCmd03Channel *self, int val);

#endif /* CPUCOM_CMD03_CHANNEL_H */
