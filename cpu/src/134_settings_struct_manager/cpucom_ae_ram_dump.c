/* CpucomAeRamDump (DAT_105a6d44, 0x14 B, 9 methods) — Companion CPUCOM Packet 'J' (AE RAMDUMP, 16-byte raw payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_ae_ram_dump.h"

/* @k10d cpucom_ae_ram_dump_new @ 0x1045fd8c
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6d44; returns param_1)
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6d44 (vtable 0x105a6d44, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6d44; returns param_1
 * @end */
CpucomAeRamDump *cpucom_ae_ram_dump_new(CpucomAeRamDump *self)
{
  if ((self != NULL) ||
      (self = (CpucomAeRamDump *)heap_alloc((void *)sizeof(CpucomAeRamDump)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6d44/*ROM*/;
    for (i = 0; i < 16; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_ae_ram_dump_delete @ 0x1045fde8
 * name: verified (structural evidence: stores vtable 0x105a6d44 to *this; heap_free(this) under (param_2 & 1))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6d44 (vtable 0x105a6d44): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6d44 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_ae_ram_dump_delete(CpucomAeRamDump *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6d44/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_ae_ram_dump_get_field @ 0x1045fe1e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_delete 0x1045fde8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_ae_ram_dump_get_field(CpucomAeRamDump *self, int index)
{
  return self->data[index];
}

/* @k10d cpucom_ae_ram_dump_has_field @ 0x1045fe26
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_get_field 0x1045fe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_ae_ram_dump_has_field(CpucomAeRamDump *self, int index)
{
  return self->data[index] != 0;
}

/* @k10d cpucom_ae_ram_dump_copy_out @ 0x1045fe36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_get_field 0x1045fe1e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ae_ram_dump_copy_out(CpucomAeRamDump *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 16;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_ae_ram_dump_data_ptr @ 0x1045fe44
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_delete 0x1045fde8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_ae_ram_dump_data_ptr(CpucomAeRamDump *self)
{
  return self->data;
}

/* @k10d cpucom_ae_ram_dump_mask_byte @ 0x1045fe48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_ae_ram_dump_mask_byte(CpucomAeRamDump *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_ae_ram_dump_test_bits @ 0x1045fe54
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_mask_byte 0x1045fe48)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_ae_ram_dump_test_bits(CpucomAeRamDump *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_ae_ram_dump_copy_in @ 0x1045fe64
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_ae_ram_dump_mask_byte 0x1045fe48)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ae_ram_dump_copy_in(CpucomAeRamDump *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 16;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
