/* ---------------------------------------------------------------------------
 * cpucom_cmd02_channel.h — CpucomCmd02Channel (cls_105a776c, 0x4c B, 3 methods)
 *
 * Companion CPUCOM Command 0x02 Channel (2-byte shadow TX payload, RTOS evt 0x1070001).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CMD02_CHANNEL_H
#define CPUCOM_CMD02_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomCmd02Channel {
  uint32_t vtable;                          /* +0x00: 0x105a776c */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a77fc */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
  uint8_t   shadow_buf[2];                  /* +0x48..+0x49 */
  uint8_t   _pad_4a[2];                     /* +0x4a..+0x4b */
} CpucomCmd02Channel;

typedef char _cmd02_ch_size_check[(sizeof(CpucomCmd02Channel) == 0x4c) ? 1 : -1];
typedef char _cmd02_ch_off_shadow_check[(offsetof(CpucomCmd02Channel, shadow_buf) == 0x48) ? 1 : -1];

CpucomCmd02Channel *cpucom_cmd02_channel_new(CpucomCmd02Channel *self);
void                cpucom_cmd02_channel_delete(CpucomCmd02Channel *self, uint flags);
uint32_t            cpucom_cmd02_channel_send(CpucomCmd02Channel *self, void *reply_ctx);

#endif /* CPUCOM_CMD02_CHANNEL_H */
