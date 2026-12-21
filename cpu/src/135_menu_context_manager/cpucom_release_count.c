/* CpucomReleaseCount (DAT_105a6e64, 0x08 B, 10 methods) — Companion CPUCOM Packet 'R' (RELEASE COUNT, 4-byte shutter count). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_release_count.h"

/* @k10d cpucom_release_count_new @ 0x104601c4
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6e64; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6e64 (vtable 0x105a6e64, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6e64; returns param_1
 * @end */
CpucomReleaseCount *cpucom_release_count_new(CpucomReleaseCount *self)
{
  if ((self != NULL) ||
      (self = (CpucomReleaseCount *)heap_alloc((void *)sizeof(CpucomReleaseCount)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6e64/*ROM*/;
    for (i = 0; i < 4; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_release_count_delete @ 0x1046020a
 * name: verified (structural evidence: stores vtable 0x105a6e64 to *this; heap_free(this) under (param_2 & 1))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6e64 (vtable 0x105a6e64): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6e64 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_release_count_delete(CpucomReleaseCount *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6e64/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_release_count_get_field @ 0x10460240
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * @end */
uint cpucom_release_count_get_field(CpucomReleaseCount *self)
{
  return cpucom_packet_pack_u32((CpucomPacketBase *)self, (uint)self->data[3], (uint)self->data[2],
      (uint)self->data[1], self->data[0]);
}

/* @k10d cpucom_release_count_has_field @ 0x10460268
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_release_count_has_field(CpucomReleaseCount *self)
{
  return ((self->data[3] != 0) || (self->data[2] != 0) ||
          (self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
}

/* @k10d cpucom_release_count_copy_out @ 0x10460292
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_release_count_copy_out(CpucomReleaseCount *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 4;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_release_count_data_ptr @ 0x104602a0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_release_count_data_ptr(CpucomReleaseCount *self)
{
  return self->data;
}

/* @k10d cpucom_release_count_mask_byte @ 0x104602a4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_release_count_mask_byte(CpucomReleaseCount *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_release_count_test_bits @ 0x104602b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_release_count_test_bits(CpucomReleaseCount *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_release_count_copy_in @ 0x104602c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_release_count_get_field 0x10460240)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_release_count_copy_in(CpucomReleaseCount *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 4;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_release_count_get_value @ 0x104602ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_release_count_get_value(CpucomReleaseCount *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[2].fn((int)self + (int)vt[2].adj, 0);
}
