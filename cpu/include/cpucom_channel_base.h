/* ---------------------------------------------------------------------------
 * cpucom_channel_base.h — CpucomChannelBase (cls_105a7bf0, 0x48 B, 28 methods)
 *
 * Common base class inherited by all 10 Companion CPUCOM channels (Unit 142).
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_CHANNEL_BASE_H
#define CPUCOM_CHANNEL_BASE_H

#include "cpucom_registry.h"

typedef struct CpucomChannelBase {
  uint32_t        vtable;          /* +0x00: 0x105a7bf0 */
  uint32_t        reply_vtable;    /* +0x04: 0x105a7c80 */
  uint8_t        *rx_buf;          /* +0x08: RX buffer (heap_alloc_2) */
  uint32_t        rx_size;         /* +0x0c: RX buffer size */
  uint8_t        *tx_buf;          /* +0x10: TX buffer (heap_alloc_2) */
  uint32_t        tx_size;         /* +0x14: TX buffer size */
  CpucomMsg      *tx_msg;          /* +0x18: owned TX CpucomMsg */
  int             lock_obj[6];     /* +0x1c..+0x33: cls_1059e288 */
  uint32_t        event_flg[2];    /* +0x34..+0x3b: cls_105a2af8 */
  uint32_t       *rx_mutex;        /* +0x3c: cls_105a2be0 */
  uint32_t       *tx_mutex;        /* +0x40: cls_105a2be0 */
  CpucomRegistry *registry;        /* +0x44: CpucomRegistry singleton */
} CpucomChannelBase;

typedef char _ch_base_size_check[(sizeof(CpucomChannelBase) == 0x48) ? 1 : -1];
typedef char _ch_base_off_rx_check[(offsetof(CpucomChannelBase, rx_buf) == 0x08) ? 1 : -1];
typedef char _ch_base_off_tx_check[(offsetof(CpucomChannelBase, tx_buf) == 0x10) ? 1 : -1];
typedef char _ch_base_off_msg_check[(offsetof(CpucomChannelBase, tx_msg) == 0x18) ? 1 : -1];
typedef char _ch_base_off_flg_check[(offsetof(CpucomChannelBase, event_flg) == 0x34) ? 1 : -1];
typedef char _ch_base_off_rxm_check[(offsetof(CpucomChannelBase, rx_mutex) == 0x3c) ? 1 : -1];
typedef char _ch_base_off_txm_check[(offsetof(CpucomChannelBase, tx_mutex) == 0x40) ? 1 : -1];
typedef char _ch_base_off_reg_check[(offsetof(CpucomChannelBase, registry) == 0x44) ? 1 : -1];

uint32_t           cpucom_ch_base_init(CpucomChannelBase *self);
uint32_t           cpucom_ch_base_stub_true(void);
void               cpucom_ch_base_release_tx_msg(CpucomChannelBase *self);
void               cpucom_ch_base_notify_slot15(CpucomChannelBase *self);
void               cpucom_ch_base_rx_copy_out(CpucomChannelBase *self, void *dst, int len);
uint8_t            cpucom_ch_base_rx_mask_byte(CpucomChannelBase *self, int offset, uint8_t mask);
uint32_t           cpucom_ch_base_rx_test_bits(CpucomChannelBase *self, int offset, uint8_t mask);
void               cpucom_ch_base_tx_write_bits(CpucomChannelBase *self, int offset, uint8_t val, uint8_t mask);
void               cpucom_ch_base_tx_copy_in(CpucomChannelBase *self, const void *src, int len);
uint8_t            cpucom_ch_base_tx_mask_byte(CpucomChannelBase *self, int offset, uint8_t mask);
uint32_t           cpucom_ch_base_tx_test_bits(CpucomChannelBase *self, int offset, uint8_t mask);
uint8_t           *cpucom_ch_base_get_tx_buf(CpucomChannelBase *self);
uint32_t           cpucom_ch_base_on_rx_msg(CpucomChannelBase *self, CpucomMsg *msg);
CpucomChannelBase *cpucom_ch_base_new(CpucomChannelBase *self, uint32_t rx_size, uint32_t tx_size);
void               cpucom_ch_base_delete(CpucomChannelBase *self, uint flags);
uint8_t           *cpucom_ch_base_get_rx_buf(CpucomChannelBase *self);
uint32_t           cpucom_ch_base_register_cmd(CpucomChannelBase *self, int cmd_byte);
uint32_t           cpucom_ch_base_submit_msg(CpucomChannelBase *self, CpucomMsg *msg);
uint32_t           cpucom_ch_base_stub_zero_a(void);
uint32_t           cpucom_ch_base_stub_zero_b(void);
uint32_t           cpucom_ch_base_noop_stub(uint32_t arg);
ushort             cpucom_ch_base_pack_u16(CpucomChannelBase *self, ushort lo, short hi);
uint               cpucom_ch_base_pack_u32_words(CpucomChannelBase *self, uint lo, int hi);
uint               cpucom_ch_base_pack_u32_bytes(CpucomChannelBase *self, uint b0, int b1, int b2, uint8_t b3);
void               cpucom_ch_base_lock_rx(CpucomChannelBase *self);
void               cpucom_ch_base_unlock_rx(CpucomChannelBase *self);
void               cpucom_ch_base_lock_tx(CpucomChannelBase *self);
void               cpucom_ch_base_unlock_tx(CpucomChannelBase *self);

#endif /* CPUCOM_CHANNEL_BASE_H */
