/* ---------------------------------------------------------------------------
 * cpucom_pint_shift_pkt.h — CpucomPintShiftPkt (DAT_105a6b4c, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet 'W' (AF PINT SHIFT [UM], 2-byte signed big-endian payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_PINT_SHIFT_PKT_H
#define CPUCOM_PINT_SHIFT_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomPintShiftPkt {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6b4c */
  uint8_t           data[2];      /* +0x04: packet payload (2 bytes) */
  uint8_t           _pad[2];
} CpucomPintShiftPkt;

typedef char _cpucom_pint_shift_pkt_size_check[(sizeof(CpucomPintShiftPkt) == 0x08) ? 1 : -1];
typedef char _cpucom_pint_shift_pkt_off_data_check[(offsetof(CpucomPintShiftPkt, data) == 0x04) ? 1 : -1];

CpucomPintShiftPkt *cpucom_pint_shift_pkt_new(CpucomPintShiftPkt *self);
void     cpucom_pint_shift_pkt_delete(CpucomPintShiftPkt *self, uint flags);
int      cpucom_pint_shift_pkt_get_field(CpucomPintShiftPkt *self);
uint32_t cpucom_pint_shift_pkt_has_field(CpucomPintShiftPkt *self);
void     cpucom_pint_shift_pkt_copy_out(CpucomPintShiftPkt *self, void *dst);
uint8_t *cpucom_pint_shift_pkt_data_ptr(CpucomPintShiftPkt *self);
uint8_t  cpucom_pint_shift_pkt_mask_byte(CpucomPintShiftPkt *self, int offset, uint8_t mask);
bool     cpucom_pint_shift_pkt_test_bits(CpucomPintShiftPkt *self, int offset, uint8_t mask);
void     cpucom_pint_shift_pkt_copy_in(CpucomPintShiftPkt *self, const void *src);

#endif /* CPUCOM_PINT_SHIFT_PKT_H */
