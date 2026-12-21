/* CpucomAfInfo (DAT_105a6b04, 0x10 B, 9 methods) — Companion CPUCOM Packet 'D' (AF INFO, 12-byte payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_af_info.h"

/* @k10d cpucom_af_info_new @ 0x1045f3ac
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105a6b04; returns param_1)
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6b04 (vtable 0x105a6b04, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105a6b04; returns param_1
 * @end */
CpucomAfInfo *cpucom_af_info_new(CpucomAfInfo *self)
{
  if ((self != NULL) ||
      (self = (CpucomAfInfo *)heap_alloc((void *)sizeof(CpucomAfInfo)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6b04/*ROM*/;
    for (i = 0; i < 12; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_af_info_delete @ 0x1045f408
 * name: verified (structural evidence: stores vtable 0x105a6b04 to *this; heap_free(this) under (param_2 & 1))
 * unit: 132_exposure_value_object (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6b04 (vtable 0x105a6b04): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6b04 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_af_info_delete(CpucomAfInfo *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6b04/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_af_info_get_field @ 0x1045f43e
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a bitfield from a parameter table entry and passes it to a helper function.
 * summary:
 *   The function selects a table entry based on param_2, extracts a byte and a mask/shift
 *   value from the entry, and calls cpucom_packet_pack_u16 with the extracted values.
 *   It handles special cases for param_2 values 0, 3, and 8, using different offsets and
 *   masks. The result of cpucom_packet_pack_u16 is returned.
 * @end */
int cpucom_af_info_get_field(CpucomAfInfo *self, int field_idx)
{
  uint8_t lo;
  uint16_t hi;
  uint16_t val;

  if ((field_idx == 0) || (field_idx == 3)) {
    int byte_off = *(int *)(DAT_105a5fcc/*ROM*/ + field_idx * 8);
    lo = self->data[byte_off + 1];
    hi = (uint16_t)(self->data[byte_off] & 7u);
  } else if (field_idx == 8) {
    int byte_off = iRam105a600c;
    lo = self->data[byte_off + 1];
    hi = (uint16_t)self->data[byte_off];
  } else {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a5fcc/*ROM*/ + row);
    return (int)(uint)(self->data[byte_off] & DAT_105a5fd0/*ROM*/[row]) >>
           (DAT_105a5fd1/*ROM*/[row] & 0x1fu);
  }
  val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)lo, (ushort)hi);
  return (int)(uint)val;
}

/* @k10d cpucom_af_info_has_field @ 0x1045f4b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 132 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_get_field 0x1045f43e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_af_info_has_field(CpucomAfInfo *self, int field_idx)
{
  if ((field_idx == 0) || (field_idx == 3)) {
    int byte_off = *(int *)(DAT_105a5fcc/*ROM*/ + field_idx * 8);
    return ((self->data[byte_off + 1] != 0) || ((self->data[byte_off] & 7u) != 0)) ? 1u : 0u;
  }
  if (field_idx == 8) {
    int byte_off = iRam105a600c;
    return ((self->data[byte_off + 1] != 0) || (self->data[byte_off] != 0)) ? 1u : 0u;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a5fcc/*ROM*/ + row);
    return ((self->data[byte_off] & DAT_105a5fd0/*ROM*/[row]) != 0) ? 1u : 0u;
  }
}

/* @k10d cpucom_af_info_copy_out @ 0x1045f538
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_get_field 0x1045f43e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_af_info_copy_out(CpucomAfInfo *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 12;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_af_info_data_ptr @ 0x1045f546
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_copy_out 0x1045f538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_af_info_data_ptr(CpucomAfInfo *self)
{
  return self->data;
}

/* @k10d cpucom_af_info_mask_byte @ 0x1045f54a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_copy_out 0x1045f538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_af_info_mask_byte(CpucomAfInfo *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_af_info_test_bits @ 0x1045f556
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_copy_out 0x1045f538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_af_info_test_bits(CpucomAfInfo *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_af_info_copy_in @ 0x1045f566
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_info_get_field 0x1045f43e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_af_info_copy_in(CpucomAfInfo *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 12;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
