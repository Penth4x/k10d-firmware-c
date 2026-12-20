/* ---------------------------------------------------------------------------
 * exif_image_slot_table.h — ExifImageSlotTable (0x18 bytes: 4-slot sub-image descriptor table for EXIF writers), 5 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_IMAGE_SLOT_TABLE_H
#define EXIF_IMAGE_SLOT_TABLE_H

#include "frv_intrinsics.h"
#include "structs.h"

uint32_t * exif_image_slot_table_new(uint32_t *param_1);
void exif_image_slot_table_delete(void *param_1,uint param_2);
void exif_image_slot_table_clear(int *param_1);
void exif_image_slot_table_set_slot(int param_1,int param_2,void *param_3);
uint32_t exif_image_slot_table_get_slot(void *param_1,int param_2);

#endif /* EXIF_IMAGE_SLOT_TABLE_H */
