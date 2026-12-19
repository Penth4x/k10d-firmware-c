/* ---------------------------------------------------------------------------
 * cpucom_pkt_m.h — CpucomPktM (DAT_105a6bdc, 0x24 B, 9 methods)
 *
 * Companion CPUCOM Packet 'M' (32-byte payload: 16 x 16-bit big-endian channels, table 0x105a60c4)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_M_H
#define CPUCOM_PKT_M_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktM {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6bdc */
  uint8_t           data[32];      /* +0x04: packet payload (32 bytes) */
} CpucomPktM;

typedef char _cpucom_pkt_m_size_check[(sizeof(CpucomPktM) == 0x24) ? 1 : -1];
typedef char _cpucom_pkt_m_off_data_check[(offsetof(CpucomPktM, data) == 0x04) ? 1 : -1];

CpucomPktM *cpucom_pkt_m_new(CpucomPktM *self);
void     cpucom_pkt_m_delete(CpucomPktM *self, uint flags);
uint     cpucom_pkt_m_get_field(CpucomPktM *self, int field_idx);
uint32_t cpucom_pkt_m_has_field(CpucomPktM *self, int field_idx);
void     cpucom_pkt_m_copy_out(CpucomPktM *self, void *dst);
uint8_t *cpucom_pkt_m_data_ptr(CpucomPktM *self);
uint8_t  cpucom_pkt_m_mask_byte(CpucomPktM *self, int offset, uint8_t mask);
bool     cpucom_pkt_m_test_bits(CpucomPktM *self, int offset, uint8_t mask);
void     cpucom_pkt_m_copy_in(CpucomPktM *self, const void *src);

#endif /* CPUCOM_PKT_M_H */
