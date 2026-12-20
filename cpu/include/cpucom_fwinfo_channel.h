/* ---------------------------------------------------------------------------
 * cpucom_fwinfo_channel.h — CpucomFwInfoChannel (cls_105a7b48, 0x48 B, 13 methods)
 *
 * Companion CPUCOM Command 0x04 Channel (5-byte ROM FW version/model info, RTOS evt 0x10b0001).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_FWINFO_CHANNEL_H
#define CPUCOM_FWINFO_CHANNEL_H

#include "cpucom_channel.h"

typedef struct CpucomFwInfoChannel {
  uint32_t vtable;                          /* +0x00: 0x105a7b48 */
  union {                                   /* +0x04..+0x17 */
    uint32_t reply_vtable;                  /*        0x105a7bd8 */
    uint8_t  reply_ctx[0x14];
  };
  void     *tx_msg;                         /* +0x18 */
  int       lock_obj[6];                    /* +0x1c..+0x33 */
  uint32_t  event_flg[5];                   /* +0x34..+0x47 */
} CpucomFwInfoChannel;

typedef char _fwinfo_ch_size_check[(sizeof(CpucomFwInfoChannel) == 0x48) ? 1 : -1];

CpucomFwInfoChannel *cpucom_fwinfo_channel_new(CpucomFwInfoChannel *self);
void                 cpucom_fwinfo_channel_delete(CpucomFwInfoChannel *self, uint flags);
uint32_t             cpucom_fwinfo_channel_init(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_get_byte0(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_get_byte1(CpucomFwInfoChannel *self);
uint                 cpucom_fwinfo_get_word0(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_get_byte2(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_get_byte3(CpucomFwInfoChannel *self);
uint                 cpucom_fwinfo_get_word1(CpucomFwInfoChannel *self);
uint                 cpucom_fwinfo_get_u32_0(CpucomFwInfoChannel *self);
uint                 cpucom_fwinfo_get_hi3_byte4(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_get_lo5_byte4(CpucomFwInfoChannel *self);
uint32_t             cpucom_fwinfo_channel_send(CpucomFwInfoChannel *self, void *reply_ctx);

#endif /* CPUCOM_FWINFO_CHANNEL_H */
