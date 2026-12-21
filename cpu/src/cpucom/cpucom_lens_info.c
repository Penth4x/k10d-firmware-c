/* CpucomLensInfo (DAT_105a6cfc, 0x4c B, 10 methods) — Companion CPUCOM Packet 'F'/'H' (LENS INFO, 69-byte payload + 11-byte delta scatter). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_lens_info.h"

/* @k10d cpucom_lens_info_new @ 0x1045fbd6
 * name: verified (structural evidence: heap_alloc(0x4c) when NULL; stores vtable 0x105a6cfc; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6cfc (vtable 0x105a6cfc, 0x4c bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4c) when NULL; stores vtable 0x105a6cfc; returns param_1
 * @end */
CpucomLensInfo *cpucom_lens_info_new(CpucomLensInfo *self)
{
  if ((self != NULL) ||
      (self = (CpucomLensInfo *)heap_alloc((void *)sizeof(CpucomLensInfo)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6cfc/*ROM*/;
    for (i = 0; i < 69; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_lens_info_delete @ 0x1045fc2c
 * name: verified (structural evidence: stores vtable 0x105a6cfc to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6cfc (vtable 0x105a6cfc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6cfc to *this; heap_free(this) under (param_2 & 1)
 * @end */
uint32_t cpucom_lens_info_delete(CpucomLensInfo *self, uint flags)
{
  if (self != NULL) {
    uint32_t ret;
    self->vtable = (const vtbl_entry *)&DAT_105a6cfc/*ROM*/;
    ret = (uint32_t)(uintptr_t)cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      return (uint32_t)heap_free(self);
    }
    return ret;
  }
  return 0u;
}

/* @k10d cpucom_lens_info_get_field @ 0x1045fc62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * @end */
int cpucom_lens_info_get_field(CpucomLensInfo *self, int field_idx)
{
  if (field_idx == 8) {
    uint32_t off = _DAT_105a6204;
    ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[off + 1], (ushort)self->data[off]);
    return (int)(uint)val;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a61c4/*ROM*/ + row);
    return (int)(uint)(self->data[byte_off] & DAT_105a61c8/*ROM*/[row]) >>
           (DAT_105a61c9/*ROM*/[row] & 0x1fu);
  }
}

/* @k10d cpucom_lens_info_has_field @ 0x1045fcaa
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 72 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_get_field 0x1045fc62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_lens_info_has_field(CpucomLensInfo *self, int field_idx)
{
  if (field_idx == 8) {
    uint32_t off = _DAT_105a6204;
    return ((self->data[off + 1] != 0) || (self->data[off] != 0)) ? 1u : 0u;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a61c4/*ROM*/ + row);
    return ((self->data[byte_off] & DAT_105a61c8/*ROM*/[row]) != 0) ? 1u : 0u;
  }
}

/* @k10d cpucom_lens_info_copy_out @ 0x1045fcf2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_get_field 0x1045fc62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_lens_info_copy_out(CpucomLensInfo *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 69;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_lens_info_data_ptr @ 0x1045fd00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_get_field 0x1045fc62)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_lens_info_data_ptr(CpucomLensInfo *self)
{
  return self->data;
}

/* @k10d cpucom_lens_info_mask_byte @ 0x1045fd04
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_lens_info_mask_byte(CpucomLensInfo *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_lens_info_test_bits @ 0x1045fd10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_mask_byte 0x1045fd04)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_lens_info_test_bits(CpucomLensInfo *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_lens_info_copy_in @ 0x1045fd20
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 134_settings_struct_manager (address-natural: after cpucom_lens_info_mask_byte 0x1045fd04)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_lens_info_copy_in(CpucomLensInfo *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 69;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_lens_info_apply_delta @ 0x1045fd2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * @end */
void cpucom_lens_info_apply_delta(CpucomLensInfo *self, const void *delta_src)
{
  const uint8_t *in = (const uint8_t *)delta_src;
  int i;
  for (i = 0; i < 11; i++) {
    int dst_off = *(int *)(DAT_105a6454/*ROM*/ + i * 4);
    self->data[dst_off] = in[i];
  }
}
