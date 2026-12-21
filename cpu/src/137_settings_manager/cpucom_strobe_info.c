/* CpucomStrobeInfo (cls_105a6ef4, 0x20 B, 10 methods) — Companion CPUCOM Packet 'G'/'I' (STROBE INFO, 27-byte payload + 11-byte delta scatter). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_strobe_info.h"

/* @k10d cpucom_strobe_info_new @ 0x1046045c
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105a6ef4; returns param_1)
 * unit: 136_menu_field_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6ef4 (vtable 0x105a6ef4, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105a6ef4; returns param_1
 * @end */
CpucomStrobeInfo *cpucom_strobe_info_new(CpucomStrobeInfo *self)
{
  if ((self != NULL) ||
      (self = (CpucomStrobeInfo *)heap_alloc((void *)sizeof(CpucomStrobeInfo)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6ef4/*ROM*/;
    int i;
    for (i = 0; i < 27; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_strobe_info_delete @ 0x104604b2
 * name: verified (structural evidence: stores vtable 0x105a6ef4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 136_menu_field_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6ef4 (vtable 0x105a6ef4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6ef4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_strobe_info_delete(CpucomStrobeInfo *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6ef4/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_strobe_info_get_field @ 0x104604e8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a bitfield from a struct member using a descriptor table, with special
 *   handling for two field indices.
 * summary:
 *   The function uses param_2 as an index into a descriptor table at DAT_105a6718. For
 *   indices 0xc and 0xd, it calls cpucom_packet_pack_u16 with two bytes from the
 *   struct. For other indices, it reads a byte from the struct at an offset defined by the
 *   table, masks it with a mask from the table, and shifts it right by a shift amount from
 *   the table. It returns the extracted value.
 * @end */
int cpucom_strobe_info_get_field(CpucomStrobeInfo *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(DAT_105a6718/*ROM*/ + row);
  if ((field_idx == 0xc) || (field_idx == 0xd)) {
    ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[byte_off + 1], (ushort)self->data[byte_off]);
    return (int)(uint)val;
  }
  return (int)(uint)(uint8_t)(self->data[byte_off] & DAT_105a671c/*ROM*/[row]) >>
         (DAT_105a671d/*ROM*/[row] & 0x1fu);
}

/* @k10d cpucom_strobe_info_has_field @ 0x10460538
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 82 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_get_field 0x104604e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_strobe_info_has_field(CpucomStrobeInfo *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(DAT_105a6718/*ROM*/ + row);
  if ((field_idx == 0xc) || (field_idx == 0xd)) {
    return ((self->data[byte_off + 1] != 0) || (self->data[byte_off] != 0)) ? 1u : 0u;
  }
  return ((self->data[byte_off] & DAT_105a671c/*ROM*/[row]) != 0) ? 1u : 0u;
}

/* @k10d cpucom_strobe_info_copy_out @ 0x1046058a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_has_field 0x10460538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_info_copy_out(CpucomStrobeInfo *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 27;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_strobe_info_data_ptr @ 0x10460598
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_has_field 0x10460538)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_strobe_info_data_ptr(CpucomStrobeInfo *self)
{
  return self->data;
}

/* @k10d cpucom_strobe_info_mask_byte @ 0x1046059c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_strobe_info_mask_byte(CpucomStrobeInfo *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_strobe_info_test_bits @ 0x104605a8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_mask_byte 0x1046059c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_strobe_info_test_bits(CpucomStrobeInfo *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_strobe_info_copy_in @ 0x104605b8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_strobe_info_mask_byte 0x1046059c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_info_copy_in(CpucomStrobeInfo *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 27;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_strobe_info_apply_delta @ 0x104605c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
void cpucom_strobe_info_apply_delta(CpucomStrobeInfo *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i;
  for (i = 0; i < 11; i++) {
    int byte_off = *(int *)(DAT_105a6820/*ROM*/ + i * 4);
    self->data[byte_off] = in[i];
  }
}
