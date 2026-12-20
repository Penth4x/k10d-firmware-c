/* ---------------------------------------------------------------------------
 * cpucom_pkt_u.h — CpucomPktU (cls_105a6fcc, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet 'U' (1-byte unsigned payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_U_H
#define CPUCOM_PKT_U_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktU {
  const vtbl_entry *vtable;          /* +0x00: cls_105a6fcc */
  uint8_t           data[1];      /* +0x04: packet payload (1 bytes) */
  uint8_t           _pad[3];
} CpucomPktU;

typedef char _cpucom_pkt_u_size_check[(sizeof(CpucomPktU) == 0x08) ? 1 : -1];
typedef char _cpucom_pkt_u_off_data_check[(offsetof(CpucomPktU, data) == 0x04) ? 1 : -1];

CpucomPktU *cpucom_pkt_u_new(CpucomPktU *self);
void     cpucom_pkt_u_delete(CpucomPktU *self, uint flags);
uint8_t  cpucom_pkt_u_get_field(CpucomPktU *self, int field_idx);
bool     cpucom_pkt_u_has_field(CpucomPktU *self, int field_idx);
void     cpucom_pkt_u_copy_out(CpucomPktU *self, void *dst);
uint8_t *cpucom_pkt_u_data_ptr(CpucomPktU *self);
uint8_t  cpucom_pkt_u_mask_byte(CpucomPktU *self, int offset, uint8_t mask);
bool     cpucom_pkt_u_test_bits(CpucomPktU *self, int offset, uint8_t mask);
void     cpucom_pkt_u_copy_in(CpucomPktU *self, const void *src);

#endif /* CPUCOM_PKT_U_H */
