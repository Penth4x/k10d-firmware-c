/* ---------------------------------------------------------------------------
 * cpucom_pkt_x.h — CpucomPktX (cls_105a7014, 0x0c B, 9 methods)
 *
 * Companion CPUCOM Packet 'X' (5-byte bitfield payload, table 0x105a684c)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PKT_X_H
#define CPUCOM_PKT_X_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPktX {
  const vtbl_entry *vtable;          /* +0x00: cls_105a7014 */
  uint8_t           data[5];      /* +0x04: packet payload (5 bytes) */
  uint8_t           _pad[3];
} CpucomPktX;

typedef char _cpucom_pkt_x_size_check[(sizeof(CpucomPktX) == 0x0c) ? 1 : -1];
typedef char _cpucom_pkt_x_off_data_check[(offsetof(CpucomPktX, data) == 0x04) ? 1 : -1];

CpucomPktX *cpucom_pkt_x_new(CpucomPktX *self);
void     cpucom_pkt_x_delete(CpucomPktX *self, uint flags);
int      cpucom_pkt_x_get_field(CpucomPktX *self, int field_idx);
bool     cpucom_pkt_x_has_field(CpucomPktX *self, int field_idx);
void     cpucom_pkt_x_copy_out(CpucomPktX *self, void *dst);
uint8_t *cpucom_pkt_x_data_ptr(CpucomPktX *self);
uint8_t  cpucom_pkt_x_mask_byte(CpucomPktX *self, int offset, uint8_t mask);
bool     cpucom_pkt_x_test_bits(CpucomPktX *self, int offset, uint8_t mask);
void     cpucom_pkt_x_copy_in(CpucomPktX *self, const void *src);

#endif /* CPUCOM_PKT_X_H */
