/* ---------------------------------------------------------------------------
 * cpucom_pkt_t.h — CpucomPktT (DAT_105a6b94, 0x24 B, 9 methods)
 *
 * Companion CPUCOM Packet 'T' (32-byte payload: 16 x 16-bit big-endian channels, table 0x105a6044)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_T_H
#define CPUCOM_PKT_T_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktT {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6b94 */
  uint8_t           data[32];      /* +0x04: packet payload (32 bytes) */
} CpucomPktT;

typedef char _cpucom_pkt_t_size_check[(sizeof(CpucomPktT) == 0x24) ? 1 : -1];
typedef char _cpucom_pkt_t_off_data_check[(offsetof(CpucomPktT, data) == 0x04) ? 1 : -1];

CpucomPktT *cpucom_pkt_t_new(CpucomPktT *self);
void     cpucom_pkt_t_delete(CpucomPktT *self, uint flags);
uint     cpucom_pkt_t_get_field(CpucomPktT *self, int field_idx);
uint32_t cpucom_pkt_t_has_field(CpucomPktT *self, int field_idx);
void     cpucom_pkt_t_copy_out(CpucomPktT *self, void *dst);
uint8_t *cpucom_pkt_t_data_ptr(CpucomPktT *self);
uint8_t  cpucom_pkt_t_mask_byte(CpucomPktT *self, int offset, uint8_t mask);
bool     cpucom_pkt_t_test_bits(CpucomPktT *self, int offset, uint8_t mask);
void     cpucom_pkt_t_copy_in(CpucomPktT *self, const void *src);

#endif /* CPUCOM_PKT_T_H */
