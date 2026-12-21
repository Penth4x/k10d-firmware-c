/* CpucomBodyStatus (DAT_105a6d8c, 0x1c B, 10 methods) — Companion CPUCOM Packet 'B' (Body Status, 23-byte payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_body_status.h"

/* @k10d cpucom_body_status_new @ 0x1045fe72
 * name: verified (structural evidence: heap_alloc(0x1c) when NULL; stores vtable 0x105a6d8c; returns param_1)
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6d8c (vtable 0x105a6d8c, 0x1c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x1c) when NULL; stores vtable 0x105a6d8c; returns param_1
 * @end */
CpucomBodyStatus *cpucom_body_status_new(CpucomBodyStatus *self)
{
  if ((self != NULL) ||
      (self = (CpucomBodyStatus *)heap_alloc((void *)sizeof(CpucomBodyStatus)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6d8c/*ROM*/;
    for (i = 0; i < 23; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_body_status_delete @ 0x1045fed8
 * name: verified (structural evidence: stores vtable 0x105a6d8c to *this; heap_free(this) under (param_2 & 1))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6d8c (vtable 0x105a6d8c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6d8c to *this; heap_free(this) under (param_2 & 1)
 * @end */
uint32_t cpucom_body_status_delete(CpucomBodyStatus *self, uint flags)
{
  if (self != NULL) {
    uint32_t ret;
    self->vtable = (const vtbl_entry *)&DAT_105a6d8c/*ROM*/;
    ret = (uint32_t)(uintptr_t)cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      return (uint32_t)heap_free(self);
    }
    return ret;
  }
  return 0u;
}

/* @k10d cpucom_body_status_get_field @ 0x1045ff0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * @end */
int cpucom_body_status_get_field(CpucomBodyStatus *self, int field_idx)
{
  if (field_idx == 10) {
    uint32_t off = _DAT_105a64d0;
    ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[off + 1], (ushort)self->data[off]);
    return (int)(uint)val;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a6480/*ROM*/ + row);
    return (int)(uint)(self->data[byte_off] & DAT_105a6484/*ROM*/[row]) >>
           ((uint8_t)DAT_105a6485/*ROM*/[row] & 0x1fu);
  }
}

/* @k10d cpucom_body_status_has_field @ 0x1045ff56
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a specific bit or string field in the object is set/non-empty, based on an
 *   index.
 * summary:
 *   Takes an object pointer and an index. If the index is 10, it checks if two specific
 *   bytes in the object are non-zero. Otherwise, it uses a lookup table to find a byte
 *   offset and mask, then checks if the masked byte is non-zero. Returns 1 if the condition
 *   is met, 0 otherwise. No callees are used.
 * @end */
uint32_t cpucom_body_status_has_field(CpucomBodyStatus *self, int field_idx)
{
  if (field_idx == 10) {
    uint32_t off = _DAT_105a64d0;
    return ((self->data[off + 1] != 0) || (self->data[off] != 0)) ? 1u : 0u;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a6480/*ROM*/ + row);
    return ((self->data[byte_off] & DAT_105a6484/*ROM*/[row]) != 0) ? 1u : 0u;
  }
}

/* @k10d cpucom_body_status_copy_out @ 0x1045ff9e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_body_status_has_field 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_body_status_copy_out(CpucomBodyStatus *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 23;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_body_status_data_ptr @ 0x1045ffac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_body_status_has_field 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_body_status_data_ptr(CpucomBodyStatus *self)
{
  return self->data;
}

/* @k10d cpucom_body_status_mask_byte @ 0x1045ffb0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_body_status_has_field 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_body_status_mask_byte(CpucomBodyStatus *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_body_status_test_bits @ 0x1045ffbc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_body_status_has_field 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_body_status_test_bits(CpucomBodyStatus *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_body_status_copy_in @ 0x1045ffcc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_body_status_has_field 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_body_status_copy_in(CpucomBodyStatus *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 23;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_body_status_get_mode @ 0x1045ffda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_body_status_get_mode(CpucomBodyStatus *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 0);
}
