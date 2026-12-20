#ifndef K10D_EXIF_TAG_FACTORY_BASE_H
#define K10D_EXIF_TAG_FACTORY_BASE_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>

typedef struct ExifTagFactoryBase {
    uint32_t vtable; /* +0x00 (0x105b6a50, pure virtual base) */
} ExifTagFactoryBase;

_Static_assert(sizeof(ExifTagFactoryBase) == 0x04, "ExifTagFactoryBase size");

void exif_tag_factory_base_new(ExifTagFactoryBase *self);
void exif_tag_factory_base_delete(ExifTagFactoryBase *self, uint param_2);

#endif /* K10D_EXIF_TAG_FACTORY_BASE_H */
