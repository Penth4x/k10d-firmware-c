/* ---------------------------------------------------------------------------
 * cpucom_pkt_z.h — CpucomPktZ (cls_105a70ec, 0x0c B, 9 methods)
 *
 * Companion CPUCOM Packet 'Z' (6-byte 16/32-bit packed payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_Z_H
#define CPUCOM_PKT_Z_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktZ {
  const vtbl_entry *vtable;          /* +0x00: cls_105a70ec */
  uint8_t           data[6];      /* +0x04: packet payload (6 bytes) */
  uint8_t           _pad[2];
} CpucomPktZ;

typedef char _cpucom_pkt_z_size_check[(sizeof(CpucomPktZ) == 0x0c) ? 1 : -1];
typedef char _cpucom_pkt_z_off_data_check[(offsetof(CpucomPktZ, data) == 0x04) ? 1 : -1];

CpucomPktZ *cpucom_pkt_z_new(CpucomPktZ *self);
void     cpucom_pkt_z_delete(CpucomPktZ *self, uint flags);
uint     cpucom_pkt_z_get_field(CpucomPktZ *self, int field_idx);
uint32_t cpucom_pkt_z_has_field(CpucomPktZ *self, int field_idx);
void     cpucom_pkt_z_copy_out(CpucomPktZ *self, void *dst);
uint8_t *cpucom_pkt_z_data_ptr(CpucomPktZ *self);
uint8_t  cpucom_pkt_z_mask_byte(CpucomPktZ *self, int offset, uint8_t mask);
bool     cpucom_pkt_z_test_bits(CpucomPktZ *self, int offset, uint8_t mask);
void     cpucom_pkt_z_copy_in(CpucomPktZ *self, const void *src);

#endif /* CPUCOM_PKT_Z_H */
