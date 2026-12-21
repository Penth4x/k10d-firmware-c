/* CpucomPktM (DAT_105a6bdc, 0x24 B, 9 methods) — Companion CPUCOM Packet 'M' (32-byte payload: 16 x 16-bit big-endian channels, table 0x105a60c4). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pkt_m.h"

/* @k10d cpucom_pkt_m_new @ 0x1045f77a
 * name: verified (structural evidence: heap_alloc(0x24) when NULL; stores vtable 0x105a6bdc; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6bdc (vtable 0x105a6bdc, 0x24 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x24) when NULL; stores vtable 0x105a6bdc; returns param_1
 * @end */
CpucomPktM *cpucom_pkt_m_new(CpucomPktM *self)
{
  if ((self != NULL) ||
      (self = (CpucomPktM *)heap_alloc((void *)sizeof(CpucomPktM)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6bdc/*ROM*/;
    for (i = 0; i < 32; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pkt_m_delete @ 0x1045f7d6
 * name: verified (structural evidence: stores vtable 0x105a6bdc to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6bdc (vtable 0x105a6bdc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6bdc to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pkt_m_delete(CpucomPktM *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6bdc/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pkt_m_get_field @ 0x1045f80c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads two bytes from an object at an offset stored in a global table and passes them to
 *   a helper.
 * summary:
 *   The function indexes a global array of 4-byte entries at param_2 to get an offset. It
 *   adds this offset to the object pointer param_1 and reads two consecutive bytes (at
 *   offset+5 and offset+4) as unsigned shorts. These two values are passed as arguments to
 *   cpucom_packet_pack_u16 along with the object pointer. The function is virtual
 *   slot 2 of class cls_105a6bdc.
 * @end */
uint cpucom_pkt_m_get_field(CpucomPktM *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a60c4/*ROM*/);
  ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[byte_off + 1], (ushort)self->data[byte_off]);
  return (uint)val;
}

/* @k10d cpucom_pkt_m_has_field @ 0x1045f834
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_m_get_field 0x1045f80c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_pkt_m_has_field(CpucomPktM *self, int field_idx)
{
  int byte_off = *(int *)(field_idx * 8 + 0x105a60c4/*ROM*/);
  return ((self->data[byte_off + 1] != 0) || (self->data[byte_off] != 0)) ? 1u : 0u;
}

/* @k10d cpucom_pkt_m_copy_out @ 0x1045f860
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_m_get_field 0x1045f80c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_m_copy_out(CpucomPktM *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 32;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pkt_m_data_ptr @ 0x1045f86e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_m_get_field 0x1045f80c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pkt_m_data_ptr(CpucomPktM *self)
{
  return self->data;
}

/* @k10d cpucom_pkt_m_mask_byte @ 0x1045f872
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 133_settings_manager (unit names are model-proposed)
 * @end */
uint8_t cpucom_pkt_m_mask_byte(CpucomPktM *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pkt_m_test_bits @ 0x1045f87e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_m_mask_byte 0x1045f872)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pkt_m_test_bits(CpucomPktM *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pkt_m_copy_in @ 0x1045f88e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pkt_m_mask_byte 0x1045f872)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pkt_m_copy_in(CpucomPktM *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 32;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
