/* CpucomAfPintPkt (DAT_105a6cb4, 0x08 B, 9 methods) — Companion CPUCOM Packet 'V' (AF PINT: [0]=ICCD PINT [UM], [1]=OBJ 2M [MM], 4-byte payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_af_pint_pkt.h"

/* @k10d cpucom_af_pint_pkt_new @ 0x1045faa4
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6cb4; returns param_1)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6cb4 (vtable 0x105a6cb4, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6cb4; returns param_1
 * @end */
CpucomAfPintPkt *cpucom_af_pint_pkt_new(CpucomAfPintPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomAfPintPkt *)heap_alloc((void *)sizeof(CpucomAfPintPkt)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6cb4/*ROM*/;
    for (i = 0; i < 4; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_af_pint_pkt_delete @ 0x1045faea
 * name: verified (structural evidence: stores vtable 0x105a6cb4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6cb4 (vtable 0x105a6cb4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6cb4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_af_pint_pkt_delete(CpucomAfPintPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6cb4/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_af_pint_pkt_get_field @ 0x1045fb20
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 133_settings_manager (unit names are model-proposed)
 * purpose:
 *   Selects a 16-bit value from one of two byte pairs in an object based on an index and
 *   passes it to a helper.
 * summary:
 *   The function branches on param_2: if 0 it reads bytes at offsets 4 and 5 of param_1, if
 *   1 it reads bytes at offsets 6 and 7, otherwise it returns 0. The high and low bytes are
 *   passed to cpucom_packet_pack_u16 along with the object pointer, and the 16-bit
 *   result is returned. It is virtual slot 2 of a small 8-byte class, suggesting it exposes
 *   one of two stored 16-bit fields.
 * @end */
int cpucom_af_pint_pkt_get_field(CpucomAfPintPkt *self, int index)
{
  uint8_t lo;
  uint8_t hi;
  ushort val = 0;

  if (index == 0) {
    lo = self->data[1];
    hi = self->data[0];
    val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)lo, (ushort)hi);
  } else if (index == 1) {
    lo = self->data[3];
    hi = self->data[2];
    val = cpucom_packet_pack_u16((CpucomPacketBase *)self, (ushort)lo, (ushort)hi);
  }
  return (int)(short)val;
}

/* @k10d cpucom_af_pint_pkt_has_field @ 0x1045fb5a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t cpucom_af_pint_pkt_has_field(CpucomAfPintPkt *self, int index)
{
  if (index == 0) {
    return ((self->data[1] != 0) || (self->data[0] != 0)) ? 1u : 0u;
  }
  if (index == 1) {
    return ((self->data[3] != 0) || (self->data[2] != 0)) ? 1u : 0u;
  }
  return 0u;
}

/* @k10d cpucom_af_pint_pkt_copy_out @ 0x1045fb9a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_af_pint_pkt_copy_out(CpucomAfPintPkt *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 4;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_af_pint_pkt_data_ptr @ 0x1045fba8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_af_pint_pkt_data_ptr(CpucomAfPintPkt *self)
{
  return self->data;
}

/* @k10d cpucom_af_pint_pkt_mask_byte @ 0x1045fbac
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_af_pint_pkt_mask_byte(CpucomAfPintPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_af_pint_pkt_test_bits @ 0x1045fbb8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_af_pint_pkt_test_bits(CpucomAfPintPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_af_pint_pkt_copy_in @ 0x1045fbc8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 133_settings_manager (address-natural: after cpucom_af_pint_pkt_get_field 0x1045fb20)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_af_pint_pkt_copy_in(CpucomAfPintPkt *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 4;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
