/* CpucomEepromDumpPkt (DAT_105a6c24, 0x24 B, 9 methods) — Companion CPUCOM Packet 'O' (EEPROM DUMP, 32-byte payload: 16 x 16-bit big-endian words, table 0x105a6144). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_eeprom_dump_pkt.h"

/* @k10d cpucom_eeprom_dump_pkt_new @ 0x1045f89c
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105a6c24; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6c24 (vtable 0x105a6c24, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105a6c24; returns param_1
 * @end */
CpucomEepromDumpPkt *cpucom_eeprom_dump_pkt_new(CpucomEepromDumpPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomEepromDumpPkt *)heap_alloc((void *)sizeof(CpucomEepromDumpPkt)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6c24/*ROM*/;
    for (i = 0; i < 32; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_eeprom_dump_pkt_delete @ 0x1045f8f8
 * name: verified (structural evidence: stores vtable 0x105a6c24 to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6c24 (vtable 0x105a6c24): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6c24 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_eeprom_dump_pkt_delete(CpucomEepromDumpPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6c24/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_eeprom_dump_pkt_get_field @ 0x1045f92e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a two-byte value from a buffer at an offset stored in a global array indexed by
 *   param_2.
 * summary:
 *   The function retrieves an integer offset from the global array at 0x105a6144 using
 *   param_2 as the index. It then reads two consecutive bytes from the buffer pointed to by
 *   param_1 at the calculated offset (param_1 + 4 + offset). These two bytes are passed as
 *   arguments to cpucom_packet_pack_u16, and the result is returned. The role of
 *   cpucom_packet_pack_u16 is unknown, so the specific data being processed cannot be
 *   determined.
 * @end */
uint cpucom_eeprom_dump_pkt_get_field(CpucomEepromDumpPkt *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a6144/*ROM*/);
  ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[byte_off + 1], (ushort)self->data[byte_off]);
  return (uint)val;
}

/* @k10d cpucom_eeprom_dump_pkt_has_field @ 0x1045f956
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_eeprom_dump_pkt_get_field 0x1045f92e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_eeprom_dump_pkt_has_field(CpucomEepromDumpPkt *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a6144/*ROM*/);
  return ((self->data[byte_off + 1] != 0) || (self->data[byte_off] != 0)) ? 1u : 0u;
}

/* @k10d cpucom_eeprom_dump_pkt_copy_out @ 0x1045f982
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_eeprom_dump_pkt_get_field 0x1045f92e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_eeprom_dump_pkt_copy_out(CpucomEepromDumpPkt *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 32;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_eeprom_dump_pkt_data_ptr @ 0x1045f990
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_eeprom_dump_pkt_get_field 0x1045f92e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_eeprom_dump_pkt_data_ptr(CpucomEepromDumpPkt *self)
{
  return self->data;
}

/* @k10d cpucom_eeprom_dump_pkt_mask_byte @ 0x1045f994
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 133_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_eeprom_dump_pkt_mask_byte(CpucomEepromDumpPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_eeprom_dump_pkt_test_bits @ 0x1045f9a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_eeprom_dump_pkt_mask_byte 0x1045f994)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_eeprom_dump_pkt_test_bits(CpucomEepromDumpPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_eeprom_dump_pkt_copy_in @ 0x1045f9b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_eeprom_dump_pkt_mask_byte 0x1045f994)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_eeprom_dump_pkt_copy_in(CpucomEepromDumpPkt *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 32;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
