/* ---------------------------------------------------------------------------
 * key_record.c — KeyRecord class (vtable 0x105a8a1c, 0x40 bytes, 11 methods)
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "key_record.h"

/* @k10d key_record_new @ 0x1046b092
 * name: verified (structural evidence: heap_alloc(0x40) when NULL; stores vtable 0x105a8a1c; returns param_1)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105a8a1c (vtable 0x105a8a1c, 0x40 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x40) when NULL; stores vtable 0x105a8a1c; returns param_1
 * @end */
KeyRecord *key_record_new(KeyRecord *self)
{
  int i;

  if ((self != (KeyRecord *)0x0) ||
      (self = (KeyRecord *)heap_alloc((void *)sizeof(KeyRecord)),
       self != (KeyRecord *)0x0)) {
    osd_base_new((OsdBase *)self);
    self->vtable = (uint32_t)&DAT_105a8a1c/*ROM*/;
    for (i = 0; i < 15; i++) {
      self->state[i] = 0xff;
      self->newly_asserted[i] = 0;
      self->newly_released[i] = 0;
      self->changed[i] = 0;
    }
  }
  return self;
}

/* @k10d key_record_delete @ 0x1046b120
 * name: verified (structural evidence: stores vtable 0x105a8a1c to *this; heap_free(this) under (param_2 & 1))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a8a1c (vtable 0x105a8a1c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a8a1c to *this; heap_free(this) under (param_2 & 1)
 * @end */
void key_record_delete(KeyRecord *self, uint flags)
{
  if (self != (KeyRecord *)0x0) {
    self->vtable = (uint32_t)&DAT_105a8a1c/*ROM*/;
    osd_base_delete((OsdBase *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d status_item_asserted @ 0x1046b156
 * name: verified (structural evidence: decomp: (~byte & mask) != 0, or (byte & mask) for 0x29/0x2a)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   True when a status item is asserted in the current record; items are active-low except
 *   0x29/0x2a.
 * summary:
 *   VERIFIED: decomp: (~byte & mask) != 0, or (byte & mask) for 0x29/0x2a
 * @end */
uint32_t status_item_asserted(KeyRecord *self, int item_id)
{
  const StatusItemDesc *desc = status_item_location(item_id);

  if ((item_id == 0x29) || (item_id == 0x2a)) {
    return (self->state[desc->byte_offset] & desc->bit_mask) != 0 ? 1U : 0U;
  }
  return (((self->state[desc->byte_offset] ^ 0xffU) & desc->bit_mask) != 0) ? 1U : 0U;
}

/* @k10d status_item_released @ 0x1046b1a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
uint32_t status_item_released(KeyRecord *self, int item_id)
{
  const StatusItemDesc *desc = status_item_location(item_id);

  if ((item_id == 0x29) || (item_id == 0x2a)) {
    return (self->state[desc->byte_offset] & desc->bit_mask) == 0 ? 1U : 0U;
  }
  return (((self->state[desc->byte_offset] ^ 0xffU) & desc->bit_mask) == 0) ? 1U : 0U;
}

/* @k10d status_item_newly_asserted @ 0x1046b1ee
 * name: verified (structural evidence: decomp)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   True when a status item became asserted in the latest update (record +0x13).
 * summary:
 *   VERIFIED: decomp
 * @end */
bool status_item_newly_asserted(KeyRecord *self, uint32_t item_id)
{
  const StatusItemDesc *desc = status_item_location((int)item_id);
  return (self->newly_asserted[desc->byte_offset] & desc->bit_mask) != 0;
}

/* @k10d status_item_newly_released @ 0x1046b212
 * name: verified (structural evidence: decomp)
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   True when a status item was released in the latest update (record +0x22).
 * summary:
 *   VERIFIED: decomp
 * @end */
bool status_item_newly_released(KeyRecord *self, uint32_t item_id)
{
  const StatusItemDesc *desc = status_item_location((int)item_id);
  return (self->newly_released[desc->byte_offset] & desc->bit_mask) != 0;
}

/* @k10d status_item_changed @ 0x1046b236
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
bool status_item_changed(KeyRecord *self, uint32_t item_id)
{
  const StatusItemDesc *desc = status_item_location((int)item_id);
  return (self->changed[desc->byte_offset] & desc->bit_mask) != 0;
}

/* @k10d extract_status_bitfield @ 0x1046b25a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * @end */
int extract_status_bitfield(KeyRecord *self, uint32_t item_id)
{
  int val;
  const StatusItemDesc *desc = status_item_location((int)item_id);

  switch (item_id) {
  case 7:
  case 8:
  case 0x16:
  case 0x19:
  case 0x1a:
  case 0x20:
  case 0x2e:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
    val = (int)((uint)(self->state[desc->byte_offset] & desc->bit_mask)) >>
          (desc->bit_shift & 0x1f);
    break;
  case 0x29:
  case 0x2a:
    val = (int)(signed char)(self->state[desc->byte_offset] & desc->bit_mask);
    break;
  default:
    val = (int)(((uint)self->state[desc->byte_offset] ^ 0xffffffffU) &
                (uint)desc->bit_mask) >> (desc->bit_shift & 0x1f);
    break;
  }
  return val;
}

/* @k10d status_item_location @ 0x1046b2c0
 * name: verified (structural evidence: decomp; tables decoded (e.g. item 0x15 = byte 3 mask 0x10 = OK))
 * unit: 148_bayer_decode_driver (unit names are model-proposed)
 * purpose:
 *   Returns the (byte offset, mask) descriptor of a status item: items < 0x2b from table
 *   0x105a686c, others from 0x105a89dc.
 * summary:
 *   VERIFIED: decomp; tables decoded (e.g. item 0x15 = byte 3 mask 0x10 = OK)
 * @end */
const StatusItemDesc *status_item_location(int item_id)
{
  uintptr_t base;
  int offset;

  if (item_id < 0x2b) {
    base = 0x105a686c/*ROM*/;
    offset = item_id << 3;
  }
  else {
    base = 0x105a89dc/*ROM*/;
    offset = (item_id - 0x2b) * 8;
  }
  return (const StatusItemDesc *)(base + (uintptr_t)offset);
}

/* @k10d key_record_copy_newly_asserted @ 0x1046b2ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 148_bayer_decode_driver (address-natural: after status_item_location 0x1046b2c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void key_record_copy_newly_asserted(KeyRecord *self, uint8_t *dst)
{
  int i = 0xf;
  do {
    i = i - 1;
    dst[i] = self->newly_asserted[i];
  } while (i != 0);
}

/* @k10d key_record_store @ 0x1046b38a
 * name: catalog (key_record_store) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 148_bayer_decode_driver (address-natural: after status_item_location 0x1046b2c0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void key_record_store(KeyRecord *self, const uint8_t *state_src,
                      const uint8_t *asserted_src,
                      const uint8_t *released_src,
                      const uint8_t *changed_src)
{
  int i;

  i = 0xf;
  do {
    i = i - 1;
    self->state[i] = state_src[i];
  } while (i != 0);
  i = 0xf;
  do {
    i = i - 1;
    self->newly_asserted[i] = asserted_src[i];
  } while (i != 0);
  i = 0xf;
  do {
    i = i - 1;
    self->newly_released[i] = released_src[i];
  } while (i != 0);
  i = 0xf;
  do {
    i = i - 1;
    self->changed[i] = changed_src[i];
  } while (i != 0);
}
