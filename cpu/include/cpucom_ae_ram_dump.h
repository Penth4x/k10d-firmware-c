/* ---------------------------------------------------------------------------
 * cpucom_ae_ram_dump.h — CpucomAeRamDump (DAT_105a6d44, 0x14 B, 9 methods)
 *
 * Companion CPUCOM Packet 'J' (AE RAMDUMP, 16-byte raw payload)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_AE_RAM_DUMP_H
#define CPUCOM_AE_RAM_DUMP_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomAeRamDump {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6d44 */
  uint8_t           data[16];      /* +0x04: packet payload (16 bytes) */
} CpucomAeRamDump;

typedef char _cpucom_ae_ram_dump_size_check[(sizeof(CpucomAeRamDump) == 0x14) ? 1 : -1];
typedef char _cpucom_ae_ram_dump_off_data_check[(offsetof(CpucomAeRamDump, data) == 0x04) ? 1 : -1];

CpucomAeRamDump *cpucom_ae_ram_dump_new(CpucomAeRamDump *self);
void     cpucom_ae_ram_dump_delete(CpucomAeRamDump *self, uint flags);
uint8_t  cpucom_ae_ram_dump_get_field(CpucomAeRamDump *self, int index);
bool     cpucom_ae_ram_dump_has_field(CpucomAeRamDump *self, int index);
void     cpucom_ae_ram_dump_copy_out(CpucomAeRamDump *self, void *dst);
uint8_t *cpucom_ae_ram_dump_data_ptr(CpucomAeRamDump *self);
uint8_t  cpucom_ae_ram_dump_mask_byte(CpucomAeRamDump *self, int offset, uint8_t mask);
bool     cpucom_ae_ram_dump_test_bits(CpucomAeRamDump *self, int offset, uint8_t mask);
void     cpucom_ae_ram_dump_copy_in(CpucomAeRamDump *self, const void *src);

#endif /* CPUCOM_AE_RAM_DUMP_H */
