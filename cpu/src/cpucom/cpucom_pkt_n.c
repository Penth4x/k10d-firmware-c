/* CpucomPktN (cls_105a6f84, 0x0c B, 21 methods) — Companion CPUCOM Packet 'N' (8-byte status payload + 12 field-accessor helpers). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_n.h"

/* @k10d cpucom_pkt_n_new @ 0x104606de
 * name: verified (structural evidence: heap_alloc(0xc) when NULL; stores vtable 0x105a6f84; returns param_1)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6f84 (vtable 0x105a6f84, 0xc bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0xc) when NULL; stores vtable 0x105a6f84; returns param_1
 * @end */
CpucomPktN *cpucom_pkt_n_new(CpucomPktN *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktN *)heap_alloc((void *)sizeof(CpucomPktN)), self != NULL)) {
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6f84/*ROM*/;
    int i;
    for (i = 0; i < 8; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pkt_n_delete @ 0x1046073a
 * name: verified (structural evidence: stores vtable 0x105a6f84 to *this; heap_free(this) under (param_2 & 1))
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6f84 (vtable 0x105a6f84): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6f84 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_n_delete(CpucomPktN *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6f84/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_n_get_field @ 0x10460770
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 137_settings_manager (unit names are model-proposed)
 * purpose:
 *   Extracts a numeric field from a byte array based on a selector index.
 * summary:
 *   The function takes a pointer to a byte array and a selector (param_2). Depending on the
 *   selector, it reads one or two bytes from specific offsets (4-11) and either returns
 *   them directly, extracts bit fields (e.g., bits 5-7 or 0-4 of byte 10), or passes them
 *   to helper functions cpucom_packet_pack_u16 and cpucom_packet_pack_u32. It acts as
 *   a getter for various fields within a 12-byte structure.
 * @end */
uint cpucom_pkt_n_get_field(CpucomPktN *self, uint32_t field_idx)
{
  switch (field_idx) {
  case 0:
    return (uint)cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[1], (ushort)self->data[0]);
  case 1:
    return (uint)cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[3], (ushort)self->data[2]);
  case 2:
    return cpucom_packet_pack_u32((CpucomPacketBase *)self, (uint)self->data[3], (uint)self->data[2], (uint)self->data[1], self->data[0]);
  case 3:
    return (uint)cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[5], (ushort)self->data[4]);
  case 4:
    return (uint)((int)(self->data[6] & 0xe0u) >> 5);
  case 5:
    return (uint)(self->data[6] & 0x1fu);
  case 6:
    return (uint)self->data[6];
  case 7:
    return (uint)self->data[7];
  default:
    return 0u;
  }
}

/* @k10d cpucom_pkt_n_has_field @ 0x1046080c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 204 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_pkt_n_has_field(CpucomPktN *self, uint32_t field_idx)
{
  switch (field_idx) {
  case 0:
    return ((self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
  case 1:
    return ((self->data[3] != 0) || (self->data[2] != 0)) ? 1u : 0u;
  case 2:
    return ((self->data[3] != 0) || (self->data[2] != 0) ||
            (self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
  case 3:
    return ((self->data[5] != 0) || (self->data[4] != 0)) ? 1u : 0u;
  case 4:
    return ((self->data[6] & 0xe0u) != 0) ? 1u : 0u;
  case 5:
    return ((self->data[6] & 0x1fu) != 0) ? 1u : 0u;
  case 6:
    return (self->data[6] != 0) ? 1u : 0u;
  case 7:
    return (self->data[7] != 0) ? 1u : 0u;
  default:
    return 0u;
  }
}

/* @k10d cpucom_pkt_n_copy_out @ 0x104608d8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_n_copy_out(CpucomPktN *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 8;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_n_data_ptr @ 0x104608e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_n_data_ptr(CpucomPktN *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_n_mask_byte @ 0x104608ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pkt_n_mask_byte(CpucomPktN *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_n_test_bits @ 0x104608f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_n_test_bits(CpucomPktN *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_n_copy_in @ 0x10460906
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 137_settings_manager (address-natural: after cpucom_pkt_n_get_field 0x10460770)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_n_copy_in(CpucomPktN *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 8;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_n_get_byte0 @ 0x10460914
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_pkt_n_get_byte0(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[6].fn((int)self + (int)vt[6].adj, 0, 0xff);
}

/* @k10d cpucom_pkt_n_get_byte1 @ 0x10460932
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_pkt_n_get_byte1(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[6].fn((int)self + (int)vt[6].adj, 1, 0xff);
}

/* @k10d cpucom_pkt_n_get_word0 @ 0x10460950
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint16_t cpucom_pkt_n_get_word0(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint16_t)vt[2].fn((int)self + (int)vt[2].adj, 0);
}

/* @k10d cpucom_pkt_n_get_byte2 @ 0x1046096e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_pkt_n_get_byte2(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[6].fn((int)self + (int)vt[6].adj, 2, 0xff);
}

/* @k10d cpucom_pkt_n_get_byte3 @ 0x1046098c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_pkt_n_get_byte3(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[6].fn((int)self + (int)vt[6].adj, 3, 0xff);
}

/* @k10d cpucom_pkt_n_get_word1 @ 0x104609aa
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint16_t cpucom_pkt_n_get_word1(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint16_t)vt[2].fn((int)self + (int)vt[2].adj, 1);
}

/* @k10d cpucom_pkt_n_get_u32_0 @ 0x104609c8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint32_t cpucom_pkt_n_get_u32_0(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint32_t)vt[2].fn((int)self + (int)vt[2].adj, 2);
}

/* @k10d cpucom_pkt_n_get_word2 @ 0x104609e4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint16_t cpucom_pkt_n_get_word2(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint16_t)vt[2].fn((int)self + (int)vt[2].adj, 3);
}

/* @k10d cpucom_pkt_n_get_hi3_byte6 @ 0x10460a02
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_n_get_hi3_byte6(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 4);
}

/* @k10d cpucom_pkt_n_get_lo5_byte6 @ 0x10460a20
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_n_get_lo5_byte6(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 5);
}

/* @k10d cpucom_pkt_n_get_byte6 @ 0x10460a3e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_n_get_byte6(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 6);
}

/* @k10d cpucom_pkt_n_get_byte7 @ 0x10460a5c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 137_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_n_get_byte7(CpucomPktN *self)
{
  const vtbl_entry *vt = self->vtable;
  return (uint8_t)vt[2].fn((int)self + (int)vt[2].adj, 7);
}
