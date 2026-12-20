/* ---------------------------------------------------------------------------
 * exif_image_slot_table.h — ExifImageSlotTable (0x18 bytes: 4-slot sub-image descriptor table for EXIF writers), 5 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IMAGE_SLOT_TABLE_H
#define EXIF_IMAGE_SLOT_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifImageSlotTable {
  void *photo_info;      /* +0x00: ExifPhotoInfo * (vtable @+0x11c) */
  uint32_t capture_meta; /* +0x04: capture metadata pointer */
  void *slots[4];        /* +0x08..+0x17: sub-image slots [0..3] */
} ExifImageSlotTable;

_Static_assert(sizeof(ExifImageSlotTable) == 0x18, "ExifImageSlotTable size");
_Static_assert(offsetof(ExifImageSlotTable, slots) == 0x08, "slots offset");

ExifImageSlotTable *exif_image_slot_table_new(ExifImageSlotTable *self);
void exif_image_slot_table_delete(ExifImageSlotTable *self, uint flags);
void exif_image_slot_table_clear(ExifImageSlotTable *self);
void exif_image_slot_table_set_slot(ExifImageSlotTable *self, int index, void *entry);
uint32_t exif_image_slot_table_get_slot(ExifImageSlotTable *self, int index);

#endif /* EXIF_IMAGE_SLOT_TABLE_H */
