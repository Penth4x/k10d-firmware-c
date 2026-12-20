/* ---------------------------------------------------------------------------
 * cpucom_pkt_n.h — CpucomPktN (cls_105a6f84, 0x0c B, 21 methods)
 *
 * Companion CPUCOM Packet 'N' (8-byte status payload + 12 field-accessor helpers)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_N_H
#define CPUCOM_PKT_N_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktN {
  const vtbl_entry *vtable;          /* +0x00: cls_105a6f84 */
  uint8_t           data[8];      /* +0x04: packet payload (8 bytes) */
} CpucomPktN;

typedef char _cpucom_pkt_n_size_check[(sizeof(CpucomPktN) == 0x0c) ? 1 : -1];
typedef char _cpucom_pkt_n_off_data_check[(offsetof(CpucomPktN, data) == 0x04) ? 1 : -1];

CpucomPktN *cpucom_pkt_n_new(CpucomPktN *self);
void     cpucom_pkt_n_delete(CpucomPktN *self, uint flags);
uint     cpucom_pkt_n_get_field(CpucomPktN *self, uint32_t field_idx);
uint32_t cpucom_pkt_n_has_field(CpucomPktN *self, uint32_t field_idx);
uint32_t cpucom_pkt_n_get_byte0(CpucomPktN *self);
uint32_t cpucom_pkt_n_get_byte1(CpucomPktN *self);
uint16_t cpucom_pkt_n_get_word0(CpucomPktN *self);
uint32_t cpucom_pkt_n_get_byte2(CpucomPktN *self);
uint32_t cpucom_pkt_n_get_byte3(CpucomPktN *self);
uint16_t cpucom_pkt_n_get_word1(CpucomPktN *self);
uint32_t cpucom_pkt_n_get_u32_0(CpucomPktN *self);
uint16_t cpucom_pkt_n_get_word2(CpucomPktN *self);
uint8_t  cpucom_pkt_n_get_hi3_byte6(CpucomPktN *self);
uint8_t  cpucom_pkt_n_get_lo5_byte6(CpucomPktN *self);
uint8_t  cpucom_pkt_n_get_byte6(CpucomPktN *self);
uint8_t  cpucom_pkt_n_get_byte7(CpucomPktN *self);
void     cpucom_pkt_n_copy_out(CpucomPktN *self, void *dst);
uint8_t *cpucom_pkt_n_data_ptr(CpucomPktN *self);
uint8_t  cpucom_pkt_n_mask_byte(CpucomPktN *self, int offset, uint8_t mask);
bool     cpucom_pkt_n_test_bits(CpucomPktN *self, int offset, uint8_t mask);
void     cpucom_pkt_n_copy_in(CpucomPktN *self, const void *src);

#endif /* CPUCOM_PKT_N_H */
