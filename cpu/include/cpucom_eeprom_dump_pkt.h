/* ---------------------------------------------------------------------------
 * cpucom_eeprom_dump_pkt.h — CpucomEepromDumpPkt (DAT_105a6c24, 0x24 B, 9 methods)
 *
 * Companion CPUCOM Packet 'O' (EEPROM DUMP, 32-byte payload: 16 x 16-bit big-endian words, table 0x105a6144)
 * --------------------------------------------------------------------------- */
#ifndef CPUCOM_EEPROM_DUMP_PKT_H
#define CPUCOM_EEPROM_DUMP_PKT_H

#include "frv_intrinsics.h"
#include <stddef.h>

typedef struct CpucomEepromDumpPkt {
  const vtbl_entry *vtable;          /* +0x00: &DAT_105a6c24 */
  uint8_t           data[32];      /* +0x04: packet payload (32 bytes) */
} CpucomEepromDumpPkt;

typedef char _cpucom_eeprom_dump_pkt_size_check[(sizeof(CpucomEepromDumpPkt) == 0x24) ? 1 : -1];
typedef char _cpucom_eeprom_dump_pkt_off_data_check[(offsetof(CpucomEepromDumpPkt, data) == 0x04) ? 1 : -1];

CpucomEepromDumpPkt *cpucom_eeprom_dump_pkt_new(CpucomEepromDumpPkt *self);
void     cpucom_eeprom_dump_pkt_delete(CpucomEepromDumpPkt *self, uint flags);
uint     cpucom_eeprom_dump_pkt_get_field(CpucomEepromDumpPkt *self, int field_idx);
uint32_t cpucom_eeprom_dump_pkt_has_field(CpucomEepromDumpPkt *self, int field_idx);
void     cpucom_eeprom_dump_pkt_copy_out(CpucomEepromDumpPkt *self, void *dst);
uint8_t *cpucom_eeprom_dump_pkt_data_ptr(CpucomEepromDumpPkt *self);
uint8_t  cpucom_eeprom_dump_pkt_mask_byte(CpucomEepromDumpPkt *self, int offset, uint8_t mask);
bool     cpucom_eeprom_dump_pkt_test_bits(CpucomEepromDumpPkt *self, int offset, uint8_t mask);
void     cpucom_eeprom_dump_pkt_copy_in(CpucomEepromDumpPkt *self, const void *src);

#endif /* CPUCOM_EEPROM_DUMP_PKT_H */
