/* CpucomStrobePreAch (DAT_105a6dd4, 0x14 B, 9 methods) — Companion CPUCOM Packet 'K' (STROBE PRE-ACH RAMDUMP, 16-byte raw payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_strobe_pre_ach.h"

/* @k10d cpucom_strobe_pre_ach_new @ 0x1045fff8
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6dd4; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6dd4 (vtable 0x105a6dd4, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6dd4; returns param_1
 * @end */
CpucomStrobePreAch *cpucom_strobe_pre_ach_new(CpucomStrobePreAch *self)
{
  if ((self != NULL) ||
      (self = (CpucomStrobePreAch *)heap_alloc((void *)sizeof(CpucomStrobePreAch)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6dd4/*ROM*/;
    for (i = 0; i < 16; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_strobe_pre_ach_delete @ 0x10460054
 * name: verified (structural evidence: stores vtable 0x105a6dd4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6dd4 (vtable 0x105a6dd4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6dd4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_strobe_pre_ach_delete(CpucomStrobePreAch *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6dd4/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_strobe_pre_ach_get_field @ 0x1046008a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_delete 0x10460054)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_strobe_pre_ach_get_field(CpucomStrobePreAch *self, int index)
{
  return self->data[index];
}

/* @k10d cpucom_strobe_pre_ach_has_field @ 0x10460092
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_delete 0x10460054)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_strobe_pre_ach_has_field(CpucomStrobePreAch *self, int index)
{
  return self->data[index] != 0;
}

/* @k10d cpucom_strobe_pre_ach_copy_out @ 0x104600a2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_delete 0x10460054)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_pre_ach_copy_out(CpucomStrobePreAch *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 16;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_strobe_pre_ach_data_ptr @ 0x104600b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_delete 0x10460054)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_strobe_pre_ach_data_ptr(CpucomStrobePreAch *self)
{
  return self->data;
}

/* @k10d cpucom_strobe_pre_ach_mask_byte @ 0x104600b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads a byte from a buffer at a computed offset and returns it masked with a provided
 *   bitmask.
 * summary:
 *   The function takes a base pointer, an integer offset, and a byte mask. It calculates
 *   the address as base + offset + 4, reads the byte at that location, and performs a
 *   bitwise AND with the mask. It returns the resulting masked byte value. No other side
 *   effects or memory writes occur.
 * @end */
uint8_t cpucom_strobe_pre_ach_mask_byte(CpucomStrobePreAch *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_strobe_pre_ach_test_bits @ 0x104600c0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_mask_byte 0x104600b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_strobe_pre_ach_test_bits(CpucomStrobePreAch *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_strobe_pre_ach_copy_in @ 0x104600d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_ach_mask_byte 0x104600b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_pre_ach_copy_in(CpucomStrobePreAch *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 16;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
