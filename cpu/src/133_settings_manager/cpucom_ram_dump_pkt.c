/* CpucomRamDumpPkt (DAT_105a6c6c, 0x24 B, 9 methods) — Companion CPUCOM Packet 'Q' (DEBUG RAMDUMP, 32-byte raw byte payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_ram_dump_pkt.h"

/* @k10d cpucom_ram_dump_pkt_new @ 0x1045f9be
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105a6c6c; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6c6c (vtable 0x105a6c6c, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105a6c6c; returns param_1
 * @end */
CpucomRamDumpPkt *cpucom_ram_dump_pkt_new(CpucomRamDumpPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomRamDumpPkt *)heap_alloc((void *)sizeof(CpucomRamDumpPkt)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6c6c/*ROM*/;
    for (i = 0; i < 32; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_ram_dump_pkt_delete @ 0x1045fa1a
 * name: verified (structural evidence: stores vtable 0x105a6c6c to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6c6c (vtable 0x105a6c6c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6c6c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_ram_dump_pkt_delete(CpucomRamDumpPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6c6c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_ram_dump_pkt_get_field @ 0x1045fa50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_ram_dump_pkt_get_field(CpucomRamDumpPkt *self, int index)
{
  return self->data[index];
}

/* @k10d cpucom_ram_dump_pkt_has_field @ 0x1045fa58
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_ram_dump_pkt_has_field(CpucomRamDumpPkt *self, int index)
{
  return self->data[index] != 0;
}

/* @k10d cpucom_ram_dump_pkt_copy_out @ 0x1045fa68
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ram_dump_pkt_copy_out(CpucomRamDumpPkt *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 32;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_ram_dump_pkt_data_ptr @ 0x1045fa76
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_ram_dump_pkt_data_ptr(CpucomRamDumpPkt *self)
{
  return self->data;
}

/* @k10d cpucom_ram_dump_pkt_mask_byte @ 0x1045fa7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_delete 0x1045fa1a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_ram_dump_pkt_mask_byte(CpucomRamDumpPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_ram_dump_pkt_test_bits @ 0x1045fa86
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_mask_byte 0x1045fa7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_ram_dump_pkt_test_bits(CpucomRamDumpPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_ram_dump_pkt_copy_in @ 0x1045fa96
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_ram_dump_pkt_mask_byte 0x1045fa7a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_ram_dump_pkt_copy_in(CpucomRamDumpPkt *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 32;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
