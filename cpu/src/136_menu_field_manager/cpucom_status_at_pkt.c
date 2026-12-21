/* CpucomStatusAtPkt (DAT_105a6eac, 0x08 B, 9 methods) — Companion CPUCOM Packet '@' (4-byte status flags / 32-bit word, table DAT_105a6638). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_status_at_pkt.h"

/* @k10d cpucom_status_at_pkt_new @ 0x104602ea
 * name: verified (structural evidence: heap_alloc(0x8) when NULL; stores vtable 0x105a6eac; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6eac (vtable 0x105a6eac, 0x8 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x8) when NULL; stores vtable 0x105a6eac; returns param_1
 * @end */
CpucomStatusAtPkt *cpucom_status_at_pkt_new(CpucomStatusAtPkt *self)
{
  if ((self != NULL) ||
      (self = (CpucomStatusAtPkt *)heap_alloc((void *)sizeof(CpucomStatusAtPkt)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6eac/*ROM*/;
    for (i = 0; i < 4; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_status_at_pkt_delete @ 0x10460330
 * name: verified (structural evidence: stores vtable 0x105a6eac to *this; heap_free(this) under (param_2 & 1))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6eac (vtable 0x105a6eac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6eac to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_status_at_pkt_delete(CpucomStatusAtPkt *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6eac/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_status_at_pkt_get_field @ 0x10460366
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 136_menu_field_manager (unit names are model-proposed)
 * @end */
int cpucom_status_at_pkt_get_field(CpucomStatusAtPkt *self, int field_idx)
{
  if (field_idx == 0x1b) {
    return (int)cpucom_packet_pack_u32((CpucomPacketBase *)self, (uint)self->data[3], (uint)self->data[2],
        (uint)self->data[1], self->data[0]);
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a6638/*ROM*/ + row);
    return (int)(uint)(uint8_t)(self->data[byte_off] & DAT_105a663c/*ROM*/[row]) >>
           (DAT_105a663d/*ROM*/[row] & 0x1fu);
  }
}

/* @k10d cpucom_status_at_pkt_has_field @ 0x104603b2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 136_menu_field_manager (unit names are model-proposed)
 * purpose:
 *   Returns 1 if a byte at a table-driven offset in param_1 has a specific bit set, or if
 *   any of four fixed offsets are non-zero when param_2 is 0x1b.
 * summary:
 *   The function takes a base pointer (param_1) and an index (param_2). If param_2 is 0x1b,
 *   it checks if any of four specific bytes (at offsets defined by DAT_105a6638..6650 + 4)
 *   are non-zero. Otherwise, it uses a table at DAT_105a6638 to find a byte offset and a
 *   bitmask, then tests if the byte at that offset has the mask bits set. It returns 1 if
 *   the condition is met, 0 otherwise. No callees are invoked.
 * @end */
uint32_t cpucom_status_at_pkt_has_field(CpucomStatusAtPkt *self, int field_idx)
{
  if (field_idx == 0x1b) {
    return ((self->data[_DAT_105a6650] != 0) ||
            (self->data[_DAT_105a6648] != 0) ||
            (self->data[_DAT_105a6640] != 0) ||
            (self->data[_DAT_105a6638] != 0)) ? 1u : 0u;
  }
  {
    int row = field_idx * 8;
    int byte_off = *(int *)(DAT_105a6638/*ROM*/ + row);
    return ((self->data[byte_off] & DAT_105a663c/*ROM*/[row]) != 0) ? 1u : 0u;
  }
}

/* @k10d cpucom_status_at_pkt_copy_out @ 0x10460420
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_status_at_pkt_copy_out(CpucomStatusAtPkt *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 4;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_status_at_pkt_data_ptr @ 0x1046042e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_status_at_pkt_data_ptr(CpucomStatusAtPkt *self)
{
  return self->data;
}

/* @k10d cpucom_status_at_pkt_mask_byte @ 0x10460432
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_status_at_pkt_mask_byte(CpucomStatusAtPkt *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_status_at_pkt_test_bits @ 0x1046043e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_status_at_pkt_test_bits(CpucomStatusAtPkt *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_status_at_pkt_copy_in @ 0x1046044e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 136_menu_field_manager (address-natural: after cpucom_status_at_pkt_has_field 0x104603b2)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_status_at_pkt_copy_in(CpucomStatusAtPkt *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 4;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
