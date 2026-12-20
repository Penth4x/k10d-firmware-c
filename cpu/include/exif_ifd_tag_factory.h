#ifndef K10D_EXIF_IFD_TAG_FACTORY_H
#define K10D_EXIF_IFD_TAG_FACTORY_H

#include "frv_intrinsics.h"
#include "structs.h"
#include "exif_tag_factory_base.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifIfdTagFactory {
    ExifTagFactoryBase base; /* +0x00 (vtable = 0x105b69b0) */
    void *interop_factory;   /* +0x04 (0xa005 sub-IFD factory) */
} ExifIfdTagFactory;

_Static_assert(sizeof(ExifIfdTagFactory) == 0x08, "ExifIfdTagFactory size");
_Static_assert(offsetof(ExifIfdTagFactory, interop_factory) == 0x04, "ExifIfdTagFactory.interop_factory");

ExifIfdTagFactory *exif_ifd_tag_factory_get_instance(void);
uint32_t exif_ifd_tag_factory_is_ready(void);
void exif_ifd_tag_factory_create_tag_raw(ExifIfdTagFactory *self, uint32_t param_2, uint32_t param_3, int param_4, uint32_t param_5);
uint32_t exif_ifd_tag_factory_create_tag(ExifIfdTagFactory *self, int param_2);
bool exif_ifd_tag_factory_is_subifd_tag(ExifIfdTagFactory *self, int param_2);
bool exif_ifd_tag_factory_is_makernote_tag(ExifIfdTagFactory *self, int param_2);
uint32_t exif_ifd_tag_factory_get_subifd_id(ExifIfdTagFactory *self, int param_2);
bool exif_ifd_tag_factory_set_subifd_factory(ExifIfdTagFactory *self, int param_2, void *param_3);
uint32_t exif_ifd_tag_factory_get_subifd_factory(ExifIfdTagFactory *self, int param_2);
uint exif_ifd_tag_factory_create_interop_tag(ExifIfdTagFactory *self, int param_2);
uint exif_ifd_tag_factory_create_tag_8xxx(ExifIfdTagFactory *self, int param_2);
uint exif_ifd_tag_factory_create_tag_9xxx(ExifIfdTagFactory *self, int param_2);
uint exif_ifd_tag_factory_create_tag_axxx(ExifIfdTagFactory *self, int param_2);
ExifIfdTagFactory *exif_ifd_tag_factory_new(ExifIfdTagFactory *self);
void exif_ifd_tag_factory_delete(ExifIfdTagFactory *self, uint param_2);

#endif /* K10D_EXIF_IFD_TAG_FACTORY_H */
