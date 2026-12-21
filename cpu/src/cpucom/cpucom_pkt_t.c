/* CpucomPktT (DAT_105a6b94, 0x24 B, 9 methods) — Companion CPUCOM Packet 'T' (32-byte payload: 16 x 16-bit big-endian channels, table 0x105a6044). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_t.h"

/* @k10d cpucom_pkt_t_new @ 0x1045f658
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105a6b94; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6b94 (vtable 0x105a6b94, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105a6b94; returns param_1
 * @end */
CpucomPktT *cpucom_pkt_t_new(CpucomPktT *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktT *)heap_alloc((void *)sizeof(CpucomPktT)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6b94/*ROM*/;
    for (i = 0; i < 32; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pkt_t_delete @ 0x1045f6b4
 * name: verified (structural evidence: stores vtable 0x105a6b94 to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6b94 (vtable 0x105a6b94): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6b94 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_t_delete(CpucomPktT *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6b94/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_t_get_field @ 0x1045f6ea
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 133_settings_manager (unit names are model-proposed)
 * @end */
uint cpucom_pkt_t_get_field(CpucomPktT *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a6044/*ROM*/);
  ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[byte_off + 1], (ushort)self->data[byte_off]);
  return (uint)val;
}

/* @k10d cpucom_pkt_t_has_field @ 0x1045f712
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_t_get_field 0x1045f6ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_pkt_t_has_field(CpucomPktT *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a6044/*ROM*/);
  return ((self->data[byte_off + 1] != 0) || (self->data[byte_off] != 0)) ? 1u : 0u;
}

/* @k10d cpucom_pkt_t_copy_out @ 0x1045f73e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_t_get_field 0x1045f6ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_t_copy_out(CpucomPktT *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 32;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_t_data_ptr @ 0x1045f74c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_t_get_field 0x1045f6ea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_t_data_ptr(CpucomPktT *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_t_mask_byte @ 0x1045f750
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 133_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_t_mask_byte(CpucomPktT *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_t_test_bits @ 0x1045f75c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_t_mask_byte 0x1045f750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_t_test_bits(CpucomPktT *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_t_copy_in @ 0x1045f76c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_t_mask_byte 0x1045f750)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_t_copy_in(CpucomPktT *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 32;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
