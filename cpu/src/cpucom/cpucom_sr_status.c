/* CpucomSrStatus (cls_105a70a4, 0x08 B, 9 methods) — Companion CPUCOM Packet 'Y' (Shake Reduction Status, 4-byte masked payload, table 0x105a69c4). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_sr_status.h"

/* @k10d cpucom_sr_status_new @ 0x10460d2e
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a70a4; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a70a4 (vtable 0x105a70a4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a70a4; returns param_1
 * @end */
CpucomSrStatus *cpucom_sr_status_new(CpucomSrStatus *self)
{
  if ((self != NULL) ||
      (self = (CpucomSrStatus *)heap_alloc((void *)sizeof(CpucomSrStatus)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a70a4/*ROM*/;
    int i;
    for (i = 0; i < 4; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_sr_status_delete @ 0x10460d74
 * name: verified (structural evidence: stores vtable 0x105a70a4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a70a4 (vtable 0x105a70a4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a70a4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_sr_status_delete(CpucomSrStatus *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a70a4/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_sr_status_get_field @ 0x10460daa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 24 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_sr_status_get_field(CpucomSrStatus *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a69c4/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a69c8/*ROM*/ + row);
  return self->data[byte_off] & mask;
}

/* @k10d cpucom_sr_status_has_field @ 0x10460dc2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_sr_status_has_field(CpucomSrStatus *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a69c4/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a69c8/*ROM*/ + row);
  return (self->data[byte_off] & mask) != 0;
}

/* @k10d cpucom_sr_status_copy_out @ 0x10460de0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_sr_status_copy_out(CpucomSrStatus *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 4;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_sr_status_data_ptr @ 0x10460dee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_sr_status_data_ptr(CpucomSrStatus *self)
{
  return self->data;
}

/* @k10d cpucom_sr_status_mask_byte @ 0x10460df2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_sr_status_mask_byte(CpucomSrStatus *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_sr_status_test_bits @ 0x10460dfe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_sr_status_test_bits(CpucomSrStatus *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_sr_status_copy_in @ 0x10460e0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_sr_status_delete 0x10460d74)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_sr_status_copy_in(CpucomSrStatus *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 4;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
