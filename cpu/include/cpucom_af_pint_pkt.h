/* ---------------------------------------------------------------------------
 * cpucom_af_pint_pkt.h — CpucomAfPintPkt (DAT_105a6cb4, 0x08 B, 9 methods)
 *
 * Companion CPUCOM Packet 'V' (AF PINT: [0]=ICCD PINT [UM], [1]=OBJ 2M [MM], 4-byte payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_AF_PINT_PKT_H
#define CPUCOM_AF_PINT_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomAfPintPkt {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6cb4 */
  uint8_t           data[4];      /* +0x04: packet payload (4 bytes) */
} CpucomAfPintPkt;

typedef char _cpucom_af_pint_pkt_size_check[(sizeof(CpucomAfPintPkt) == 0x08) ? 1 : -1];
typedef char _cpucom_af_pint_pkt_off_data_check[(offsetof(CpucomAfPintPkt, data) == 0x04) ? 1 : -1];

CpucomAfPintPkt *cpucom_af_pint_pkt_new(CpucomAfPintPkt *self);
void     cpucom_af_pint_pkt_delete(CpucomAfPintPkt *self, uint flags);
int      cpucom_af_pint_pkt_get_field(CpucomAfPintPkt *self, int index);
uint32_t cpucom_af_pint_pkt_has_field(CpucomAfPintPkt *self, int index);
void     cpucom_af_pint_pkt_copy_out(CpucomAfPintPkt *self, void *dst);
uint8_t *cpucom_af_pint_pkt_data_ptr(CpucomAfPintPkt *self);
uint8_t  cpucom_af_pint_pkt_mask_byte(CpucomAfPintPkt *self, int offset, uint8_t mask);
bool     cpucom_af_pint_pkt_test_bits(CpucomAfPintPkt *self, int offset, uint8_t mask);
void     cpucom_af_pint_pkt_copy_in(CpucomAfPintPkt *self, const void *src);

#endif /* CPUCOM_AF_PINT_PKT_H */
