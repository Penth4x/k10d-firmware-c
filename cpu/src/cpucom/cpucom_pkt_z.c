/* CpucomPktZ (cls_105a70ec, 0x0c B, 9 methods) — Companion CPUCOM Packet 'Z' (6-byte 16/32-bit packed payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_z.h"

/* @k10d cpucom_pkt_z_new @ 0x10460e1c
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a70ec; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a70ec (vtable 0x105a70ec, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a70ec; returns param_1
 * @end */
CpucomPktZ *cpucom_pkt_z_new(CpucomPktZ *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktZ *)heap_alloc((void *)sizeof(CpucomPktZ)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a70ec/*ROM*/;
    int i;
    for (i = 0; i < 6; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pkt_z_delete @ 0x10460e72
 * name: verified (structural evidence: stores vtable 0x105a70ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a70ec (vtable 0x105a70ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a70ec to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_z_delete(CpucomPktZ *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a70ec/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_z_get_field @ 0x10460ea8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects a 2-byte pair from a buffer based on an index and passes it to a helper
 *   function.
 * summary:
 *   The function branches on param_2 to select two bytes from the object pointed to by
 *   param_1. For indices 0, 1, and 3, it reads a specific byte pair and calls
 *   cpucom_packet_pack_u16. For index 2, it reads four bytes and calls
 *   cpucom_packet_pack_u32. The return value is the result of the called helper function.
 * @end */
uint cpucom_pkt_z_get_field(CpucomPktZ *self, int field_idx)
{
  ushort hi;
  ushort lo;
  if (field_idx == 0) {
    hi = (ushort)self->data[1];
    lo = (ushort)self->data[0];
  } else if (field_idx == 1) {
    hi = (ushort)self->data[3];
    lo = (ushort)self->data[2];
  } else if (field_idx == 2) {
    return cpucom_packet_pack_u32((CpucomPacketBase *)self, (uint)self->data[3], (uint)self->data[2], (uint)self->data[1], self->data[0]);
  } else if (field_idx == 3) {
    hi = (ushort)self->data[5];
    lo = (ushort)self->data[4];
  } else {
    return 0u;
  }
  return (uint)cpucom_packet_pack_u16((CpucomPacketBase *)self, hi, lo);
}

/* @k10d cpucom_pkt_z_has_field @ 0x10460f1c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 138 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_pkt_z_has_field(CpucomPktZ *self, int field_idx)
{
  if (field_idx == 0) {
    return ((self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
  }
  if (field_idx == 1) {
    return ((self->data[3] != 0) || (self->data[2] != 0)) ? 1u : 0u;
  }
  if (field_idx == 2) {
    return ((self->data[3] != 0) || (self->data[2] != 0) ||
            (self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
  }
  if (field_idx == 3) {
    return ((self->data[5] != 0) || (self->data[4] != 0)) ? 1u : 0u;
  }
  return 0u;
}

/* @k10d cpucom_pkt_z_copy_out @ 0x10460fa6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_z_copy_out(CpucomPktZ *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 6;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_z_data_ptr @ 0x10460fb4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_z_data_ptr(CpucomPktZ *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_z_mask_byte @ 0x10460fb8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pkt_z_mask_byte(CpucomPktZ *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_z_test_bits @ 0x10460fc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_z_test_bits(CpucomPktZ *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_z_copy_in @ 0x10460fd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_z_get_field 0x10460ea8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_z_copy_in(CpucomPktZ *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 6;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
