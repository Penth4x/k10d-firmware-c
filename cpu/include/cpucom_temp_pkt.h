/* ---------------------------------------------------------------------------
 * cpucom_temp_pkt.h — CpucomTempPkt (cls_105a6f3c, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet 'S' (Body/CCD Temperature, 1-byte signed payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_TEMP_PKT_H
#define CPUCOM_TEMP_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomTempPkt {
  const vtbl_entry *vtable;          /* +0x00: cls_105a6f3c */
  uint8_t           data[1];      /* +0x04: packet payload (1 bytes) */
  uint8_t           _pad[3];
} CpucomTempPkt;

typedef char _cpucom_temp_pkt_size_check[(sizeof(CpucomTempPkt) == 0x08) ? 1 : -1];
typedef char _cpucom_temp_pkt_off_data_check[(offsetof(CpucomTempPkt, data) == 0x04) ? 1 : -1];

CpucomTempPkt *cpucom_temp_pkt_new(CpucomTempPkt *self);
void     cpucom_temp_pkt_delete(CpucomTempPkt *self, uint flags);
int      cpucom_temp_pkt_get_field(CpucomTempPkt *self, int field_idx);
bool     cpucom_temp_pkt_has_field(CpucomTempPkt *self, int field_idx);
void     cpucom_temp_pkt_copy_out(CpucomTempPkt *self, void *dst);
uint8_t *cpucom_temp_pkt_data_ptr(CpucomTempPkt *self);
uint8_t  cpucom_temp_pkt_mask_byte(CpucomTempPkt *self, int offset, uint8_t mask);
bool     cpucom_temp_pkt_test_bits(CpucomTempPkt *self, int offset, uint8_t mask);
void     cpucom_temp_pkt_copy_in(CpucomTempPkt *self, const void *src);

#endif /* CPUCOM_TEMP_PKT_H */
