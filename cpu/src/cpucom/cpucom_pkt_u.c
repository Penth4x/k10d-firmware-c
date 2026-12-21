/* CpucomPktU (cls_105a6fcc, 0x08 B, 9 methods) — Companion CPUCOM Packet 'U' (1-byte unsigned payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_u.h"

/* @k10d cpucom_pkt_u_new @ 0x10460a7a
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6fcc; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6fcc (vtable 0x105a6fcc, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6fcc; returns param_1
 * @end */
CpucomPktU *cpucom_pkt_u_new(CpucomPktU *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktU *)heap_alloc((void *)sizeof(CpucomPktU)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)0x105a6fcc/*ROM*/;
    self->data[0] = 0;
  }
  return self;
}

/* @k10d cpucom_pkt_u_delete @ 0x10460ab4
 * name: verified (structural evidence: stores vtable 0x105a6fcc to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6fcc (vtable 0x105a6fcc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6fcc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_u_delete(CpucomPktU *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)0x105a6fcc/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_u_get_field @ 0x10460aea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pkt_u_get_field(CpucomPktU *self, int field_idx)
{
  return self->data[field_idx];
}

/* @k10d cpucom_pkt_u_has_field @ 0x10460af2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_u_has_field(CpucomPktU *self, int field_idx)
{
  return self->data[field_idx] != 0;
}

/* @k10d cpucom_pkt_u_copy_out @ 0x10460b02
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_u_copy_out(CpucomPktU *self, void *dst)
{
  *(uint8_t *)dst = self->data[0];
}

/* @k10d cpucom_pkt_u_data_ptr @ 0x10460b0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_u_data_ptr(CpucomPktU *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_u_mask_byte @ 0x10460b0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pkt_u_mask_byte(CpucomPktU *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_u_test_bits @ 0x10460b1a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_u_test_bits(CpucomPktU *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_u_copy_in @ 0x10460b2a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_u_delete 0x10460ab4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_u_copy_in(CpucomPktU *self, const void *src)
{
  self->data[0] = *(const uint8_t *)src;
}
