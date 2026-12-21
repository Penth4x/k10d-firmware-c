/* CpucomPintShiftPkt (DAT_105a6b4c, 0x08 B, 9 methods) — Companion CPUCOM Packet 'W' (AF PINT SHIFT [UM], 2-byte signed big-endian payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_pint_shift_pkt.h"

/* @k10d cpucom_pint_shift_pkt_new @ 0x1045f574
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6b4c; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6b4c (vtable 0x105a6b4c, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6b4c; returns param_1
 * @end */
CpucomPintShiftPkt *cpucom_pint_shift_pkt_new(CpucomPintShiftPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomPintShiftPkt *)heap_alloc((void *)sizeof(CpucomPintShiftPkt)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6b4c/*ROM*/;
    for (i = 0; i < 2; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_pint_shift_pkt_delete @ 0x1045f5b2
 * name: verified (structural evidence: stores vtable 0x105a6b4c to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6b4c (vtable 0x105a6b4c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6b4c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_pint_shift_pkt_delete(CpucomPintShiftPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6b4c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_pint_shift_pkt_get_field @ 0x1045f5e8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 133_settings_manager (unit names are model-proposed)
 * @end */
int cpucom_pint_shift_pkt_get_field(CpucomPintShiftPkt *self)
{
  ushort val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)self->data[1], (ushort)self->data[0]);
  return (int)(short)val;
}

/* @k10d cpucom_pint_shift_pkt_has_field @ 0x1045f602
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 26 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_pint_shift_pkt_has_field(CpucomPintShiftPkt *self)
{
  return ((self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
}

/* @k10d cpucom_pint_shift_pkt_copy_out @ 0x1045f61c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pint_shift_pkt_copy_out(CpucomPintShiftPkt *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 2;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_pint_shift_pkt_data_ptr @ 0x1045f62a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_pint_shift_pkt_data_ptr(CpucomPintShiftPkt *self)
{
  return self->data;
}

/* @k10d cpucom_pint_shift_pkt_mask_byte @ 0x1045f62e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_pint_shift_pkt_mask_byte(CpucomPintShiftPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_pint_shift_pkt_test_bits @ 0x1045f63a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_pint_shift_pkt_test_bits(CpucomPintShiftPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_pint_shift_pkt_copy_in @ 0x1045f64a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_pint_shift_pkt_get_field 0x1045f5e8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_pint_shift_pkt_copy_in(CpucomPintShiftPkt *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 2;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
