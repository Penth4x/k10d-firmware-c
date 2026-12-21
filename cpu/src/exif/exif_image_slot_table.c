/* ---------------------------------------------------------------------------
 * exif_image_slot_table.c — ExifImageSlotTable (0x18 bytes: 4-slot sub-image descriptor table for EXIF writers), 5 functions
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "exif_image_slot_table.h"

/* @k10d exif_image_slot_table_new @ 0x104a29dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
ExifImageSlotTable *exif_image_slot_table_new(ExifImageSlotTable *self)

{
  if ((self != (ExifImageSlotTable *)0x0) ||
     (self = (ExifImageSlotTable *)heap_alloc((void *)sizeof(ExifImageSlotTable)), self != (ExifImageSlotTable *)0x0)) {
    self->photo_info = (void *)0x0;
    self->capture_meta = 0;
    exif_image_slot_table_clear(self);
  }
  return self;
}

/* @k10d exif_image_slot_table_delete @ 0x104a2a0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 206_settings_registry (unit names are model-proposed)
 * @end */
void exif_image_slot_table_delete(ExifImageSlotTable *self, uint flags)

{
  if ((self != (ExifImageSlotTable *)0x0) && ((flags & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}

/* @k10d exif_image_slot_table_clear @ 0x104a2a24
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Invokes virtual slot 2 on an object pointer stored at offset 0x11c of param_1, then
 *   zeroes param_1 fields 1 through 5.
 * summary:
 *   The function reads an object pointer from param_1[0]. If non-null, it performs a
 *   Cfront-style virtual call to slot 2 (offset 0x14) of the vtable at that object, passing
 *   a this-adjusted pointer. It then unconditionally clears the next five integer fields of
 *   param_1. No other callees or MMIO operations are present.
 * @end */
void exif_image_slot_table_clear(ExifImageSlotTable *self)

{
  int iVar1;
  
  iVar1 = (int)(uintptr_t)self->photo_info;
  if (iVar1 != 0) {
    (((vtbl_entry*)(*(int *)(iVar1 + 0x11c)))[2].fn)
              (((vtbl_entry*)(*(int *)(iVar1 + 0x11c)))[2].adj + iVar1);
  }
  self->capture_meta = 0;
  self->slots[0] = (void *)0x0;
  self->slots[1] = (void *)0x0;
  self->slots[2] = (void *)0x0;
  self->slots[3] = (void *)0x0;
  return;
}

/* @k10d exif_image_slot_table_set_slot @ 0x104a2a66
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Stores a pointer into a 4-element array at a validated index.
 * summary:
 *   Checks that param_2 is between 0 and 3 inclusive. If valid, writes param_3 to the
 *   memory location at param_1 + 8 + param_2 * 4. No callees are invoked. The role of the
 *   specific array or pointer type is not determinable from the pseudocode alone.
 * @end */
void exif_image_slot_table_set_slot(ExifImageSlotTable *self, int index, void *entry)

{
  if ((-1 < index) && (index < 4)) {
    self->slots[index] = entry;
  }
  return;
}

/* @k10d exif_image_slot_table_get_slot @ 0x104a2a78
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 206_settings_registry (unit names are model-proposed)
 * purpose:
 *   Returns the 4-byte field at offset 8 + index*4 from a structure, or 0 if index is out
 *   of range 0-3.
 * summary:
 *   Takes a pointer (param_1) and an index (param_2). If the index is between 0 and 3
 *   inclusive, it dereferences the 4-byte value at param_1 + 8 + index*4 and returns it.
 *   Otherwise it returns 0. No callees are invoked. The callers are unnamed, so the
 *   specific data structure being indexed is not determinable from this function alone.
 * @end */
uint32_t exif_image_slot_table_get_slot(ExifImageSlotTable *self, int index)

{
  uint32_t uVar1;
  
  if ((index < 0) || (3 < index)) {
    uVar1 = 0;
  }
  else {
    uVar1 = (uint32_t)(uintptr_t)self->slots[index];
  }
  return uVar1;
}
