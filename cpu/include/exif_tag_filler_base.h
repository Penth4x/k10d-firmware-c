/* ---------------------------------------------------------------------------
 * exif_tag_filler_base.h — ExifTagFillerBase (cls_105b6320, 0x08 bytes: abstract EXIF tag filler base), 9 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_TAG_FILLER_BASE_H
#define EXIF_TAG_FILLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"

void exif_tag_filler_base_new(cls_105b6320 *param_1);
void exif_tag_filler_base_delete(int param_1,uint param_2);
uint32_t exif_tag_filler_base_init(void);
uint32_t exif_tag_filler_base_prepare(void);
uint32_t exif_tag_filler_base_reset(uint32_t param_1);
uint32_t exif_tag_filler_base_bind(void);
void exif_tag_filler_base_set_source(uint32_t *param_1,void *param_2);
uint32_t exif_tag_filler_base_get_source(uint32_t *param_1);
bool exif_tag_filler_base_has_source(int *param_1);

#endif /* EXIF_TAG_FILLER_BASE_H */
