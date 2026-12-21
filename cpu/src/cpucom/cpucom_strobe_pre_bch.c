/* CpucomStrobePreBch (DAT_105a6e1c, 0x14 B, 9 methods) — Companion CPUCOM Packet 'L' (STROBE PRE-BCH RAMDUMP, 16-byte raw payload). */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "cpucom_packet_base.h"
#include "cpucom_strobe_pre_bch.h"

/* @k10d cpucom_strobe_pre_bch_new @ 0x104600de
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105a6e1c; returns param_1)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a6e1c (vtable 0x105a6e1c, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105a6e1c; returns param_1
 * @end */
CpucomStrobePreBch *cpucom_strobe_pre_bch_new(CpucomStrobePreBch *self)
{
  if ((self != NULL) ||
      (self = (CpucomStrobePreBch *)heap_alloc((void *)sizeof(CpucomStrobePreBch)), self != NULL)) {
    int i;
    cpucom_packet_base_new((CpucomPacketBase *)self);
    self->vtable = (const vtbl_entry *)&DAT_105a6e1c/*ROM*/;
    for (i = 0; i < 16; i++) {
      self->data[i] = 0;
    }
  }
  return self;
}

/* @k10d cpucom_strobe_pre_bch_delete @ 0x1046013a
 * name: verified (structural evidence: stores vtable 0x105a6e1c to *this; heap_free(this) under (param_2 & 1))
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6e1c (vtable 0x105a6e1c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6e1c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void cpucom_strobe_pre_bch_delete(CpucomStrobePreBch *self, uint flags)
{
  if (self != NULL) {
    self->vtable = (const vtbl_entry *)&DAT_105a6e1c/*ROM*/;
    cpucom_packet_base_delete((CpucomPacketBase *)self, 0);
    if ((flags & 1u) != 0) {
      heap_free(self);
    }
  }
}

/* @k10d cpucom_strobe_pre_bch_get_field @ 0x10460170
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t cpucom_strobe_pre_bch_get_field(CpucomStrobePreBch *self, int index)
{
  return self->data[index];
}

/* @k10d cpucom_strobe_pre_bch_has_field @ 0x10460178
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_strobe_pre_bch_has_field(CpucomStrobePreBch *self, int index)
{
  return self->data[index] != 0;
}

/* @k10d cpucom_strobe_pre_bch_copy_out @ 0x10460188
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_pre_bch_copy_out(CpucomStrobePreBch *self, void *dst)
{
  uint8_t *out = (uint8_t *)dst;
  int i = 16;
  do {
    i--;
    out[i] = self->data[i];
  } while (i != 0);
}

/* @k10d cpucom_strobe_pre_bch_data_ptr @ 0x10460196
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_delete 0x1046013a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint8_t *cpucom_strobe_pre_bch_data_ptr(CpucomStrobePreBch *self)
{
  return self->data;
}

/* @k10d cpucom_strobe_pre_bch_mask_byte @ 0x1046019a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 135_menu_context_manager (unit names are model-proposed)
 * purpose:
 *   Reads a byte from memory at (param_1 + param_2 + 4) and returns its bitwise AND with
 *   param_3.
 * summary:
 *   The function performs a single byte load from the address computed as param_1 plus
 *   param_2 plus 4. It then applies a bitwise AND mask using param_3 and returns the
 *   result. No other side effects or callees are present.
 * @end */
uint8_t cpucom_strobe_pre_bch_mask_byte(CpucomStrobePreBch *self, int offset, uint8_t mask)
{
  return self->data[offset] & mask;
}

/* @k10d cpucom_strobe_pre_bch_test_bits @ 0x104601a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_mask_byte 0x1046019a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
bool cpucom_strobe_pre_bch_test_bits(CpucomStrobePreBch *self, int offset, uint8_t mask)
{
  return (self->data[offset] & mask) != 0;
}

/* @k10d cpucom_strobe_pre_bch_copy_in @ 0x104601b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after cpucom_strobe_pre_bch_mask_byte 0x1046019a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void cpucom_strobe_pre_bch_copy_in(CpucomStrobePreBch *self, const void *src)
{
  const uint8_t *in = (const uint8_t *)src;
  int i = 16;
  do {
    i--;
    self->data[i] = in[i];
  } while (i != 0);
}
