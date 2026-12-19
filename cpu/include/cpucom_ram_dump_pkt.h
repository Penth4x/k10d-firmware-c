/* ---------------------------------------------------------------------------
 * cpucom_ram_dump_pkt.h — CpucomRamDumpPkt (DAT_105a6c6c, 0x24 B, 9 methods)
 *
 * Companion CPUCOM Packet 'Q' (DEBUG RAMDUMP, 32-byte raw byte payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_RAM_DUMP_PKT_H
#define CPUCOM_RAM_DUMP_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomRamDumpPkt {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6c6c */
  uint8_t           data[32];      /* +0x04: packet payload (32 bytes) */
} CpucomRamDumpPkt;

typedef char _cpucom_ram_dump_pkt_size_check[(sizeof(CpucomRamDumpPkt) == 0x24) ? 1 : -1];
typedef char _cpucom_ram_dump_pkt_off_data_check[(offsetof(CpucomRamDumpPkt, data) == 0x04) ? 1 : -1];

CpucomRamDumpPkt *cpucom_ram_dump_pkt_new(CpucomRamDumpPkt *self);
void     cpucom_ram_dump_pkt_delete(CpucomRamDumpPkt *self, uint flags);
uint8_t  cpucom_ram_dump_pkt_get_field(CpucomRamDumpPkt *self, int index);
bool     cpucom_ram_dump_pkt_has_field(CpucomRamDumpPkt *self, int index);
void     cpucom_ram_dump_pkt_copy_out(CpucomRamDumpPkt *self, void *dst);
uint8_t *cpucom_ram_dump_pkt_data_ptr(CpucomRamDumpPkt *self);
uint8_t  cpucom_ram_dump_pkt_mask_byte(CpucomRamDumpPkt *self, int offset, uint8_t mask);
bool     cpucom_ram_dump_pkt_test_bits(CpucomRamDumpPkt *self, int offset, uint8_t mask);
void     cpucom_ram_dump_pkt_copy_in(CpucomRamDumpPkt *self, const void *src);

#endif /* CPUCOM_RAM_DUMP_PKT_H */
