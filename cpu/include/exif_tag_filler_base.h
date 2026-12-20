/* ---------------------------------------------------------------------------
 * exif_tag_filler_base.h — ExifTagFillerBase (cls_105b6320, 0x08 bytes: abstract EXIF tag filler base), 9 functions
 * --------------------------------------------------------------------------- */
#ifndef EXIF_TAG_FILLER_BASE_H
#define EXIF_TAG_FILLER_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifTagFillerBase {
  void *source;    /* +0x00: image descriptor / ExifImageSlotTable * */
  uint32_t vtable; /* +0x04: 0x105b6320 */
} ExifTagFillerBase;

_Static_assert(sizeof(ExifTagFillerBase) == 0x08, "ExifTagFillerBase size");
_Static_assert(offsetof(ExifTagFillerBase, vtable) == 0x04, "vtable offset");

void exif_tag_filler_base_new(ExifTagFillerBase *self);
void exif_tag_filler_base_delete(ExifTagFillerBase *self, uint flags);
uint32_t exif_tag_filler_base_init(void);
uint32_t exif_tag_filler_base_prepare(void);
uint32_t exif_tag_filler_base_reset(uint32_t param_1);
uint32_t exif_tag_filler_base_bind(void);
void exif_tag_filler_base_set_source(ExifTagFillerBase *self, void *source);
void *exif_tag_filler_base_get_source(ExifTagFillerBase *self);
bool exif_tag_filler_base_has_source(ExifTagFillerBase *self);

#endif /* EXIF_TAG_FILLER_BASE_H */
