/* CpucomButtonStatus (cls_105a705c, 0x10 B, 9 methods) — Companion CPUCOM Packet 'A' (Button/Dial/Switch Status, 9-byte bitfield payload, table 0x105a686c). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_button_status.h"

/* @k10d cpucom_button_status_new @ 0x10460c2a
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a705c; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a705c (vtable 0x105a705c, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a705c; returns param_1
 * @end */
CpucomButtonStatus *cpucom_button_status_new(CpucomButtonStatus *self)
{
  if ((self != NULL) ||
      (self = (CpucomButtonStatus *)heap_alloc((void *)sizeof(CpucomButtonStatus)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a705c/*ROM*/;
    int i;
    for (i = 0; i < 9; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_button_status_delete @ 0x10460c80
 * name: verified (structural evidence: stores vtable 0x105a705c to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a705c (vtable 0x105a705c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a705c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_button_status_delete(CpucomButtonStatus *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a705c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_button_status_get_field @ 0x10460cb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_button_status_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int cpucom_button_status_get_field(CpucomButtonStatus *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a686c/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a6870/*ROM*/ + row);
  uint8_t shift = *(uint8_t *)(0x105a6871/*ROM*/ + row) & 0x1fu;
  return (int)(uint)(uint8_t)(self->data[byte_off] & mask) >> shift;
}

/* @k10d cpucom_button_status_has_field @ 0x10460cd4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_button_status_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_button_status_has_field(CpucomButtonStatus *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a686c/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a6870/*ROM*/ + row);
  return (self->data[byte_off] & mask) != 0;
}

/* @k10d cpucom_button_status_copy_out @ 0x10460cf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_button_status_delete 0x10460c80)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_button_status_copy_out(CpucomButtonStatus *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 9;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_button_status_data_ptr @ 0x10460d00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after FUN_10460cfa 0x10460cfa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_button_status_data_ptr(CpucomButtonStatus *self)
{
  return self->data;
}

/* @k10d cpucom_button_status_mask_byte @ 0x10460d04
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after FUN_10460cfa 0x10460cfa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_button_status_mask_byte(CpucomButtonStatus *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_button_status_test_bits @ 0x10460d10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after FUN_10460cfa 0x10460cfa)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_button_status_test_bits(CpucomButtonStatus *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_button_status_copy_in @ 0x10460d20
 * unit: 137_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
void cpucom_button_status_copy_in(CpucomButtonStatus *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 9;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
