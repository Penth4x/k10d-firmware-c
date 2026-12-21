/* CpucomPktX (cls_105a7014, 0x0c B, 9 methods) — Companion CPUCOM Packet 'X' (5-byte bitfield payload, table 0x105a684c). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_x.h"

/* @k10d cpucom_pkt_x_new @ 0x10460b32
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a7014; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a7014 (vtable 0x105a7014, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a7014; returns param_1
 * @end */
CpucomPktX *cpucom_pkt_x_new(CpucomPktX *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktX *)heap_alloc((void *)sizeof(CpucomPktX)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)0x105a7014/*ROM*/;
    int i;
    for (i = 0; i < 5; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pkt_x_delete @ 0x10460b7c
 * name: verified (structural evidence: stores vtable 0x105a7014 to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a7014 (vtable 0x105a7014): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a7014 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_x_delete(CpucomPktX *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)0x105a7014/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_x_get_field @ 0x10460bb2
 * unit: 137_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
int cpucom_pkt_x_get_field(CpucomPktX *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a684c/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a6850/*ROM*/ + row);
  uint8_t shift = *(uint8_t *)(0x105a6851/*ROM*/ + row) & 0x1fu;
  return (int)(uint)(uint8_t)(self->data[byte_off] & mask) >> shift;
}

/* @k10d cpucom_pkt_x_has_field @ 0x10460bd0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_x_has_field(CpucomPktX *self, int field_idx)
{
  int row = field_idx * 8;
  int byte_off = *(int *)(0x105a684c/*ROM*/ + row);
  uint8_t mask = *(uint8_t *)(0x105a6850/*ROM*/ + row);
  return (self->data[byte_off] & mask) != 0;
}

/* @k10d cpucom_pkt_x_copy_out @ 0x10460bee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_x_copy_out(CpucomPktX *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 5;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_x_data_ptr @ 0x10460bfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_x_data_ptr(CpucomPktX *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_x_mask_byte @ 0x10460c00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pkt_x_mask_byte(CpucomPktX *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_x_test_bits @ 0x10460c0c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_x_get_field 0x10460bb2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_x_test_bits(CpucomPktX *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_x_copy_in @ 0x10460c1c
 * unit: 137_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
void cpucom_pkt_x_copy_in(CpucomPktX *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 5;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
