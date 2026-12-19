/* ---------------------------------------------------------------------------
 * cpucom_status_at_pkt.h — CpucomStatusAtPkt (DAT_105a6eac, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet '@' (4-byte status flags / 32-bit word, table DAT_105a6638)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_STATUS_AT_PKT_H
#define CPUCOM_STATUS_AT_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomStatusAtPkt {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6eac */
  uint8_t           data[4];      /* +0x04: packet payload (4 bytes) */
} CpucomStatusAtPkt;

typedef char _cpucom_status_at_pkt_size_check[(sizeof(CpucomStatusAtPkt) == 0x08) ? 1 : -1];
typedef char _cpucom_status_at_pkt_off_data_check[(offsetof(CpucomStatusAtPkt, data) == 0x04) ? 1 : -1];

CpucomStatusAtPkt *cpucom_status_at_pkt_new(CpucomStatusAtPkt *self);
void     cpucom_status_at_pkt_delete(CpucomStatusAtPkt *self, uint flags);
int      cpucom_status_at_pkt_get_field(CpucomStatusAtPkt *self, int field_idx);
uint32_t cpucom_status_at_pkt_has_field(CpucomStatusAtPkt *self, int field_idx);
void     cpucom_status_at_pkt_copy_out(CpucomStatusAtPkt *self, void *dst);
uint8_t *cpucom_status_at_pkt_data_ptr(CpucomStatusAtPkt *self);
uint8_t  cpucom_status_at_pkt_mask_byte(CpucomStatusAtPkt *self, int offset, uint8_t mask);
bool     cpucom_status_at_pkt_test_bits(CpucomStatusAtPkt *self, int offset, uint8_t mask);
void     cpucom_status_at_pkt_copy_in(CpucomStatusAtPkt *self, const void *src);

#endif /* CPUCOM_STATUS_AT_PKT_H */
