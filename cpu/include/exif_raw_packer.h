#ifndef K10D_EXIF_RAW_PACKER_H
#define K10D_EXIF_RAW_PACKER_H

#include "frv_intrinsics.h"
#include "structs.h"
#include <stddef.h>
#include <stdint.h>
#include "exif_packer_base.h"

typedef struct ExifRawPacker {
    ExifPackerBase base; /* +0x00..+0x1f (vtable @ +0x1c = 0x105b6858) */
} ExifRawPacker;

_Static_assert(sizeof(ExifRawPacker) == 0x20, "ExifRawPacker size");
_Static_assert(offsetof(ExifRawPacker, base.vtable) == 0x1c, "ExifRawPacker.vtable");

ExifRawPacker *exif_raw_packer_new(ExifRawPacker *self);
void exif_raw_packer_delete(ExifRawPacker *self, uint param_2);
uint32_t exif_raw_packer_is_ready(void);
uint32_t exif_raw_packer_is_valid(void);
uint32_t exif_raw_packer_reset(uint32_t param_1);
void exif_raw_packer_pack(ExifRawPacker *self, uint32_t *param_2);

#endif /* K10D_EXIF_RAW_PACKER_H */
