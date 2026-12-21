/* CpucomTempPkt (cls_105a6f3c, 0x08 B, 9 methods) — Companion CPUCOM Packet 'S' (Body/CCD Temperature, 1-byte signed payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_temp_pkt.h"

/* @k10d cpucom_temp_pkt_new @ 0x10460624
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6f3c; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6f3c (vtable 0x105a6f3c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6f3c; returns param_1
 * @end */
CpucomTempPkt *cpucom_temp_pkt_new(CpucomTempPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomTempPkt *)heap_alloc((void *)sizeof(CpucomTempPkt)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6f3c/*ROM*/;
    self->data[0] = 0;
  }
  return self;
}

/* @k10d cpucom_temp_pkt_delete @ 0x1046065e
 * name: verified (structural evidence: stores vtable 0x105a6f3c to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6f3c (vtable 0x105a6f3c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6f3c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_temp_pkt_delete(CpucomTempPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6f3c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_temp_pkt_get_field @ 0x10460694
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
int cpucom_temp_pkt_get_field(CpucomTempPkt *self, int field_idx)
{
  return (int)(signed char)self->data[field_idx];
}

/* @k10d cpucom_temp_pkt_has_field @ 0x1046069e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_temp_pkt_has_field(CpucomTempPkt *self, int field_idx)
{
  return self->data[field_idx] != 0;
}

/* @k10d cpucom_temp_pkt_copy_out @ 0x104606ae
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_temp_pkt_copy_out(CpucomTempPkt *self, void *dst)
{
  *(uint8_t *)dst = self->data[0];
}

/* @k10d cpucom_temp_pkt_data_ptr @ 0x104606b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_temp_pkt_data_ptr(CpucomTempPkt *self)
{
  return self->data;
}

/* @k10d cpucom_temp_pkt_mask_byte @ 0x104606ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_temp_pkt_mask_byte(CpucomTempPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_temp_pkt_test_bits @ 0x104606c6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_temp_pkt_test_bits(CpucomTempPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_temp_pkt_copy_in @ 0x104606d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_temp_pkt_get_field 0x10460694)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_temp_pkt_copy_in(CpucomTempPkt *self, const void *src)
{
  self->data[0] = *(const uint8_t *)src;
}
